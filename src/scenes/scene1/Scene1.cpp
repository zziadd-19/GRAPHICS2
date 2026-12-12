// Owner: Member 1
//
// Scene 1: the living room of the haunted house.
// Models placed to form a believable room: sofa and chair around a coffee table,
// bookshelf and cabinet along the back wall, lamp beside the sofa, clock and
// mirror on the walls.
//
// Lab reference: model loading from reference/lab4/model.h, transforms from
// reference/lab5/6_multiple_lights.cpp (translate, rotate, scale per object).

#include "scenes/scene1/Scene1.h"
#include "core/Model.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include <cmath>

namespace {
    // Helper: creates a SceneObject, copies transform into initialTransform.
    SceneObject makeObject(const std::string& name, const std::string& path,
                           glm::vec3 pos, glm::vec3 rot, glm::vec3 scl)
    {
        SceneObject obj;
        obj.name  = name;
        obj.model = std::make_shared<Model>(path);
        obj.transform.position        = pos;
        obj.transform.rotationDegrees = rot;
        obj.transform.scale           = scl;
        obj.initialTransform = obj.transform;
        return obj;
    }

    // An object with no model of its own: the scene draws it from boxes.
    SceneObject makeProp(const std::string& name, glm::vec3 pos, float yawDegrees)
    {
        SceneObject obj;
        obj.name = name;
        obj.transform.position = pos;
        obj.transform.rotationDegrees.y = yawDegrees;
        obj.initialTransform = obj.transform;
        return obj;
    }

    // Splits the cabinet's triangles: those inside the top drawer front become
    // their own Model, the rest stay. Numbers are in the model's own units.
    std::shared_ptr<Model> cutDrawer(Model& cabinet)
    {
        auto drawer = std::make_shared<Model>(cabinet);
        drawer->meshes.clear();
        std::vector<Mesh> body;

        for (Mesh& mesh : cabinet.meshes) {
            std::vector<unsigned int> inside, outside;
            for (size_t i = 0; i + 2 < mesh.indices.size(); i += 3) {
                glm::vec3 c = (mesh.vertices[mesh.indices[i]].Position +
                               mesh.vertices[mesh.indices[i + 1]].Position +
                               mesh.vertices[mesh.indices[i + 2]].Position) / 3.0f;
                bool front = std::fabs(c.x) < 0.445f && c.y > 0.19f && c.y < 0.41f && c.z > 0.25f;
                auto& out = front ? inside : outside;
                out.insert(out.end(), mesh.indices.begin() + i, mesh.indices.begin() + i + 3);
            }
            body.emplace_back(mesh.vertices, outside, mesh.textures);
            drawer->meshes.emplace_back(mesh.vertices, inside, mesh.textures);
        }
        cabinet.meshes = body;
        return drawer;
    }
}

