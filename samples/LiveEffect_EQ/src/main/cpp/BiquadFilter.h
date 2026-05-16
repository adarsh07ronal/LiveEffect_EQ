//
// Created by adarsh on 01/05/26.
//

#ifndef SAMPLES_BIQUADFILTER_H
#define SAMPLES_BIQUADFILTER_H
#pragma once
#include <cmath>

class BiquadFilter {
public:
    void setLowPass(float sampleRate, float cutoff, float Q);
    void setHighPass(float sampleRate, float cutoff, float Q);

    float process(float input);

private:
    float b0{}, b1{}, b2{}, a1{}, a2{};
    float z1{}, z2{};

    void setCoefficients(float B0, float B1, float B2,
                         float A0, float A1, float A2);
};
#endif //SAMPLES_BIQUADFILTER_H
