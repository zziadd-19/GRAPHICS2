// Owner: Member 2
//
// Not from the labs: no lab covers sound, so this uses miniaudio, a single
// header (src/audio/miniaudio.h, MIT-0 / public domain). Sound is the optional
// bonus in the brief, so a missing sound file or a missing audio device only
// means silence, never a crash.
//
// Sound files live in assets/audio/ and are named after the calls made across
// the project: footstep, interact, boundary, view, scene_switch, horror, music.
// .wav, .mp3 and .flac are tried in that order.

#include "audio/AudioManager.h"

#define MINIAUDIO_IMPLEMENTATION
#include "audio/miniaudio.h"

#include <fstream>
#include <iostream>
#include <unordered_map>

namespace {
    ma_engine engine;
    bool      engineReady = false;

    ma_sound  music;
    bool      musicReady = false;

    const float MUSIC_VOLUME = 0.35f;

    // name -> full path, or "" when no file exists. Cached so a sound played
    // every few frames (footsteps) does not probe the disk each time.
    std::unordered_map<std::string, std::string> pathCache;

    const std::string& resolvePath(const std::string& name)
    {
        auto found = pathCache.find(name);
        if (found != pathCache.end())
            return found->second;

        std::string result;
        for (const char* ext : { ".wav", ".mp3", ".flac" }) {
            std::string candidate = std::string(ASSET_DIR "audio/") + name + ext;
            if (std::ifstream(candidate).good()) {
                result = candidate;
                break;
            }
        }
        return pathCache.emplace(name, result).first->second;
    }

    void startMusic()
    {
        const std::string& path = resolvePath("music");
        if (path.empty())
            return;

        // Streamed, so a long track is not decoded into memory up front.
        if (ma_sound_init_from_file(&engine, path.c_str(), MA_SOUND_FLAG_STREAM,
                                    nullptr, nullptr, &music) != MA_SUCCESS) {
            std::cerr << "AUDIO:: could not open " << path << "\n";
            return;
        }
        musicReady = true;
        ma_sound_set_looping(&music, MA_TRUE);
        ma_sound_set_volume(&music, MUSIC_VOLUME);
        ma_sound_start(&music);
    }
}

void AudioManager::init()
{
    if (ma_engine_init(nullptr, &engine) != MA_SUCCESS) {
        std::cerr << "AUDIO:: no audio device, running silent\n";
        return;
    }
    engineReady = true;
    startMusic();
}

void AudioManager::shutdown()
{
    if (musicReady) {
        ma_sound_uninit(&music);
        musicReady = false;
    }
    if (engineReady) {
        ma_engine_uninit(&engine);
        engineReady = false;
    }
}

void AudioManager::play(const std::string& name)
{
    if (!engineReady)
        return;

    // "music" is the looping background track; asking for it only makes sure
    // it is running.
    if (name == "music") {
        if (musicReady && !ma_sound_is_playing(&music))
            ma_sound_start(&music);
        return;
    }

    const std::string& path = resolvePath(name);
    if (path.empty())
        return;

    // Fire and forget: overlapping calls play on top of each other.
    ma_engine_play_sound(&engine, path.c_str(), nullptr);
}
