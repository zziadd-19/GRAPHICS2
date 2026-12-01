#ifndef TIME_H
#define TIME_H

// Owner: Member 1
//
// Frame timing, taken from glfwGetTime() exactly as the lab render loops do
// (reference/lab5/6_multiple_lights.cpp: deltaTime = currentFrame - lastFrame).
//
// The project brief requires time-based movement, so every mover multiplies by
// getDeltaTime() instead of moving a fixed amount per frame.
class Time {
public:
    static void start();        // once, before the main loop
    static void tick();         // once at the top of every frame

    static float getDeltaTime();  // seconds the previous frame took
    static float getTotalTime();  // seconds since start(), for animations
};

#endif
