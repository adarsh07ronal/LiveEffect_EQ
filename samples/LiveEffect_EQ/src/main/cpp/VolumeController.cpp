#include "VolumeController.h"
#include <cstdint>

void VolumeController::setVolume(float volume) {
    mVolume = volume;
}

float VolumeController::getVolume() const {
    return mVolume;
}

void VolumeController::process(float *buffer, int32_t numFrames, int32_t numChannels) {
    int32_t totalSamples = numFrames * numChannels;

    for (int32_t i = 0; i < totalSamples; i++) {
        buffer[i] *= mVolume;
    }
}