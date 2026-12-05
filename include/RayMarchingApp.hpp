#pragma once
#include "Presenter.hpp"
#include "Render.hpp"
#include "ThreadPool.hpp"
#include <chrono>
#include <iostream>
#include <atomic>

class RayMarchingApp{
    Presenter presenter;
public:
    RayMarchingApp();
    void run();
};