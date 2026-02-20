#include "proton/Animator.h"
#include <iostream>

std::unordered_map<Sprite *, std::unordered_map<std::string, Animation>> Animator::animations;
std::unordered_map<Sprite *, std::string> Animator::currentAnimations;
float Animator::lastUpdateTime = 0.0f;

void Animator::AddAnimation(Sprite *sprite, const std::string &name,
                            const std::vector<std::string> &framePaths,
                            float frameDelay, bool loop)
{
    if (!sprite)
        return;

    Animation anim;
    anim.frames = framePaths;
    anim.frameDelay = frameDelay;
    anim.currentTime = 0.0f;
    anim.currentFrame = 0;
    anim.loop = loop;
    anim.playing = false;

    if (!framePaths.empty())
    {
        sprite->SetTexture(framePaths[0]);
    }

    animations[sprite][name] = anim;
}

void Animator::Play(Sprite *sprite, const std::string &animationName)
{
    if (!sprite || animations.find(sprite) == animations.end())
        return;
    if (animations[sprite].find(animationName) == animations[sprite].end())
        return;

    Animation &anim = animations[sprite][animationName];
    anim.playing = true;
    anim.currentTime = 0.0f;
    anim.currentFrame = 0;

    currentAnimations[sprite] = animationName;

    if (!anim.frames.empty())
    {
        sprite->SetTexture(anim.frames[0]);
    }
}

void Animator::Stop(Sprite *sprite)
{
    if (!sprite)
        return;

    auto it = currentAnimations.find(sprite);
    if (it != currentAnimations.end())
    {
        std::string animName = it->second;
        if (animations[sprite].find(animName) != animations[sprite].end())
        {
            animations[sprite][animName].playing = false;
        }
        currentAnimations.erase(it);
    }
}

void Animator::Pause(Sprite *sprite)
{
    if (!sprite)
        return;

    auto it = currentAnimations.find(sprite);
    if (it != currentAnimations.end())
    {
        std::string animName = it->second;
        if (animations[sprite].find(animName) != animations[sprite].end())
        {
            animations[sprite][animName].playing = false;
        }
    }
}

void Animator::Update(float deltaTime)
{
    for (auto &spriteAnimPair : currentAnimations)
    {
        Sprite *sprite = spriteAnimPair.first;
        std::string animName = spriteAnimPair.second;

        if (animations[sprite].find(animName) == animations[sprite].end())
            continue;

        Animation &anim = animations[sprite][animName];
        if (!anim.playing)
            continue;

        anim.currentTime += deltaTime;

        if (anim.currentTime >= anim.frameDelay)
        {
            anim.currentTime = 0.0f;
            anim.currentFrame++;

            if (anim.currentFrame >= anim.frames.size())
            {
                if (anim.loop)
                {
                    anim.currentFrame = 0;
                }
                else
                {
                    anim.playing = false;
                    continue;
                }
            }

            if (anim.currentFrame < anim.frames.size())
            {
                sprite->SetTexture(anim.frames[anim.currentFrame]);
            }
        }
    }
}

bool Animator::IsPlaying(Sprite *sprite)
{
    if (!sprite)
        return false;

    auto it = currentAnimations.find(sprite);
    if (it != currentAnimations.end())
    {
        std::string animName = it->second;
        if (animations[sprite].find(animName) != animations[sprite].end())
        {
            return animations[sprite][animName].playing;
        }
    }
    return false;
}

std::string Animator::GetCurrentAnimation(Sprite *sprite)
{
    if (!sprite)
        return "";

    auto it = currentAnimations.find(sprite);
    return it != currentAnimations.end() ? it->second : "";
}
