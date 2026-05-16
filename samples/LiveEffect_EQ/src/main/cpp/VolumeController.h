//
// Created by adarsh on 03/05/26.
//

#ifndef SAMPLES_VOLUMECONTROLLER_H
#define SAMPLES_VOLUMECONTROLLER_H
#pragma once



class VolumeController {
public:
    void setVolume(float volume);
    float getVolume() const;

    void process(float *buffer, int32_t numFrames, int32_t numChannels);

private:
    float mVolume = 1.0f;
};
#endif //SAMPLES_VOLUMECONTROLLER_H
