//
// Created by adarsh on 02/05/26.
//
#include "LatencyMeasurer.h"
#include <logging_macros.h>
#include <cmath>

void LatencyMeasurer::enable(bool enabled) {
    mEnabled = enabled;
    mFrameCounter = 0;
    mSendFrame = -1;
    mDetectFrame = -1;
    mLastInjectFrame = -1;  // marks "never injected"
}

void LatencyMeasurer::process(float *output,
                              const float *input,
                              int32_t numSamples) {

    if (!mEnabled) {
        mFrameCounter += numSamples;
        return;
    }

    const int sampleRate = 48000;
    const int interval = sampleRate * 3; // 🔥 increase gap to avoid overlap

    // =========================
    // 🎯 INJECTION
    // =========================
    if (mSendFrame < 0 &&
        (mLastInjectFrame < 0 ||
         (mFrameCounter - mLastInjectFrame) >= interval)) {

        if (numSamples > 0) {
            LOGI("Injecting impulse");

            int burst = std::min(128, numSamples);

            for (int i = 0; i < burst; i++) {
                output[i] = 1.0f;
            }

            mSendFrame = mFrameCounter;
            mDetectFrame = -1;
            mLastInjectFrame = mFrameCounter;
        }
    }

    // =========================
    // 🎯 DETECTION
    // =========================
    if (mSendFrame >= 0 && mDetectFrame < 0) {

        int64_t framesSinceSend = mFrameCounter - mSendFrame;

        // 🔥 Ignore first 10 ms (avoid speaker → mic direct bleed)
        if (framesSinceSend > (sampleRate / 100)) {

            for (int i = 0; i < numSamples - 32; i++) {

                // 🔥 ENERGY over window (more robust than single sample)
                float energy = 0.0f;

                for (int j = 0; j < 32; j++) {
                    float s = input[i + j];
                    energy += s * s;
                }

                // 🔥 threshold tuned for real devices
                if (energy > 0.02f) {

                    LOGI("Impulse detected (energy=%f)", energy);

                    mDetectFrame = mFrameCounter + i;

                    int64_t diff = mDetectFrame - mSendFrame;
                    double latencyMs = (diff * 1000.0) / sampleRate;

                    // 🔥 tighter valid range
                    if (latencyMs > 10 && latencyMs < 200) {
                        LOGI("🔥 Latency = %f ms", latencyMs);
                    } else {
                        LOGI("Ignoring invalid latency: %f ms", latencyMs);
                    }

                    // reset for next cycle
                    mSendFrame = -1;
                    mDetectFrame = -1;
                    break;
                }
            }
        }

        // =========================
        // ⏱ TIMEOUT
        // =========================
        if (mSendFrame >= 0 &&
            (mFrameCounter - mSendFrame) > sampleRate * 2) {

            LOGI("Detection timeout - resetting");

            mSendFrame = -1;
            mDetectFrame = -1;
        }
    }

    mFrameCounter += numSamples;
}

double LatencyMeasurer::getLatencyMs(int sampleRate) const {
    if (mSendFrame < 0 || mDetectFrame < 0) return -1;

    int64_t diff = mDetectFrame - mSendFrame;
    return (diff * 1000.0) / sampleRate;
}
