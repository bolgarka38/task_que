#include <iostream>
#include <vector>
#include <string>
#include "tasks.hpp"


int main() {
    setlocale(LC_ALL, "Russian");
    TaskQueue queue(4);

    Task* t1 = new PrintTask("Hello, World!");
    Task* t2 = new CalculationTask(5);
    Task* t3 = new ReverseTask("Hello, World!");
    Task* t4 = new PrintTask("Another print");
    Task* t5 = new CalculationTask(100);

    std::cout << "Добавление задач" << std::endl;
    std::cout << "Push PrintTask (приоритет 3): "
              << (queue.push(t1, 3) ? "OK" : "FAIL") << std::endl;
    std::cout << "Push CalculationTask (приоритет 8): "
              << (queue.push(t2, 8) ? "OK" : "FAIL") << std::endl;
    std::cout << "Push ReverseTask (приоритет 5): "
              << (queue.push(t3, 5) ? "OK" : "FAIL") << std::endl;
    std::cout << "Push PrintTask (приоритет 1): "
              << (queue.push(t4, 1) ? "OK" : "FAIL") << std::endl;
    std::cout << "Push лишняя задача (приоритет 10): "
              << (queue.push(t5, 10) ? "OK" : "FAIL (queue full)") << std::endl;

    delete t5;

    std::cout << "\nТекущий размер очереди: " << queue.size() << std::endl;

    std::cout << "\nВыполняем задачи" << std::endl;
    while (!queue.is_empty()) {
        Task* t = queue.pop();
        t->execute();
        delete t;
    }

    return 0;
}
