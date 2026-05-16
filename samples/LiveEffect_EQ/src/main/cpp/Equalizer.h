//
// Created by adarsh on 01/05/26.
//

#ifndef SAMPLES_EQUALIZER_H
#define SAMPLES_EQUALIZER_H
#pragma once
#include "BiquadFilter.h"

class Equalizer {
public:
    void init(int sampleRate);

    float process(float sample);

    void setLowGain(float gain);
    void setMidGain(float gain);
    void setHighGain(float gain);

private:
    BiquadFilter low;
    BiquadFilter high;

    float lowGain = 2.0f;
    float midGain = 0.5f;
    float highGain = 1.5f;
};
#endif //SAMPLES_EQUALIZER_H
