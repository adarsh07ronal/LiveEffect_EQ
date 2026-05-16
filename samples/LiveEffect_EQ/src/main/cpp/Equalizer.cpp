//
// Created by adarsh on 01/05/26.
//
#include "Equalizer.h"

void Equalizer::init(int sampleRate) {
    low.setLowPass(sampleRate, 300.0f, 0.7f);
    high.setHighPass(sampleRate, 4000.0f, 0.7f);
}

float Equalizer::process(float sample) {
    float lowBand = low.process(sample);
    float highBand = high.process(sample);
    float midBand = sample - lowBand - highBand;

    return lowBand * lowGain +
           midBand * midGain +
           highBand * highGain;
}

void Equalizer::setLowGain(float g) { lowGain = g; }
void Equalizer::setMidGain(float g) { midGain = g; }
void Equalizer::setHighGain(float g) { highGain = g; }