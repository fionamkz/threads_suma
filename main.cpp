#include <iostream>
#include <thread>
#include <vector>
#include <random>
#include <mutex>

class SumTask {
private:
    int thread_id;
    int sum;

public:
    SumTask(int id) : thread_id(id), sum(0) {}

    void run() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(1, 1000);

        for (int i = 0; i < 100; ++i) {
            sum += dis(gen);
        }

        std::lock_guard<std::mutex> guard(print_mutex);
        std::cout << "Thread " << thread_id << " sum: " << sum << std::endl;
    }

    int getSum() const {
        return sum;
    }

    int getId() const {
        return thread_id;
    }

    static std::mutex print_mutex;
};

std::mutex SumTask::print_mutex;

int main() {
    const int THREAD_COUNT = 10;
    std::vector<std::thread> threads;
    std::vector<SumTask> tasks;

    for (int i = 0; i < THREAD_COUNT; ++i) {
        tasks.emplace_back(i + 1);
    }

    for (int i = 0; i < THREAD_COUNT; ++i) {
        threads.emplace_back(&SumTask::run, &tasks[i]);
    }

    for (auto& t : threads) {
        t.join();
    }

    //buscar thread con puntuacion mas alta
    int max_sum = 0;
    int max_id = -1;
    for (const auto& task : tasks) {
        if (task.getSum() > max_sum) {
            max_sum = task.getSum();
            max_id = task.getId();
        }
    }

    std::cout << "\nThread con puntuación más alta: Thread " << max_id << " con suma " << max_sum << std::endl;

    return 0;
}
