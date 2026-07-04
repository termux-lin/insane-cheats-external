#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include <windows.h>
#include <urlmon.h>
#include <iostream>
#include <mmsystem.h>

#pragma comment(lib, "urlmon.lib")
#pragma comment(lib, "winmm.lib")  // Required for PlaySound
static bool musicOn = true;
bool FileExists2(const char* filePath)
{
    DWORD fileAttr = GetFileAttributesA(filePath);
    return (fileAttr != INVALID_FILE_ATTRIBUTES && !(fileAttr & FILE_ATTRIBUTE_DIRECTORY));
}

bool DownloadFile2(const char* url, const char* localFile)
{
    HRESULT hr = URLDownloadToFileA(NULL, url, localFile, 0, NULL);
    if (FAILED(hr))
    {
        std::cerr << "Failed to download file. HRESULT: " << hr << std::endl;
        return false;
    }
    return true;
}

bool PlayMusicFile(const char* filePath)
{
    if (PlaySound(TEXT(filePath), NULL, SND_FILENAME | SND_ASYNC)) {
        std::cout << "Playing music..." << std::endl;
        return true;
    }
    else {
        std::cerr << "Failed to play music!" << std::endl;
        return false;
    }
}

void Activado()
{
    const char* url = "https://files.catbox.moe/egnwtf.wav";  // Replace with your song link
    const char* localFile = "C:\\Windows\\System32\\ACTIVADA.wav";

    if (FileExists2(localFile))
    {
        std::cout << "Music file already exists. Playing..." << std::endl;
        PlayMusicFile(localFile);
    }
    else
    {
        if (DownloadFile2(url, localFile))
        {
            std::cout << "Music file downloaded successfully. Playing..." << std::endl;
            PlayMusicFile(localFile);
        }
        else
        {
            std::cerr << "Failed to download the music file." << std::endl;
        }
    }
}

void desactivar()
{
    const char* url = "https://files.catbox.moe/wfbzm4.wav";  // Replace with your song link
    const char* localFile = "C:\\Windows\\System32\\desactivar.wav";

    if (FileExists2(localFile))
    {
        std::cout << "Music file already exists. Playing..." << std::endl;
        PlayMusicFile(localFile);
    }
    else
    {
        if (DownloadFile2(url, localFile))
        {
            std::cout << "Music file downloaded successfully. Playing..." << std::endl;
            PlayMusicFile(localFile);
        }
        else
        {
            std::cerr << "Failed to download the music file." << std::endl;
        }
    }
}


void StopMusic()
{
    // Stop any currently playing sound by calling PlaySound with NULL and SND_ASYNC
    PlaySound(NULL, 0, 0);
    std::cout << "Music stopped." << std::endl;
}

void ToggleMusic(bool on)
{
    // Change the state of music permanently
    musicOn = on;
    if (musicOn)
    {
        std::cout << "Music is turned on." << std::endl;
    }
    else
    {
        StopMusic();
        std::cout << "Music is turned off." << std::endl;
    }
}

void TurnOffAllSound()
{
    musicOn = false; // Turn off all sounds
    StopMusic();     // Stop any currently playing music
    std::cout << "All sounds turned off." << std::endl;
}


#endif // MUSICPLAYER_H
