#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "Scene.hpp"
#include "Errors.hpp"

class Render
{
    Scene& scene;
    int width;
    int height;

    glm::vec3 calcPixelColor(int x, int  y) const;
public:
    Render(Scene& s, int w, int h);

    void renderRegion(int startX, int startY, int endX, int endY, int side, std::vector<unsigned char>& buffer) const;
};

