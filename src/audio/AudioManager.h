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

    // Does nothing until Member 2 wires up a sound library. Safe to call now.
    static void play(const std::string& name);
};

#endif
