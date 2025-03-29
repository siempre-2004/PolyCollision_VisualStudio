#include "animation.h"

Animation::Animation(float duration, bool looping)
    : duration(duration), currentTime(0.0f), looping(looping), playing(false) {}

void Animation::Start() {
    playing = true;
    currentTime = 0.0f;
}

void Animation::Pause() {
    playing = !playing;
}

void Animation::Update(float deltaTime) {
    if (playing && duration > 0.0f) {
        currentTime += deltaTime;
        if (currentTime >= duration) {
            if (looping) {
                currentTime = static_cast<float>(fmod(currentTime, duration));
            }
            else {
                currentTime = duration;  
                playing = false;
            }
        }
    }
}

float Animation::GetProgress() const {
    return duration > 0.0f ? currentTime / duration : 0.0f;
}

bool Animation::IsPlaying() const {
    return playing;
}

