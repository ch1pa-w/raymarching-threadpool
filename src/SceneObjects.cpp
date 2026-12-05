#include "SceneObjects.hpp"
#include <algorithm>

Sphere::Sphere(const glm::vec3& c, float r, const glm::vec3& col) : SceneObject(col), center(c), radius(r) {}

float Sphere::getSDF(const glm::vec3& point) const {
    return glm::length(point - center) - radius;
}

glm::vec3 Sphere::getNormal(const glm::vec3& point) const {
    return glm::normalize(point - center);
}

Box::Box(const glm::vec3& c, const glm::vec3& b, const glm::vec3& col) 
    : SceneObject(col), center(c), bounds(b) {}

float Box::getSDF(const glm::vec3& point) const {
    glm::vec3 p = point - center;
    glm::vec3 q = glm::abs(p) - bounds;
    
    float exteriorDist = glm::length(glm::max(q, glm::vec3(0.0f)));
    float interiorDist = std::min(std::max(q.x, std::max(q.y, q.z)), 0.0f);
    
    return exteriorDist + interiorDist;
}

glm::vec3 Box::getNormal(const glm::vec3& point) const {
    const float eps = 0.0001f;
    const glm::vec2 h(eps, 0.0f);
    
    float dx = getSDF(point + glm::vec3(h.x, h.y, h.y)) - getSDF(point - glm::vec3(h.x, h.y, h.y));
    float dy = getSDF(point + glm::vec3(h.y, h.x, h.y)) - getSDF(point - glm::vec3(h.y, h.x, h.y));
    float dz = getSDF(point + glm::vec3(h.y, h.y, h.x)) - getSDF(point - glm::vec3(h.y, h.y, h.x));
    
    return glm::normalize(glm::vec3(dx, dy, dz));
}