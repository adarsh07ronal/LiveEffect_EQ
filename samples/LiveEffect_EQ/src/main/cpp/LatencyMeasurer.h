//
// Created by adarsh on 02/05/26.
//

#ifndef SAMPLES_LATENCYMEASURER_H
#define SAMPLES_LATENCYMEASURER_H

#pragma once
#include <atomic>
#include <cstdint>
#include <algorithm>

class LatencyMeasurer {
public:
    void enable(bool enabled);

    void process(float *output, const float *input, int32_t numSamples);

    double getLatencyMs(int sampleRate) const;

private:
    std::atomic<bool> mEnabled{false};


    int64_t mFrameCounter = 0;

    int64_t mSendFrame = -1;
    int64_t mDetectFrame = -1;

    int64_t mLastInjectFrame = 0;
};
#endif //SAMPLES_LATENCYMEASURER_H
