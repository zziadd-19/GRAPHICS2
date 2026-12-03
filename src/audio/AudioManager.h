#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <string>

// Owner: Member 2
//
// Sound is the optional bonus in the brief. This stub exists from day one so
// the other three members can already call AudioManager::play("door") without
// waiting for the audio work, and without anything breaking if it never lands.
//
// Names the rest of the code already uses: "footstep", "interact", "boundary",
// "view", "scene_switch", "horror", "music".
class AudioManager {
public:
    static void init();
    static void shutdown();

    // Plays assets/audio/<name>.wav (or .mp3 / .flac). Silently does nothing if
    // the file or the audio device is missing, so it is always safe to call.
    static void play(const std::string& name);
};

#endif