void Scene1::load()
{
    if (isLoaded)
        return;

    bounds.min = glm::vec3(-7.0f, 0.0f, -7.0f);
    bounds.max = glm::vec3( 7.0f, 4.5f,  7.0f);
    spawnPoint = glm::vec3(0.0f, 0.0f, 4.5f);

    ground.init(ASSET_DIR "scene1/floor.png", 14.0f, 6.0f);
    room.init(7.0f, 4.5f);

    // Each model is centred on its own origin, so y is half its scaled height
    // to stand it on the floor.

    // --- 8 models, each unique, placed in a living-room layout ---
    // Indices 0-3 are non-interactive, 4-7 are the 4 interactables.

    // 0: Sofa — centre-left, facing inward
    objects.push_back(makeObject("Sofa",
        ASSET_DIR "scene1/sofa/model.obj",
        glm::vec3(-3.2f, 0.56f, -1.0f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(3.0f)));

    // 1: Coffee Table — centre of the room, in front of the sofa
    objects.push_back(makeObject("Table",
        ASSET_DIR "scene1/table/model.obj",
        glm::vec3(-1.1f, 0.33f, -1.0f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(1.7f)));

    // 2: Bookshelf — back wall
    objects.push_back(makeObject("Bookshelf",
        ASSET_DIR "scene1/bookshelf/model.obj",
        glm::vec3(-2.6f, 1.59f, -6.75f), glm::vec3(0.0f), glm::vec3(3.2f)));

    // 3: Clock — on the back wall, up high
    objects.push_back(makeObject("Clock",
        ASSET_DIR "scene1/clock/model.obj",
        glm::vec3(0.3f, 2.6f, -6.95f), glm::vec3(0.0f), glm::vec3(1.1f)));

    // 4: Chair — interactive (Rotate: spins around)
    objects.push_back(makeObject("Chair",
        ASSET_DIR "scene1/chair/model.obj",
        glm::vec3(-3.1f, 0.75f, 1.5f), glm::vec3(0.0f, 115.0f, 0.0f), glm::vec3(1.5f)));

    // 5: Cabinet/Dresser — interactive (Translate: drawer slides open)
    objects.push_back(makeObject("Cabinet",
        ASSET_DIR "scene1/cabinet/model.obj",
        glm::vec3(3.0f, 0.74f, -6.35f), glm::vec3(0.0f), glm::vec3(1.6f)));

    // 6: Lamp — interactive (ColorChange: turns on)
    objects.push_back(makeObject("Lamp",
        ASSET_DIR "scene1/lamp/model.obj",
        glm::vec3(-3.4f, 1.20f, -3.3f), glm::vec3(0.0f), glm::vec3(2.4f)));

    // 7: Mirror — interactive (Scale: zooms in creepily)
    objects.push_back(makeObject("Mirror",
        ASSET_DIR "scene1/mirror/model.obj",
        glm::vec3(3.0f, 2.45f, -6.95f), glm::vec3(0.0f), glm::vec3(1.7f)));

    // 8: the drawer slider. Only its x offset is used, while the cabinet's
    // interaction is running (see render).
    drawer = cutDrawer(*objects[5].model);
    objects.push_back(makeProp("Drawer", { 3.0f, 1.5f, -6.35f }, 0.0f));
    // 9: TV on the right wall, facing the sofa
    objects.push_back(makeProp("TV", { 6.92f, 1.9f, -1.0f }, -90.0f));
    // 10: the crooked lamp in the back-left corner
    objects.push_back(makeProp("CornerLamp", { -5.7f, 0.0f, -5.7f }, 45.0f));

    // --- interactables: drawer, chair, both lamps, mirror, TV ---

    Interactable chair;
    chair.name                = "Chair";
    chair.objectIndex         = 4;
    chair.triggerDistance      = 3.0f;
    chair.triggerAngleDegrees = 50.0f;
    chair.cameraPosition      = glm::vec3(-0.9f, 2.1f, 2.4f);
    chair.cameraLookAt        = glm::vec3(-3.1f, 0.7f, 1.5f);
    chair.animation           = AnimationType::Rotate;
    chair.animationAmount     = 360.0f;
    chair.animationDuration   = 2.0f;
    interactables.push_back(chair);

    Interactable cabinet;
    cabinet.name                = "Cabinet";
    cabinet.objectIndex         = 8;
    cabinet.triggerDistance      = 3.5f;
    cabinet.triggerAngleDegrees = 50.0f;
    cabinet.cameraPosition      = glm::vec3(3.0f, 2.5f, -4.1f);
    cabinet.cameraLookAt        = glm::vec3(3.0f, 1.0f, -5.7f);
    cabinet.animation           = AnimationType::Translate;
    cabinet.animationAmount     = 0.5f;   // metres the drawer comes out
    cabinet.animationDuration   = 1.2f;
    interactables.push_back(cabinet);

    Interactable lamp;
    lamp.name                = "Lamp";
    lamp.objectIndex         = 6;
    lamp.triggerDistance      = 3.0f;
    lamp.triggerAngleDegrees = 50.0f;
    lamp.cameraPosition      = glm::vec3(-1.2f, 2.2f, -1.9f);
    lamp.cameraLookAt        = glm::vec3(-3.4f, 1.4f, -3.3f);
    lamp.animation           = AnimationType::ColorChange;
    lamp.animationAmount     = 1.0f;
    lamp.animationDuration   = 1.0f;
    interactables.push_back(lamp);

    Interactable mirror;
    mirror.name                = "Mirror";
    mirror.objectIndex         = 7;
    mirror.triggerDistance      = 4.0f;
    mirror.triggerAngleDegrees = 50.0f;
    mirror.cameraPosition      = glm::vec3(3.0f, 2.45f, -3.9f);
    mirror.cameraLookAt        = glm::vec3(3.0f, 2.45f, -6.95f);
    mirror.animation           = AnimationType::Scale;
    mirror.animationAmount     = 1.3f;
    mirror.animationDuration   = 1.5f;
    interactables.push_back(mirror);

    Interactable tv;
    tv.name                = "TV";
    tv.objectIndex         = 9;
    tv.triggerDistance     = 4.0f;
    tv.triggerAngleDegrees = 50.0f;
    tv.cameraPosition      = glm::vec3(3.9f, 1.9f, -1.0f);
    tv.cameraLookAt        = glm::vec3(6.92f, 1.9f, -1.0f);
    tv.animation           = AnimationType::Screen;
    tv.animationDuration   = 4.0f;
    interactables.push_back(tv);

    Interactable cornerLamp;
    cornerLamp.name                = "CornerLamp";
    cornerLamp.objectIndex         = 10;
    cornerLamp.triggerDistance     = 3.5f;
    cornerLamp.triggerAngleDegrees = 50.0f;
    cornerLamp.cameraPosition      = glm::vec3(-3.4f, 2.2f, -3.4f);
    cornerLamp.cameraLookAt        = glm::vec3(-5.7f, 1.5f, -5.7f);
    cornerLamp.animation           = AnimationType::Flicker;
    cornerLamp.animationDuration   = 3.0f;
    interactables.push_back(cornerLamp);

    isLoaded = true;
}

void Scene1::update(float deltaTime)
{
    room.update(deltaTime);
    time += deltaTime;
}

void Scene1::render(Shader& shader)
{
    room.render(shader);
    for (auto& obj : objects) {
        if (!obj.model)
            continue;
        shader.setMat4("model", obj.transform.getMatrix());
        shader.setVec3("objectTint", obj.colorTint);
        shader.setFloat("material.shininess", 32.0f);
        obj.model->Draw(shader);
    }

    // The interactables are found by name of the object they point at.
    auto active = [&](int objectIndex) -> const Interactable* {
        for (const Interactable& item : interactables)
            if (item.objectIndex == objectIndex && item.isActive && item.elapsed > 0.0f)
                return &item;
        return nullptr;
    };

    // Corner lamp: hard on / off stutter while it is being used. The light's
    // colour was just set by LightManager, so scale that and horror, dimming
    // and lamp colour all still apply.
    float flicker = 1.0f;
    if (active(10))
        flicker = (std::sin(time * 37.0f) + std::sin(time * 23.7f) > 0.2f) ? 2.6f : 0.05f;
    for (const char* name : { "pointLights[3].ambient", "pointLights[3].diffuse", "pointLights[3].specular" }) {
        // Not from the labs: reading a uniform back, so only this one light changes.
        glm::vec3 value(0.0f);
        glGetUniformfv(shader.ID, glGetUniformLocation(shader.ID, name), &value.x);
        shader.setVec3(name, value * flicker);
    }

    // The drawer rides on the cabinet, pushed out along its front (+z), with a
    // wooden box behind the front panel.
    const SceneObject& cabinet = objects[5];
    float out = active(8) ? objects[8].transform.position.x - objects[8].initialTransform.position.x : 0.0f;
    glm::mat4 drawerMatrix = glm::translate(cabinet.transform.getMatrix(),
                                            glm::vec3(0.0f, 0.0f, out / cabinet.transform.scale.z));
    shader.setVec3("objectTint", cabinet.colorTint);
    shader.setMat4("model", drawerMatrix);
    drawer->Draw(shader);
    if (out > 0.001f)   // closed, it would poke through the carved front
        room.renderDrawerBox(shader, drawerMatrix);

    room.renderFireplace(shader, { 0.3f, 0.0f, -7.0f });
    room.renderTv(shader, objects[9].transform.getMatrix(), active(9) != nullptr);
    room.renderCornerLamp(shader, objects[10].transform.getMatrix(), flicker);
    shader.setVec3("objectTint", glm::vec3(1.0f));

    ground.render(shader);
}
