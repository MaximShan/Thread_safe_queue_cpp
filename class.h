#pragma once

#include <queue>
#include <functional>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>

using namespace std;


template<typename T>
class safe_queue {
private:
    queue<T> queue_;
    mutable mutex mtx_;
    condition_variable cv_;

public:
    safe_queue() = default;
    ~safe_queue() = default;

    void push(T task) {
        {
            lock_guard<mutex> lock(mtx_);
            queue_.push(move(task));
        }
        cv_.notify_one();
    }

    T pop() {
        unique_lock<mutex> lock(mtx_);
        cv_.wait(lock, [this] { return !queue_.empty(); });
        T task = move(queue_.front());
        queue_.pop();
        return task;
    }

    bool empty() const {
        lock_guard<mutex> lock(mtx_);
        return queue_.empty();
    }

    size_t size() const {
        lock_guard<mutex> lock(mtx_);
        return queue_.size();
    }
};


class thread_pool {
private:
    vector<thread> workers_;
    safe_queue<function<void()>> tasks_;
    atomic<bool> stop_;
    unsigned int numThreads_;

    void work();

public:
    thread_pool();
    ~thread_pool();

    void submit(function<void()> task);
    bool has_tasks() const;
    size_t pending_tasks() const;
};
