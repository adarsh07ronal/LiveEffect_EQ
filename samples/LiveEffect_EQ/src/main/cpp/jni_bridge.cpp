#include <jni.h>
#include <logging_macros.h>
#include "LiveEffectEngine.h"

static const int kOboeApiAAudio = 0;
static const int kOboeApiOpenSLES = 1;

static LiveEffectEngine *engine = nullptr;

extern "C" {

// ===================== BASIC ENGINE =====================

JNIEXPORT jboolean JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_create(JNIEnv *, jclass) {
    if (engine == nullptr) {
        engine = new LiveEffectEngine();
    }
    return (engine != nullptr) ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_delete(JNIEnv *, jclass) {
    if (engine) {
        engine->setEffectOn(false);
        delete engine;
        engine = nullptr;
    }
}

JNIEXPORT jboolean JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setEffectOn(
        JNIEnv *, jclass, jboolean isEffectOn) {

    if (engine == nullptr) return JNI_FALSE;
    return engine->setEffectOn(isEffectOn) ? JNI_TRUE : JNI_FALSE;
}

// ===================== DEVICE =====================

JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setRecordingDeviceId(
        JNIEnv *, jclass, jint deviceId) {
    if (engine) engine->setRecordingDeviceId(deviceId);
}

JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setPlaybackDeviceId(
        JNIEnv *, jclass, jint deviceId) {
    if (engine) engine->setPlaybackDeviceId(deviceId);
}

// ===================== API =====================

JNIEXPORT jboolean JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setAPI(
        JNIEnv *, jclass, jint apiType) {

    if (engine == nullptr) return JNI_FALSE;

    oboe::AudioApi audioApi;
    switch (apiType) {
        case kOboeApiAAudio:
            audioApi = oboe::AudioApi::AAudio;
            break;
        case kOboeApiOpenSLES:
            audioApi = oboe::AudioApi::OpenSLES;
            break;
        default:
            return JNI_FALSE;
    }

    return engine->setAudioApi(audioApi) ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_isAAudioRecommended(
        JNIEnv *, jclass) {
    if (engine == nullptr) return JNI_FALSE;
    return engine->isAAudioRecommended() ? JNI_TRUE : JNI_FALSE;
}

// ===================== STREAM =====================

JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_native_1setDefaultStreamValues(
        JNIEnv *, jclass, jint sampleRate, jint framesPerBurst) {

    oboe::DefaultStreamValues::SampleRate = (int32_t) sampleRate;
    oboe::DefaultStreamValues::FramesPerBurst = (int32_t) framesPerBurst;
}

// ===================== EQ =====================

JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setLowGain(
        JNIEnv*, jclass, jfloat gain) {
    if (engine) engine->setLowGain(gain);
}

JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setMidGain(
        JNIEnv*, jclass, jfloat gain) {
    if (engine) engine->setMidGain(gain);
}

JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setHighGain(
        JNIEnv*, jclass, jfloat gain) {
    if (engine) engine->setHighGain(gain);
}
JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setLatencyMode(
        JNIEnv *env,
        jclass clazz,   // ✅ correct for static
        jboolean enable) {

    if (engine) {
        engine->enableLatency(enable);  // 🔥 important
        engine->setMode(
                enable ? FullDuplexPass::Mode::LATENCY
                       : FullDuplexPass::Mode::EQ
        );
    }
}
JNIEXPORT void JNICALL
Java_com_google_oboe_samples_liveeffecteq_LiveEffectEngine_setVolume(
        JNIEnv *, jclass, jfloat volume) {

    if (engine) {
        engine->setVolume(volume);
    }
}
} // extern "C"