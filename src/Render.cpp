#include "Render.hpp"
#include <algorithm>

Render::Render(Scene& s, int w, int h) : scene(s), width(w), height(h) {
    if (scene.getObjectsCount() == 0) {throw EmptySceneRenderError(); }
}

glm::vec3 Render::calcPixelColor(int x, int y) const {
    glm::vec2 uv = glm::vec2(x, y) / glm::vec2(width, height) * 2.0f - 1.0f;

    uv.x *= static_cast<float>(width) / static_cast<float>(height);

    glm::vec3 rayOrigin(0.0f, 0.0f, -5.0f); //Perspectve
    // glm::vec3 rayOrigin(uv.x, uv.y, -5.0f); //Ortographic
    glm::vec3 rayDirection = glm::normalize(glm::vec3(uv.x, uv.y, 1.0f));

    float totalDistance = 0.0f;
    const int maxSteps = 100;
    const float maxDist = 100.0f;
    const float epsDist = 0.001f;
    int step = 0;
    while (totalDistance <= maxDist && step < maxSteps) {
        glm::vec3 currPoint = rayOrigin + rayDirection * totalDistance;
        SceneObject* closestObj = nullptr;
        float distToScene = scene.getGlobalSDF(currPoint, &closestObj);

        totalDistance += distToScene;

        if (distToScene < epsDist) {
            glm::vec3 hitPoint = rayOrigin + rayDirection * totalDistance;
            glm::vec3 normal = closestObj->getNormal(hitPoint);
            glm::vec3 objColor = closestObj->getColor();

            glm::vec3 lightDirection = glm::normalize(glm::vec3(1.0f, 1.0f, -1.0f));
            float diff = glm::max(glm::dot(normal, lightDirection), 0.0f);

            float shadow = 1.0f;
            glm::vec3 ShadowRayOrigin = hitPoint;
            float shadowDist = 0.0f;
            int shadowStep = 0;
            float distToSceneShadow = 0.0f;

            while (shadowDist < maxDist && shadowStep < maxSteps && distToSceneShadow > epsDist) {
                glm::vec3 shadowPoint = ShadowRayOrigin + lightDirection * shadowDist;
                float distToSceneShadow = scene.getGlobalSDF(shadowPoint, nullptr);
                if (distToSceneShadow < epsDist) shadow = 0.1f; 
                shadowDist += distToSceneShadow;
                shadowStep++;   
            }

            return objColor * diff * shadow;
        }
    }
    return glm::vec3(1.0f, 0.9f, 0.9f);
}

void Render::renderRegion(int startX, int startY, int endX, int endY, int side, std::vector<unsigned char>& buffer) const {

    if (startX < 0 || startY < 0 || startX >= endX || startY >= endY || endY > height) throw InvalidRegionBoundsError();
    int offsetX = side * width;
    int bufferWidth = width*2;
    for(int y = startY; y < endY; ++y) {
        for(int x = startX; x < endX; ++x) {
            glm::vec3 color = calcPixelColor(x,y);

            unsigned char r = static_cast<unsigned char>(glm::clamp(color.r, 0.0f, 1.0f) * 255.0f);
            unsigned char g = static_cast<unsigned char>(glm::clamp(color.g, 0.0f, 1.0f) * 255.0f);
            unsigned char b = static_cast<unsigned char>(glm::clamp(color.b, 0.0f, 1.0f) * 255.0f);
            unsigned char a = 255;

            int index = (y * bufferWidth + x + offsetX) * 4;

            buffer[index] = r;
            buffer[index + 1] = g;
            buffer[index + 2] = b;
            buffer[index + 3] = a;
        }
    }
}