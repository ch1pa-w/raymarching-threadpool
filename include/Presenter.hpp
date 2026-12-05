#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include "Errors.hpp"

class Presenter {
    GLFWwindow* window;
    int renderWidth;
    int renderHeight;
    int winWidth;
    int winHeight;

    unsigned int shaderProgram;
    unsigned int VAO, VBO;
    unsigned int texture;

    void setupOpenGL();
public:
    Presenter(int ww, int wh, int rw, int rh);
    ~Presenter();

    void init();
    void processInput();
    bool shouldClose() const;
    void renderFrame(const std::vector<unsigned char>& buffer);
};