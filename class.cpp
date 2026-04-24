#include "class.h"
#include <iostream>

using namespace std;


thread_pool::thread_pool() : stop_(false) {
    numThreads_ = thread::hardware_concurrency();
    if (numThreads_ == 0) numThreads_ = 2;

    cout << "Создан пул потоков. Количество потоков: " << numThreads_ << "\n";

    for (unsigned int i = 0; i < numThreads_; ++i) {
        workers_.emplace_back(&thread_pool::work, this);
    }
}


thread_pool::~thread_pool() {
    stop_ = true;

    for (unsigned int i = 0; i < numThreads_; ++i) {
        tasks_.push([]() {});
    }

    for (auto& worker : workers_) {
        if (worker.joinable()) {
            worker.join();
        }
    }

    cout << "Пул потоков пуст\n";
}

void thread_pool::work() {
    while (true) {
        auto task = tasks_.pop();

        if (stop_) {
            break;
        }

        task();
    }
}


void thread_pool::submit(function<void()> task) {
    tasks_.push(move(task));
}


bool thread_pool::has_tasks() const {
    return !tasks_.empty();
}


size_t thread_pool::pending_tasks() const {
    return tasks_.size();
}