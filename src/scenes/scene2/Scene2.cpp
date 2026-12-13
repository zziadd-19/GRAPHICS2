// Owner: Member 4
//
// Scene 2: the basement. Model loading from reference/lab4/model.h, one model
// matrix per object as in reference/lab5/6_multiple_lights.cpp.
// Models: Poly Haven (CC0), in assets/scene2/<name>/.

#include "scenes/scene2/Scene2.h"
#include "core/Model.h"
#include "core/Shapes.h"

#include <algorithm>
#include <memory>
#include <string>

namespace {
    // Loads assets/scene2/<id>/model.fbx and rebuilds its vertices so that it
    // stands on y = 0, centred on x / z, `height` metres tall.
    int addModel(Scene& scene, const std::string& id, float height,
                 const glm::vec3& position, float yawDegrees)
    {
        const std::string dir = std::string(ASSET_DIR) + "scene2/" + id;

        // Not from the labs: PreTransformVertices applies the FBX node transforms
        // (axis and unit conversion) that lab 4's loader would ignore.
        auto model = std::make_shared<Model>(dir + "/model.fbx", aiProcess_PreTransformVertices);

        Texture diffuse;
        diffuse.path = "textures/" + id + "_diff_1k.jpg";
        diffuse.type = "texture_diffuse";
        diffuse.id = TextureFromFile(diffuse.path.c_str(), dir);

        glm::vec3 low(1e9f), high(-1e9f);
        for (const Mesh& mesh : model->meshes)
            for (const Vertex& v : mesh.vertices) {
                low = glm::min(low, v.Position);
                high = glm::max(high, v.Position);
            }
        const float scale = height / std::max(high.y - low.y, 0.0001f);
        const glm::vec3 base((low.x + high.x) * 0.5f, low.y, (low.z + high.z) * 0.5f);

        std::vector<Mesh> meshes;
        for (Mesh& mesh : model->meshes) {
            std::vector<Vertex> vertices = mesh.vertices;
            for (Vertex& v : vertices)
                v.Position = (v.Position - base) * scale;
            meshes.emplace_back(vertices, mesh.indices, std::vector<Texture>{ diffuse });
        }
        model->meshes = meshes;

        SceneObject object;
        object.name = id;
        object.model = model;
        object.transform.position = position;
        object.transform.rotationDegrees.y = yawDegrees;
        object.initialTransform = object.transform;
        scene.objects.push_back(object);
        return (int)scene.objects.size() - 1;
    }

    void addInteraction(Scene& scene, int objectIndex, const glm::vec3& cameraPosition,
                        const glm::vec3& cameraLookAt, AnimationType animation,
                        float amount, float duration)
    {
        Interactable item;
        item.name = scene.objects[objectIndex].name;
        item.objectIndex = objectIndex;
        item.triggerDistance = 3.0f;
        item.triggerAngleDegrees = 50.0f;
        item.cameraPosition = cameraPosition;
        item.cameraLookAt = cameraLookAt;
        item.animation = animation;
        item.animationAmount = amount;
        item.animationDuration = duration;
        scene.interactables.push_back(item);
    }
}

void Scene2::load()
{
    if (isLoaded)
        return;

    bounds.min = glm::vec3(-6.0f, 0.0f, -6.0f);
    bounds.max = glm::vec3( 6.0f, 3.5f,  6.0f);
    spawnPoint = glm::vec3(0.0f, 0.0f, 4.5f);

    ground.init(ASSET_DIR "scene2/concrete.jpg", 12.0f, 4.0f);
    basement.init(6.0f, 3.5f);

    // Storage along the walls.
    addModel(*this, "steel_frame_shelves_01", 2.3f, { -4.0f, 0.0f, -5.6f },   0.0f);
    addModel(*this, "WoodenTable_03",         0.9f, { -5.3f, 0.0f, -1.5f },  90.0f);
    addModel(*this, "old_gas_mask",           0.4f, { -5.3f, 0.9f, -0.8f },  75.0f);
    addModel(*this, "barrel_03",              1.1f, { -5.3f, 0.0f, -4.6f },   0.0f);
    addModel(*this, "wooden_ladder",          2.8f, {  5.6f, 0.0f, -1.2f }, -90.0f);
    addModel(*this, "wheelchair_01",          1.2f, {  3.4f, 0.0f,  0.6f }, -35.0f);

    // The four interactive models.
    int chair = addModel(*this, "Rockingchair_01", 1.2f, {  0.0f, 0.0f, -1.0f },   0.0f);
    int crate = addModel(*this, "wooden_crate_02", 0.8f, {  3.9f, 0.0f, -4.4f },  15.0f);
    int stove = addModel(*this, "barrel_stove",    1.3f, {  0.8f, 0.0f, -5.2f },   0.0f);
    int bust  = addModel(*this, "marble_bust_01",  0.55f, { -5.3f, 0.9f, -2.1f }, 90.0f);

    // The empty chair rocks by itself.
    addInteraction(*this, chair, { 0.0f, 1.7f, 1.7f }, { 0.0f, 0.6f, -1.0f },
                   AnimationType::Rock, 14.0f, 4.0f);
    // The crate drags itself across the floor.
    addInteraction(*this, crate, { 3.0f, 2.0f, -1.6f }, { 3.0f, 0.4f, -4.4f },
                   AnimationType::Translate, -1.6f, 2.5f);
    // The furnace lights up (drawn in render).
    addInteraction(*this, stove, { 0.8f, 1.6f, -2.6f }, { 0.8f, 0.9f, -5.2f },
                   AnimationType::Flicker, 1.0f, 3.5f);
    // The bust swells while you watch.
    addInteraction(*this, bust, { -3.6f, 1.7f, -1.7f }, { -5.3f, 1.3f, -2.1f },
                   AnimationType::Scale, 1.7f, 2.5f);

    isLoaded = true;
}

void Scene2::update(float deltaTime)
{
    basement.update(deltaTime);
}

void Scene2::render(Shader& shader)
{
    // interactables[2] is the furnace.
    const bool burning = interactables[2].isActive && interactables[2].elapsed > 0.0f;
    if (burning)
        Shapes::scalePointLight(shader, 1, 5.0f);

    // The bulb is drawn wherever point light 0 has swung to this frame.
    glm::vec3 bulb(0.0f), spot(0.0f);
    glGetUniformfv(shader.ID, glGetUniformLocation(shader.ID, "pointLights[0].position"), &bulb.x);
    glGetUniformfv(shader.ID, glGetUniformLocation(shader.ID, "ceilingSpot.position"), &spot.x);
    basement.render(shader, bulb, spot);

    shader.setFloat("material.shininess", 32.0f);
    for (SceneObject& object : objects) {
        shader.setMat4("model", object.transform.getMatrix());
        shader.setVec3("objectTint", object.colorTint);
        object.model->Draw(shader);
    }
    shader.setVec3("objectTint", glm::vec3(1.0f));

    if (burning)
        basement.renderFire(shader, { 0.8f, 0.35f, -4.65f });

    ground.render(shader);
}
