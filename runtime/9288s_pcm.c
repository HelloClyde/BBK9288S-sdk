#include "9288s_sdk.h"
#include "9288s_pcm.h"

/* DataReqProc does not carry a context pointer. Each application can have
 * one SDK stream open at a time, including while opening or closing it. */
static bb9288_pcm_t *volatile active_pcm;

static long request_pcm(void *buffer, long length) {
    bb9288_pcm_t *pcm = active_pcm;
    if (!pcm || pcm->stopping || !buffer || length < 2) return 0;
    unsigned bytes = sizeof(pcm->block);
    if ((unsigned long)length < bytes) bytes = (unsigned)length & ~1u;
    if (bb9288_pcm_fill(pcm, buffer, bytes / 2)) ++pcm->stats.signal_blocks;
    ++pcm->stats.callbacks;
    pcm->stats.bytes += bytes;
    return bytes;
}

static int open_pcm(bb9288_pcm_t *pcm) {
    if (active_pcm || !tpDL_AudioTable || !tpDL_AudioTable->Open ||
        !tpDL_AudioTable->Stop || !tpDL_AudioTable->Close) return 0;

    AUDIOOPENPARAM open;
    open.Type = AOT_MIX;
    open.Mode = AOM_PLAYBACK;
    open.Filename = 0;
    open.SamplingRate = BB9288_PCM_RATE;
    open.FinishedProc = 0;
    open.LyricProc = 0;
    open.DataReqProc = request_pcm;
    open.ErrCode = 0;
    active_pcm = pcm;
    pcm->handle = AudioOpen(&open);
    if (pcm->handle > 0) {
        pcm->pull = 1;
        return 1;
    }
    if (tpDL_AudioTable->Write) {
        open.Type = AOT_PCM;
        open.Mode = AOM_PLAYBACK | AOM_MEMORY;
        open.DataReqProc = 0;
        open.ErrCode = 0;
        pcm->handle = AudioOpen(&open);
        if (pcm->handle > 0) return 1;
    }
    pcm->handle = 0;
    active_pcm = 0;
    return 0;
}

int bb9288_pcm_service(bb9288_pcm_t *pcm, unsigned prefill,
                       uint32_t (*clock)(void), uint32_t block_ticks) {
    if (pcm->stopping) return 0;
    if (pcm->pull) return 1;
    if (!clock || !block_ticks || block_ticks > INT32_MAX ||
        prefill < BB9288_PCM_BLOCK || prefill > BB9288_PCM_CAPACITY) return 0;
    if (!pcm->handle) {
        if (bb9288_pcm_queued(pcm) < prefill) return 1;
        if (!open_pcm(pcm)) return 0;
        if (pcm->pull) return 1;
        pcm->deadline = clock();
    }

    uint32_t now = clock();
    if ((int32_t)(now - pcm->deadline) < 0) return 1;
    if (!pcm->block_ready) {
        pcm->signal = bb9288_pcm_fill(pcm, pcm->block, BB9288_PCM_BLOCK);
        pcm->block_ready = 1;
    }
    unsigned remaining = sizeof(pcm->block) - pcm->block_sent;
    uint32_t start = clock();
    long bytes = AudioWrite(pcm->handle, (const uint8_t *)pcm->block + pcm->block_sent, remaining);
    uint32_t finished = clock(), elapsed = finished - start;
    ++pcm->stats.writes;
    pcm->stats.write_ticks += elapsed;
    if (elapsed > pcm->stats.max_write_ticks) pcm->stats.max_write_ticks = elapsed;
    if (bytes < 0 || (unsigned long)bytes > remaining) return 0;

    pcm->stats.bytes += (uint32_t)bytes;
    pcm->block_sent += (unsigned)bytes;
    if ((unsigned)bytes == remaining) {
        if (pcm->signal) ++pcm->stats.signal_blocks;
        pcm->block_sent = pcm->block_ready = 0;
        pcm->deadline += block_ticks;
        if ((int32_t)(finished - pcm->deadline) > (int32_t)block_ticks) pcm->deadline = finished;
    } else if (!bytes) {
        pcm->deadline = finished + block_ticks;
    }
    return 1;
}

int bb9288_pcm_stop(bb9288_pcm_t *pcm) {
    if (pcm->handle) {
        pcm->stopping = 1;
        AudioStop(pcm->handle);
        if (!AudioClose(pcm->handle)) return 0;
        active_pcm = 0;
        pcm->handle = 0;
    }
    pcm->pull = pcm->block_sent = pcm->block_ready = 0;
    pcm->tail = pcm->head;
    pcm->stopping = 0;
    return 1;
}
