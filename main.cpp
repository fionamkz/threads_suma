#include <thread>
#include <vector>
#include <random>
#include <algorithm>
#include <print>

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

        std::vector<int> numbers;
        for (int i = 0; i < 100; ++i) {
            int n = dis(gen);
            numbers.push_back(n);
            sum += n;
        }

        //mostrar suma y numeros
        std::println("Thread {} sum: {}", thread_id, sum);
    }

    int getSum() const {
        return sum;
    }

    int getId() const {
        return thread_id;
    }
};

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

    //ordenar por suma ascendente
    std::sort(tasks.begin(), tasks.end(),
              [](const SumTask& a, const SumTask& b) {
                  return a.getSum() < b.getSum();
              });

    const auto& winner = tasks.back();
    std::println("\nThread con puntuación más alta: Thread {} con suma {}",
                 winner.getId(), winner.getSum());

    return 0;
}
