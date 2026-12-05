#pragma once

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include "Tasks.hpp"
#include "Errors.hpp"

class ThreadPool
{
    std::vector<std::thread> workers;
    std::queue<std::unique_ptr<Task>> tasks;

    std::mutex q_mtx;
    std::condition_variable cv;
    std::condition_variable wait_cv;

    void workerloop();

    bool stop;
    int active_tasks;
public:
    ThreadPool();
    ~ThreadPool();
    void init(int num_threads);
    void add_task(std::unique_ptr<Task> task);
    void wait();
};