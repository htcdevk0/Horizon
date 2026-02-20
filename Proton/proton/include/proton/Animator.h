#ifndef PROTON_ANIMATOR_H
#define PROTON_ANIMATOR_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "Sprite.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <memory>

struct Animation
{
    std::vector<std::string> frames;
    float frameDelay;
    float currentTime;
    int currentFrame;
    bool loop;
    bool playing;
};

class Animator
{
private:
    static std::unordered_map<Sprite *, std::unordered_map<std::string, Animation>> animations;

    static std::unordered_map<Sprite *, std::string> currentAnimations;

    static float lastUpdateTime;

public:
    static void AddAnimation(Sprite *sprite, const std::string &name,
                             const std::vector<std::string> &framePaths,
                             float frameDelay, bool loop = true);

    template <typename... Args>
    static void Animate(float frameDelay, Sprite *sprite, Args... framePaths);

    static void Play(Sprite *sprite, const std::string &animationName);
    static void Stop(Sprite *sprite);
    static void Pause(Sprite *sprite);

    static void Update(float deltaTime);

    static bool IsPlaying(Sprite *sprite);
    static std::string GetCurrentAnimation(Sprite *sprite);
};

template <typename... Args>
void Animator::Animate(float frameDelay, Sprite *sprite, Args... framePaths)
{
    std::vector<std::string> frames = {framePaths...};

    std::string animName = "temp_" + std::to_string(reinterpret_cast<uintptr_t>(sprite));

    AddAnimation(sprite, animName, frames, frameDelay, false);
    Play(sprite, animName);
}

#endif