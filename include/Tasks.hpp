#pragma once
#include <vector>
#include <algorithm>
#include "Render.hpp"

class Task
{
public:
    virtual ~Task() = default;
    virtual void execute() = 0;
};

class RenderTask : public Task
{
    Render& render;
    int startX, startY, endX, endY;
    int side;
    std::vector<unsigned char>& buffer;
public:
    RenderTask(Render& r, int sx, int sy, int ex, int ey, int s, std::vector<unsigned char>& buf);
    void execute() override;
};

class BlurTask : public Task 
{
    const std::vector<unsigned char>& inBuffer;
    std::vector<unsigned char>& outBuffer;
    int startX, startY, endX, endY;
    int bufferW, bufferH;
public:
    BlurTask(const std::vector<unsigned char>& in, std::vector<unsigned char>& out, int sx, int sy, int ex, int ey, int bw, int bh);
    void execute() override;
};