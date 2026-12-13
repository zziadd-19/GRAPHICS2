#ifndef CAMERA_RIG_H
#define CAMERA_RIG_H

#include "camera/Camera.h"

#include <glm/glm.hpp>

// Owner: Member 2
//
// Wraps the lab 4 Camera (reference/lab4/camera.h, copied to camera/Camera.h)
// and adds everything the brief asks for on top of it:
//   - two perspective modes: first person (the player's eyes) and third person
//     (behind / over the shoulder, upper body visible)
//   - the four view buttons: Top, Front, Side, Perspective
//
// "Each view must frame the whole scene" and "the player must be able to move
// normally in every view", so the fixed views are framed from the scene bounds
// and the player keeps moving while one is active.
enum class ViewMode {
    FirstPerson,
    ThirdPerson,
    Top,
    Front,
    Side
};

class CameraRig {
public:
    void init(const glm::vec3& startPosition);

    // Follows the player each frame. In first person the camera sits at eye
    // height; in third person it trails behind by thirdPersonDistance.
    // Also reads the view keys (V, T, F, G) and the Up/Down arrows, which tilt
    // the view; Left/Right arrows turn it through the player's yaw.
    void update(float deltaTime, const glm::vec3& playerPosition, float playerYawDegrees);

    void setMode(ViewMode mode);
    ViewMode getMode() const { return mode; }

    // True for the two modes that follow the player (first / third person).
    bool isPerspectiveMode() const;

    // The Perspective button toggles between first and third person. From a
    // fixed view (Top / Front / Side) it returns to the last perspective mode.
    void togglePerspective();

    // Used by the Top / Front / Side views so they frame the whole room.
    void setSceneBounds(const glm::vec3& min, const glm::vec3& max);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix(float aspectRatio) const;

    // Member 3's horror effect adds a shake offset here; Member 4's
    // interaction system flies the camera to a fixed pose through these.
    void setShakeOffset(const glm::vec3& offset) { shakeOffset = offset; }
    void setOverride(const glm::vec3& position, const glm::vec3& lookAt);
    void clearOverride() { overrideActive = false; }

    glm::vec3 getPosition() const;
    glm::vec3 getForward() const;

private:
    // Eye, look-at target and up vector for whichever view is active now,
    // shake included. getViewMatrix, getPosition and getForward all read this.
    void resolveView(glm::vec3& eye, glm::vec3& target, glm::vec3& up) const;

    // Eye, target and up for the Top / Front / Side views, framed from the bounds.
    void computeFixedView(glm::vec3& eye, glm::vec3& target, glm::vec3& up) const;

    Camera    camera;
    ViewMode  mode = ViewMode::FirstPerson;
    ViewMode  lastPerspective = ViewMode::FirstPerson;

    // What first / third person look at. In third person it is not eye + Front,
    // because the camera sits above and behind the player but aims ahead of them.
    glm::vec3 lookTarget{ 0.0f, 0.0f, -1.0f };

    // The fixed views need the window aspect to fit the room. The projection
    // call is the only place that learns it, and it is const, hence mutable.
    mutable float aspect = 16.0f / 9.0f;

    glm::vec3 boundsMin{ -10.0f, 0.0f, -10.0f };
    glm::vec3 boundsMax{ 10.0f, 10.0f, 10.0f };

    glm::vec3 shakeOffset{ 0.0f };
    bool      overrideActive = false;
    glm::vec3 overridePosition{ 0.0f };
    glm::vec3 overrideLookAt{ 0.0f };

    float     eyeHeight = 1.7f;
    float     thirdPersonDistance = 12.0f;
    float     shoulderOffset = 0.6f;     // third person sits a little to the right
    float     thirdPersonElevation = 20.0f;  // degrees the camera sits above the player's head level
    float     lookAheadDistance = 8.0f;      // third person looks at a point this far ahead of the player
    float     pitchTurnSpeed = 90.0f;    // degrees per second, same as Player::turnSpeed
};

#endif
