#include "Scene.hpp"

void Scene::addObject(std::unique_ptr<SceneObject> obj) {
    objects.push_back(std::move(obj));
}

float Scene::getGlobalSDF(const glm::vec3& point, SceneObject** closestObj) const {
    float minDist = 1e9f;
    SceneObject* closest = nullptr;

    for (const auto& obj : objects) {
        float dist = obj->getSDF(point);
        if(dist < minDist) {minDist = dist; closest = obj.get();}
        
    }
    if (closestObj != nullptr) {
        *closestObj = closest;
    }
    return minDist;
}

int Scene::getObjectsCount() const{
    return objects.size();
}

