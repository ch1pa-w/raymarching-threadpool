#pragma once

#include <vector>
#include <memory>
#include <glm/glm.hpp>
#include "SceneObjects.hpp"

class Scene
{
    std::vector<std::unique_ptr<SceneObject>> objects;
public:
    void addObject(std::unique_ptr<SceneObject> obj);
    float getGlobalSDF(const glm::vec3& point, SceneObject** closestObj) const;
    int getObjectsCount() const;
};