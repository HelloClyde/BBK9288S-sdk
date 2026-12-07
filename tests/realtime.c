#include "9288s_sdk.h"
#include "9288s_keys.h"
#include "9288s_pcm.h"

static bb9288_pcm_t stream, alternate;
static int16_t samples[BB9288_PCM_BLOCK], output[BB9288_PCM_BLOCK];
static long (*audio_request)(void *, long);
static unsigned opens, stops, closes, writes, sent, bad_call;
static unsigned fail_mixer, fail_close;
static uint32_t ticks;

static uint32_t mock_clock(void) { return ticks; }

static AUDIOHANDLE mock_open(AUDIOOPENPARAM *open) {
    ++opens;
    if (open->SamplingRate != BB9288_PCM_RATE || open->Filename || open->ErrCode) ++bad_call;
    if (open->Type == AOT_MIX) {
        if (open->Mode != AOM_PLAYBACK || !open->DataReqProc) ++bad_call;
        if (fail_mixer) return 0;
        audio_request = open->DataReqProc;
        if (audio_request(output, 0)) ++bad_call;
    } else if (open->Type != AOT_PCM || open->Mode != (AOM_PLAYBACK | AOM_MEMORY) || open->DataReqProc) {
        ++bad_call;
    }
    return 7;
}

static BOOL mock_stop(AUDIOHANDLE handle) {
    ++stops;
    if (handle != 7) ++bad_call;
    return TRUE;
}

static BOOL mock_close(AUDIOHANDLE handle) {
    ++closes;
    if (handle != 7 || stops != closes) ++bad_call;
    return fail_close ? FALSE : TRUE;
}

static long mock_write(AUDIOHANDLE handle, const void *buffer, long length) {
    const uint8_t *actual = buffer;
    const uint8_t *expected = (const uint8_t *)samples;
    if (handle != 7 || length != (long)(sizeof(samples) - sent)) ++bad_call;
    ++writes;
    if (writes == 2) return 0;
    unsigned count = writes == 1 ? 19 : (unsigned)length;
    for (unsigned i = 0; i < count; ++i) if (actual[i] != expected[sent + i]) ++bad_call;
    sent += count;
    return count;
}

T_Audio_RelocationTable test_audio_table = {
    .Open = mock_open, .Stop = mock_stop, .Close = mock_close, .Write = mock_write
};

static int verify_keys(void) {
    bb9288_keys_t keys;
    if (bb9288_keys_init(&keys) || bb9288_keys_poll(&keys) ||
        bb9288_keys_firmware_down(&keys, BB9288_KEY_CONFIRM)) return 1;
    uint8_t right = bb9288_keys_decode(0x3e), confirm = bb9288_keys_decode(0x1f);
    uint8_t chord = bb9288_keys_decode(0x1e);
    if (right != BB9288_KEY_RIGHT || confirm != BB9288_KEY_CONFIRM || chord != (right | confirm) ||
        bb9288_keys_decode(0x3f) || bb9288_keys_decode(0x2f) != BB9288_KEY_EXIT ||
        bb9288_keys_decode(0x3d) != BB9288_KEY_LEFT || bb9288_keys_decode(0x3b) != BB9288_KEY_DOWN ||
        bb9288_keys_decode(0x37) != BB9288_KEY_UP) return 2;
    if (bb9288_keys_filter(&keys, right) || bb9288_keys_filter(&keys, right) != right) return 3;
    for (unsigned i = 0; i < 3; ++i) {
        if (bb9288_keys_filter(&keys, chord) != right || bb9288_keys_filter(&keys, chord) != chord ||
            bb9288_keys_filter(&keys, right) != chord || bb9288_keys_filter(&keys, right) != right) return 4;
    }
    bb9288_keys_seed(&keys, confirm);
    if (bb9288_keys_filter(&keys, chord) || bb9288_keys_filter(&keys, chord) != right ||
        bb9288_keys_filter(&keys, right) != right || bb9288_keys_filter(&keys, right) != right ||
        bb9288_keys_filter(&keys, chord) != right || bb9288_keys_filter(&keys, chord) != chord ||
        bb9288_keys_filter(&keys, confirm) != chord || bb9288_keys_filter(&keys, confirm) != confirm) return 5;
    return 0;
}

static int verify_mixer(void) {
    unsigned block = BB9288_PCM_BLOCK;
    stream.head = stream.tail = UINT32_MAX - 100;
    if (bb9288_pcm_write(&stream, samples, block - 1) != block - 1 ||
        !bb9288_pcm_service(&stream, block, mock_clock, 1) || opens) return 10;
    if (bb9288_pcm_write(&stream, samples + block - 1, 1) != 1 ||
        !bb9288_pcm_service(&stream, block, mock_clock, 1) || opens != 1 || !audio_request) return 11;
    if (audio_request(output, sizeof(output) + 9) != sizeof(output)) return 12;
    for (unsigned i = 0; i < block; ++i) if (output[i] != samples[i]) return 13;
    if (bb9288_pcm_write(&stream, samples, 1) != 1 ||
        audio_request(output, 5) != 4 || output[0] || output[1] || bb9288_pcm_queued(&stream) != 1) return 14;
    if (bb9288_pcm_write(&stream, samples + 1, 1) != 1 || audio_request(output, 5) != 4 ||
        output[0] != samples[0] || output[1] != samples[1]) return 15;
    if (stream.stats.underrun_samples != 2 || stream.stats.callbacks != 3 ||
        stream.stats.signal_blocks != 2 || stream.stats.bytes != sizeof(output) + 8) return 16;

    fail_close = 1;
    if (bb9288_pcm_stop(&stream) || audio_request(output, 4) || bb9288_pcm_write(&stream, samples, 1)) return 17;
    if (bb9288_pcm_write(&alternate, samples, block) != block ||
        bb9288_pcm_service(&alternate, block, mock_clock, 1) || opens != 1) return 18;
    fail_close = 0;
    if (!bb9288_pcm_stop(&stream) || stops != 2 || closes != 2 || audio_request(output, 4)) return 19;
    return 0;
}

static int verify_write_fallback(void) {
    unsigned block = BB9288_PCM_BLOCK;
    fail_mixer = 1;
    ticks = UINT32_MAX;
    if (!bb9288_pcm_service(&alternate, block, mock_clock, 2) || opens != 3 || sent != 19) return 20;
    if (!bb9288_pcm_service(&alternate, block, mock_clock, 2) || writes != 2 || sent != 19) return 21;
    ticks = 0;
    if (!bb9288_pcm_service(&alternate, block, mock_clock, 2) || writes != 2) return 22;
    ticks = 1;
    if (!bb9288_pcm_service(&alternate, block, mock_clock, 2) || writes != 3 || sent != sizeof(samples) ||
        alternate.stats.bytes != sizeof(samples) || alternate.stats.signal_blocks != 1 ||
        !bb9288_pcm_stop(&alternate) || bb9288_pcm_queued(&alternate)) return 23;
    tpDL_AudioTable = 0;
    if (bb9288_pcm_write(&stream, samples, block) != block ||
        bb9288_pcm_service(&stream, block, mock_clock, 1) || !bb9288_pcm_stop(&stream)) return 24;
    return 0;
}

bb9288_word_t App_Main(void) {
    if (tpDL_AudioTable != &test_audio_table) return 30;
    for (unsigned i = 0; i < BB9288_PCM_BLOCK; ++i) samples[i] = (int16_t)(3 * (int)i - 100);
    int result = verify_keys();
    if (!result) result = verify_mixer();
    if (!result) result = verify_write_fallback();
    if (result) return result;
    return bad_call ? 31 : 0x5a17;
}
