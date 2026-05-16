#include "BiquadFilter.h"

void BiquadFilter::setCoefficients(float B0, float B1, float B2,
                                   float A0, float A1, float A2) {
    b0 = B0 / A0;
    b1 = B1 / A0;
    b2 = B2 / A0;
    a1 = A1 / A0;
    a2 = A2 / A0;
}

void BiquadFilter::setLowPass(float sr, float cutoff, float Q) {
    float omega = 2 * M_PI * cutoff / sr;
    float alpha = sinf(omega) / (2 * Q);
    float cosw = cosf(omega);

    setCoefficients((1 - cosw)/2, 1 - cosw, (1 - cosw)/2,
                    1 + alpha, -2*cosw, 1 - alpha);
}

void BiquadFilter::setHighPass(float sr, float cutoff, float Q) {
    float omega = 2 * M_PI * cutoff / sr;
    float alpha = sinf(omega) / (2 * Q);
    float cosw = cosf(omega);

    setCoefficients((1 + cosw)/2, -(1 + cosw), (1 + cosw)/2,
                    1 + alpha, -2*cosw, 1 - alpha);
}

float BiquadFilter::process(float input) {
    float output = b0 * input + z1;
    z1 = b1 * input - a1 * output + z2;
    z2 = b2 * input - a2 * output;
    return output;
}