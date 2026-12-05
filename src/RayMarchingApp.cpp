#include "RayMarchingApp.hpp"

#define W 1920
#define H 1080

bool HeartFunc(float x, float y) {
    float v1 = y - std::sqrt(std::fabs(x));
    return (v1*v1 + x*x ) <= 1.0f;
}

RayMarchingApp::RayMarchingApp() : presenter(W, H, W, H) {}

void RayMarchingApp::run()
{
    
    presenter.init();

    Scene scene;
    glm::vec3 colorStart(0.0f, 0.5f, 0.8f);
    glm::vec3 colorEnd(0.1f, 0.8f, 0.1f);
    for (int i = -4; i < 5; ++i) {
        for (int j = -4; j < 5; ++j){

            float u = (j + 4.0f) / 8.0f;
            float v = (i + 4.0f) / 8.0f;
            float blendFactor = (u + v) * 0.5f;
            glm::vec3 finalColor = glm::mix(colorStart, colorEnd, blendFactor);
            scene.addObject(std::make_unique<Box>(glm::vec3(j*1.0f, i*1.0f, 3.0f), glm::vec3(0.5f, 0.5f, 0.5f), finalColor));

            
        }
    }
    for (int i = -6; i < 5; ++i) {
        for (int j = -6; j < 5; ++j) {
            float mathX = j/4.5f;
            float mathY = i/2.5f;
            if (HeartFunc(mathX, mathY)) scene.addObject(std::make_unique<Sphere>(glm::vec3(j*1.0f, i*1.0f, 2.0f), 0.5f, glm::vec3(1.0f, 0.0f, 0.0f)));
        }
    }
    // scene.addObject(std::make_unique<Sphere>(glm::vec3(0.0f, 0.0f, 3.0f), 1.0f, glm::vec3(1.0f, 0.2f, 0.2f)));
    // scene.addObject(std::make_unique<Sphere>(glm::vec3(-2.0f, -2.0f, 3.5f), 1.0f, glm::vec3(1.0f, 0.2f, 0.2f)));
    // scene.addObject(std::make_unique<Box>(glm::vec3(3.0f, 0.0f, 3.0f), glm::vec3(0.8f, 0.8f, 0.8f), glm::vec3(0.2f, 0.4f, 1.0f)));
    Render render(scene, W/2, H);

    std::vector<unsigned char> pixelBuffer(W * H * 4);
    std::vector<unsigned char> blurBuffer(W * H * 4);

    std::atomic<std::vector<unsigned char>*> currBuffer(&pixelBuffer);

    ThreadPool pool;
    pool.init(8);

    std::thread runner([&](){
        int numChunksX = 4;
        int numChunksY = 4;
        int ChunkWidth = (W/2) / numChunksX;
        int ChunkHeight = H / numChunksY;

        std::thread singleThreadRunner([&](){
            std::chrono::high_resolution_clock::time_point single_start_time = std::chrono::high_resolution_clock::now();
            render.renderRegion(0, 0, W/2, H, 0, pixelBuffer);
            std::chrono::high_resolution_clock::time_point single_end_time = std::chrono::high_resolution_clock::now();
            long long single_duration = std::chrono::duration_cast<std::chrono::milliseconds>(single_end_time - single_start_time).count();
            std::cout << "Single thread RENDER duration: " << single_duration <<" ms" << std::endl;
        });

        std::chrono::high_resolution_clock::time_point pool_start_time = std::chrono::high_resolution_clock::now();

        for (int y = 0; y < numChunksY; ++y) {
            for (int x = 0; x < numChunksX; ++x) {
                int startX = x * ChunkWidth;
                int startY = y * ChunkHeight;
                int endX = std::min(startX + ChunkWidth, W/2);
                int endY = std::min(startY + ChunkHeight, H);

                pool.add_task(std::make_unique<RenderTask>(render, startX, startY, endX, endY, 1, pixelBuffer));
            }
        }

        std::thread poolTimerRender([&pool, pool_start_time]() {
            pool.wait();
            std::chrono::high_resolution_clock::time_point pool_end_time = std::chrono::high_resolution_clock::now();
            long long pool_duration = std::chrono::duration_cast<std::chrono::milliseconds>(pool_end_time - pool_start_time).count();
            std::cout << "ThreadPool Render duration: " << pool_duration << " ms" << std::endl;
        });

        if (singleThreadRunner.joinable()) singleThreadRunner.join();
        if (poolTimerRender.joinable()) poolTimerRender.join();

        blurBuffer = pixelBuffer;
        currBuffer = &blurBuffer;

        std::thread singleThreadBlurRunner([&](){
            std::chrono::high_resolution_clock::time_point single_start_time = std::chrono::high_resolution_clock::now();
            BlurTask leftBlur(pixelBuffer, blurBuffer, 0, 0, W/2, H, W, H );
            leftBlur.execute();
            std::chrono::high_resolution_clock::time_point single_end_time = std::chrono::high_resolution_clock::now();
            long long single_duration = std::chrono::duration_cast<std::chrono::milliseconds>(single_end_time - single_start_time).count();
            std::cout << "Single thread BLUR duration: " << single_duration <<" ms" << std::endl;
        });


        std::chrono::high_resolution_clock::time_point pool_blur_start_time = std::chrono::high_resolution_clock::now();

        for (int y = 0; y < numChunksY; ++y) {
            for (int x = 0; x < numChunksX; ++x) {
                int startX = (W/2) + x * ChunkWidth;
                int startY = y * ChunkHeight;
                int endX = std::min(startX + ChunkWidth, W);
                int endY = std::min(startY + ChunkHeight, H);

                pool.add_task(std::make_unique<BlurTask>(pixelBuffer, blurBuffer, startX, startY, endX, endY, W, H));
            }
        }

        std::thread poolTimerBlur([&pool, pool_blur_start_time]() {
            pool.wait();
            std::chrono::high_resolution_clock::time_point pool_end_time = std::chrono::high_resolution_clock::now();
            long long pool_duration = std::chrono::duration_cast<std::chrono::milliseconds>(pool_end_time - pool_blur_start_time).count();
            std::cout << "ThreadPool Blur duration: " << pool_duration << " ms" << std::endl;
        });

        if (singleThreadBlurRunner.joinable()) singleThreadBlurRunner.join();
        if (poolTimerBlur.joinable()) poolTimerBlur.join();
    });


    while (!presenter.shouldClose())
    {
        presenter.processInput();
        presenter.renderFrame(*currBuffer.load());
    }

    if (runner.joinable()) runner.join();
}