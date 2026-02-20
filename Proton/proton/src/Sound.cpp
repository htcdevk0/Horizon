/*
#include "proton/Sound.h"
#include <windows.h>
#include <mmsystem.h>

extern "C"
{
    __declspec(dllimport) BOOL WINAPI PlaySoundA(LPCSTR pszSound, HMODULE hmod, DWORD fdwSound);
    __declspec(dllimport) MMRESULT WINAPI waveOutSetVolume(HWAVEOUT hwo, DWORD dwVolume);
}

void Sound::Play(const std::string &filePath)
{
    PlaySoundA(filePath.c_str(), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayLoop(const std::string &filePath)
{
    PlaySoundA(filePath.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
}

void Sound::StopAll()
{
    PlaySoundA(NULL, NULL, 0);
}

void Sound::SetVolume(float volume)
{
    DWORD winVolume = static_cast<DWORD>(volume * 65535);
    if (winVolume > 65535)
        winVolume = 65535;
    waveOutSetVolume(NULL, MAKELONG(winVolume, winVolume));
}
*/

// This file is blank for now!