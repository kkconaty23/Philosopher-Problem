// g++ -std=c++17 -pthread two_philosophers.cpp -o two_philosophers
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std::chrono_literals;

std::mutex fork_mtx[2]; // fork 0 (between P0-P1 left of P0), fork 1 (between P1-P0 right of P0)

void philosopher(int id, int rounds) {
    int left  = id;            // fork with same id
    int right = (id + 1) % 2;  // other fork

    // Enforce global order: always lock lower index first
    int first  = std::min(left, right);
    int second = std::max(left, right);

    for (int r = 1; r <= rounds; ++r) {
        // think
        std::cout << "Phil " << id << ": thinking (round " << r << ")\n";
        std::this_thread::sleep_for(500ms);

        // pick up forks in ordered fashion (mutual exclusion via two mutexes)
        fork_mtx[first].lock();
        fork_mtx[second].lock();

        // eat
        std::cout << "Phil " << id << ": eating   (round " << r << ")\n";
        std::this_thread::sleep_for(500ms);

        // put down forks
        fork_mtx[second].unlock();
        fork_mtx[first].unlock();
    }
}

int main() {
    const int ROUNDS = 5;
    std::thread p0(philosopher, 0, ROUNDS);
    std::thread p1(philosopher, 1, ROUNDS);
    p0.join();
    p1.join();
    return 0;
}
