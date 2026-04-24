#include <iostream>
#include <chrono>
#include <thread>
#include "class.h"
#include "Windows.h"

using namespace std;

mutex cout_mtx;

void test_task1() {
    lock_guard<mutex> lock(cout_mtx);
    cout << "[" << this_thread::get_id() << "] Задача 1\n";
    this_thread::sleep_for(chrono::milliseconds(500));
}

void test_task2() {
    lock_guard<mutex> lock(cout_mtx);
    cout << "[" << this_thread::get_id() << "] Задача 2\n";
    this_thread::sleep_for(chrono::milliseconds(500));
}

void test_task3() {
    lock_guard<mutex> lock(cout_mtx);
    cout << "[" << this_thread::get_id() << "] Задача 3\n";
    this_thread::sleep_for(chrono::milliseconds(500));
}

void test_task4() {
    lock_guard<mutex> lock(cout_mtx);
    cout << "[" << this_thread::get_id() << "] Задача 4\n";
    this_thread::sleep_for(chrono::milliseconds(500));
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    thread_pool pool;

    this_thread::sleep_for(chrono::milliseconds(100));

    for (int i = 0; i < 5; ++i) {
        cout << "\n--- Итерация " << i + 1 << " ---\n";

        pool.submit(test_task1);
        pool.submit(test_task2);

        cout << "Задач в очереди: " << pool.pending_tasks() << "\n";

        this_thread::sleep_for(chrono::seconds(1));
    }

    pool.submit(test_task3);
    pool.submit(test_task4);
    pool.submit(test_task1);

    cout << "Осталось задач: " << pool.pending_tasks() << "\n";

    while (pool.has_tasks()) {
        cout << "Осталось задач: " << pool.pending_tasks() << "\n";
        this_thread::sleep_for(chrono::milliseconds(500));
    }

    return 0;
}