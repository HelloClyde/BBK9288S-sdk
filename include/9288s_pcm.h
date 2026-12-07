#ifndef BB9288_PCM_H
#define BB9288_PCM_H

#include <stdint.h>

enum {
    BB9288_PCM_RATE = 8000,
    BB9288_PCM_BLOCK = BB9288_PCM_RATE / 40,
    BB9288_PCM_CAPACITY = 2048
};

typedef struct {
    uint32_t writes, bytes, signal_blocks, underrun_samples;
    uint32_t max_write_ticks, write_ticks, callbacks;
} bb9288_pcm_stats_t;

/* Zero-initialize before first use. Keep the stream at a fixed address until
 * bb9288_pcm_stop succeeds. The application is the sole producer. */
typedef struct {
    volatile uint32_t head, tail;
    int16_t queue[BB9288_PCM_CAPACITY];
    volatile bb9288_pcm_stats_t stats;
    int32_t handle;
    uint32_t deadline;
    unsigned block_ready, block_sent, signal, pull;
    volatile unsigned stopping;
    int16_t block[BB9288_PCM_BLOCK];
} bb9288_pcm_t;

/* Service from the same task as the producer. Supply a monotonic clock and
 * its ticks per 25 ms block for the AudioWrite fallback. Prefill is in samples.
 * Returns 1 while waiting or playing, and 0 on an unavailable service/error. */
int bb9288_pcm_service(bb9288_pcm_t *pcm, unsigned prefill,
                       uint32_t (*clock)(void), uint32_t block_ticks);

/* Stop and discard pending samples. A zero result leaves the stream owned
 * by the driver and lets the caller retry without freeing it. */
int bb9288_pcm_stop(bb9288_pcm_t *pcm);

static inline unsigned bb9288_pcm_queued(const bb9288_pcm_t *pcm) {
    uint32_t head = pcm->head;
    return head - pcm->tail;
}

static inline void bb9288_pcm_publish(bb9288_pcm_t *pcm, uint32_t head) {
    /* The firmware audio task may preempt the producer on the same CPU. */
    __asm__ volatile("" ::: "memory");
    pcm->head = head;
}

static inline unsigned bb9288_pcm_copy(int16_t *out,
                                       const int16_t *source, unsigned count) {
    unsigned signal = 0;
    if (count >= 2 && !(((uintptr_t)out | (uintptr_t)source) & 3u)) {
        typedef uint32_t sample_pair __attribute__((__may_alias__));
        sample_pair *destination = (sample_pair *)out;
        const sample_pair *input = (const sample_pair *)source;
        for (unsigned pairs = count / 2; pairs; --pairs) {
            uint32_t pair = *input++;
            *destination++ = pair;
            signal |= pair;
        }
        out = (int16_t *)destination;
        source = (const int16_t *)input;
        count &= 1u;
    }
    while (count--) {
        int16_t sample = *source++;
        *out++ = sample;
        signal |= (uint16_t)sample;
    }
    return signal;
}

/* Queue as many signed 16-bit mono samples as fit. Return the count accepted. */
static inline unsigned bb9288_pcm_write(bb9288_pcm_t *pcm,
                                        const int16_t *samples, unsigned count) {
    uint32_t head = pcm->head;
    unsigned room = BB9288_PCM_CAPACITY - (head - pcm->tail);
    if (count > room) count = room;
    if (!count || pcm->stopping) return 0;
    unsigned start = head & (BB9288_PCM_CAPACITY - 1);
    unsigned first = BB9288_PCM_CAPACITY - start;
    if (first > count) first = count;
    bb9288_pcm_copy(pcm->queue + start, samples, first);
    if (first < count) bb9288_pcm_copy(pcm->queue, samples + first, count - first);
    bb9288_pcm_publish(pcm, head + count);
    return count;
}

/* Called by the stream consumer. Keep a partial block queued and emit silence
 * at the original sample rate until a full request is available. */
static inline unsigned bb9288_pcm_fill(bb9288_pcm_t *pcm, int16_t *out,
                                       unsigned count) {
    uint32_t head = pcm->head, tail = pcm->tail;
    __asm__ volatile("" ::: "memory");
    if (head - tail < count) {
        for (unsigned i = 0; i < count; ++i) out[i] = 0;
        pcm->stats.underrun_samples += count;
        return 0;
    }
    unsigned start = tail & (BB9288_PCM_CAPACITY - 1);
    unsigned first = BB9288_PCM_CAPACITY - start;
    if (first > count) first = count;
    unsigned signal = bb9288_pcm_copy(out, pcm->queue + start, first);
    if (first < count) signal |= bb9288_pcm_copy(out + first, pcm->queue, count - first);
    __asm__ volatile("" ::: "memory");
    pcm->tail = tail + count;
    return signal;
}

#endif
