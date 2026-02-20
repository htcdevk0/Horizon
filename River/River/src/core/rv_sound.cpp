#include <river.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <string.h>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

struct rvSound
{
    char filepath[260];
    int isPlaying;
    rvSoundMode mode;
    Mix_Chunk *chunk;
    int channel;
};

static int soundInitialized = 0;
static rvSound sounds[32];
static int soundCount = 0;

RV_API int rvInitSound()
{
    if (soundInitialized)
        return 1;

    if (SDL_Init(SDL_INIT_AUDIO) < 0)
        return 0;

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
        return 0;

    soundInitialized = 1;
    return 1;
}

RV_API void rvPlaySound(const char *filepath, rvSoundMode mode)
{
    if (!soundInitialized)
        return;

    Mix_Chunk *chunk = Mix_LoadWAV(filepath);
    if (!chunk)
        return;

    int loops = (mode == RV_SOUND_REPEAT) ? -1 : 0;

    int channel = Mix_PlayChannel(-1, chunk, loops);
    if (channel == -1)
    {
        Mix_FreeChunk(chunk);
        return;
    }

    if (soundCount < 32)
    {
        strncpy(sounds[soundCount].filepath, filepath, 259);
        sounds[soundCount].filepath[259] = '\0';
        sounds[soundCount].isPlaying = 1;
        sounds[soundCount].mode = mode;
        sounds[soundCount].chunk = chunk;
        sounds[soundCount].channel = channel;
        soundCount++;
    }
}

RV_API void rvStopAllSounds()
{
    if (!soundInitialized)
        return;

    Mix_HaltChannel(-1);

    for (int i = 0; i < soundCount; i++)
    {
        sounds[i].isPlaying = 0;
        if (sounds[i].chunk)
        {
            Mix_FreeChunk(sounds[i].chunk);
            sounds[i].chunk = NULL;
        }
    }
    soundCount = 0;
}

RV_API void rvCloseSound()
{
    rvStopAllSounds();
    if (soundInitialized)
    {
        Mix_CloseAudio();
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    soundInitialized = 0;
}
