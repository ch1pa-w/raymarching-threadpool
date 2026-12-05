#include "ThreadPool.hpp"

ThreadPool::ThreadPool() : stop(false), active_tasks(0) {}

void ThreadPool::workerloop() {
        bool process = true;
        while (process) {
            std::unique_ptr<Task> task;
            {
                std::unique_lock<std::mutex> lock(this->q_mtx);
                this->cv.wait(lock, [this] {return this->stop || !this->tasks.empty();});

                if (this->stop && this->tasks.empty()) process = false;

                task = std::move(this->tasks.front());
                this->tasks.pop();
            } 
            
            task->execute(); 

            {
                std::lock_guard<std::mutex> lock(this->q_mtx);
                this->active_tasks--;
                if (this->active_tasks == 0 && this->tasks.empty()) {
                    this->wait_cv.notify_all();
                }
            }
        }
}

void ThreadPool::init(int num_threads) {
    if (num_threads == 0) throw InvalidThreadCountError();

    for (int i = 0; i < num_threads; ++i) {
        workers.emplace_back(&ThreadPool::workerloop, this);
    }
}

void ThreadPool::add_task(std::unique_ptr<Task> task){
    {
        std::lock_guard<std::mutex> lock(q_mtx);
        if (stop) throw AddingInStoppedPoolError();
        tasks.push(std::move(task));
        active_tasks++;
    }
    cv.notify_one();
}

void ThreadPool::wait() {
    std::unique_lock<std::mutex> lock(q_mtx);
    wait_cv.wait(lock, [this] {return this->tasks.empty() && this->active_tasks == 0;});
}

ThreadPool::~ThreadPool() {
    {
        std::lock_guard<std::mutex> lock(q_mtx);
        stop = true;
    }
    cv.notify_all();
    for (std::thread& worker : workers) {
        worker.join();
    }
}