/*
 * Copyright 2018 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef SAMPLES_FULLDUPLEXPASS_H
#define SAMPLES_FULLDUPLEXPASS_H
#include "Equalizer.h"
#include "LatencyMeasurer.h"
#include "VolumeController.h"
class VolumeController;

class FullDuplexPass : public oboe::FullDuplexStream {
public:
    enum class Mode {
        EQ,
        LATENCY
    };
    Mode mMode = Mode::EQ;
    Equalizer eq;
    LatencyMeasurer latency;   // ✅ NEW
    int logCounter = 0;
    VolumeController* mVolumeController = nullptr;



    virtual oboe::DataCallbackResult
    onBothStreamsReady(
            const void *inputData,
            int   numInputFrames,
            void *outputData,
            int   numOutputFrames) {
        // Copy the input samples to the output with a little arbitrary gain change.

        // This code assumes the data format for both streams is Float.
        const float *inputFloats = static_cast<const float *>(inputData);
        const float *inputStart = inputFloats; // optional clarity
        float *outputFloats = static_cast<float *>(outputData);
        float *outputStart = outputFloats;


        // It also assumes the channel count for each stream is the same.
        int32_t samplesPerFrame = getOutputStream()->getChannelCount();
        int32_t numInputSamples = numInputFrames * samplesPerFrame;
        int32_t numOutputSamples = numOutputFrames * samplesPerFrame;


        // It is possible that there may be fewer input than output samples.
        int32_t samplesToProcess = std::min(numInputSamples, numOutputSamples);
        if (mMode == Mode::LATENCY) {

            // 🔥 Direct pass-through (clean signal)
            for (int32_t i = 0; i < samplesToProcess; i++) {
                float sample = inputStart[i];
                outputStart[i] = sample;
            }

            // 🔥 Inject + detect latency
            latency.process(outputStart, inputStart, samplesToProcess);

        } else {

            // 🔥 EQ mode only
            for (int32_t i = 0; i < samplesToProcess; i++) {
                float sample = inputStart[i];

                // 🔥 Apply volume FIRST
                if (mVolumeController) {
                    sample *= mVolumeController->getVolume();
                }

                // 🔥 Then EQ
                outputStart[i] = eq.process(sample);
            }
        }

        // If there are fewer input samples then clear the rest of the buffer.
        int32_t samplesLeft = numOutputSamples - numInputSamples;
        for (int32_t i = 0; i < samplesLeft; i++) {
            *outputFloats++ = 0.0; // silence
        }

        return oboe::DataCallbackResult::Continue;
    }
    void setupEQ(int sampleRate) {
        eq.init(sampleRate);
        LOGI("EQ initialized with sampleRate=%d", sampleRate);
    }
    void setMode(Mode mode) {
        mMode = mode;

        LOGI("=== MODE: %s ===",
             mode == Mode::LATENCY ? "LATENCY" : "EQ");

        // 🔥 critical
        latency.enable(mode == Mode::LATENCY);
        LOGI("=== MODE: %s ===",
             mode == Mode::LATENCY ? "LATENCY" : "EQ");
    }
    void enableLatency(bool enable) {
        setMode(enable ? Mode::LATENCY : Mode::EQ);
    }
    void setLowGain(float g) { LOGI("Low gain = %f", g);eq.setLowGain(g); }
    void setMidGain(float g) { LOGI("Mid gain = %f", g);eq.setMidGain(g); }
    void setHighGain(float g) { LOGI("High gain = %f", g);eq.setHighGain(g); }
    void setVolumeController(VolumeController* controller);
};
#endif //SAMPLES_FULLDUPLEXPASS_H
