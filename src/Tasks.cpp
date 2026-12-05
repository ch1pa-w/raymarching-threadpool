#include "Tasks.hpp"

RenderTask::RenderTask(Render& r, int sx, int sy, int ex, int ey, int s, std::vector<unsigned char>& buf) 
: render(r), startX(sx), startY(sy), endX(ex), endY(ey), side(s), buffer(buf) {}

void RenderTask::execute() {
    render.renderRegion(startX, startY, endX, endY, side, buffer);
}

BlurTask::BlurTask(const std::vector<unsigned char>& in, std::vector<unsigned char>& out, int sx, int sy, int ex, int ey, int bw, int bh) : inBuffer(in), outBuffer(out), startX(sx), startY(sy), endX(ex), endY(ey), bufferW(bw), bufferH(bh) {}

void BlurTask::execute() {
    const int kernel[5][5] {
        { 1,  4,  6,  4,  1 },
        { 4, 16, 24, 16,  4 },
        { 6, 24, 36, 24,  6 },
        { 4, 16, 24, 16,  4 },            
        { 1,  4,  6,  4,  1 }
    };

    for (int y = startY; y < endY; ++y) {
        for (int x = startX; x < endX; ++x) {
            int r = 0, g = 0, b = 0;

            for (int i = -2; i <= 2; ++i){
                for (int j = -2; j <= 2; ++j) {
                    int nx = std::min(std::max(x + j, 0), bufferW - 1);
                    int ny = std::min(std::max(y + i, 0), bufferH - 1);

                    int idx = (ny * bufferW + nx) * 4;

                    int weight = kernel[i + 2][j + 2];

                    r += inBuffer[idx] * weight; 
                    g += inBuffer[idx + 1] * weight; 
                    b += inBuffer[idx + 2] * weight; 
                }                
            }

            int outIdx = (y * bufferW + x) * 4;
            outBuffer[outIdx] = static_cast<unsigned char>(r / 256);
            outBuffer[outIdx + 1] = static_cast<unsigned char>(g / 256);
            outBuffer[outIdx + 2] = static_cast<unsigned char>(b / 256);
            outBuffer[outIdx + 3] = 255;
        }
    }
}