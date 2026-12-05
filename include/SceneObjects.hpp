#pragma once

#include <glm/glm.hpp>

class SceneObject
{
protected:
    glm::vec3 color;
public:
    SceneObject(const glm::vec3& col) : color(col) {}
    virtual ~SceneObject() = default;
    virtual float getSDF(const glm::vec3& point) const = 0;
    virtual glm::vec3 getNormal(const glm::vec3& point) const = 0;
    glm::vec3 getColor() const {return color;}
};

class Sphere : public SceneObject 
{
    glm::vec3 center;
    float radius;
public:
    Sphere(const glm::vec3& c, float r, const glm::vec3& col);
    float getSDF(const glm::vec3& point) const override;
    glm::vec3 getNormal(const glm::vec3& point) const override;
};

class Box : public SceneObject 
{
    glm::vec3 center;
    glm::vec3 bounds;
public:
    Box(const glm::vec3& c, const glm::vec3& b, const glm::vec3& col);
    float getSDF(const glm::vec3& point) const override;
    glm::vec3 getNormal(const glm::vec3& point) const override;
};