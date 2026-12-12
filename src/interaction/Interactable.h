#ifndef INTERACTABLE_H
#define INTERACTABLE_H

#include <glm/glm.hpp>
#include <string>

// Owner: Member 4
//
// How an object animates while the player is interacting with it. The brief
// says "multiple types of animation is mandatory", so a scene should not use
// the same type for all four of its interactables.
enum class AnimationType {
    Translate,    // slides, e.g. a drawer opening
    Rotate,       // swings, e.g. a door
    Scale,        // grows or shrinks
    ColorChange,  // changes colour, e.g. a lamp turning on
    Flicker,      // a light stutters; the scene draws it from isActive / elapsed
    Screen,       // a screen shows a picture; drawn by the scene the same way
    Rock          // tips back and forth, dying down, e.g. a rocking chair
};

// One interactive object, declared by the scene as plain data. A scene never
// writes interaction logic: it fills this struct in and InteractionSystem does
// the rest (range and angle test, camera fly-to, animation, return, reset).
//
// objectIndex refers to the scene's own `objects` vector, so the interactable
// and the thing it animates stay in step.
struct Interactable {
    std::string   name;
    int           objectIndex = -1;

    // The brief: the interaction only triggers when the player is both close
    // enough AND looking at the object. Pressing the key outside either test
    // must do nothing.
    float         triggerDistance = 3.0f;    // world units
    float         triggerAngleDegrees = 45.0f;  // half-angle off the view direction

    // Where the camera flies to so the object "occupies most of the view".
    glm::vec3     cameraPosition{ 0.0f, 0.0f, 0.0f };
    glm::vec3     cameraLookAt{ 0.0f, 0.0f, 0.0f };

    AnimationType animation = AnimationType::Rotate;
    float         animationAmount = 90.0f;   // degrees, units, factor or colour shift
    float         animationDuration = 1.5f;  // seconds

    // Runtime state, owned by InteractionSystem. Scenes leave these alone.
    bool          isActive = false;
    float         elapsed = 0.0f;
};

#endif
