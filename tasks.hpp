#ifndef TASKS_HPP_INCLUDED
#define TASKS_HPP_INCLUDED

#include "task_que.hpp"

class PrintTask : public Task {
    std::string msg;
public:
    explicit PrintTask(const std::string& msg) : msg(msg) {}
    void execute() override {
        std::cout << "PrintTask: " << msg << std::endl;
    }
};

class CalculationTask : public Task {
    int n;
public:
    explicit CalculationTask(int n) : n(n) {}
    void execute() override {
        double sum = (double)n * (n + 1) / 2;
        std::cout << "CalculationTask: 1+...+" << n << " = " << sum << std::endl;
    }
};

class ReverseTask : public Task {
    std::string text;
public:
    explicit ReverseTask(const std::string& text) : text(text) {}
    void execute() override {
        std::string rev(text.rbegin(), text.rend());
        std::cout << "ReverseTask: \"" << text << "\" -> \"" << rev << "\"" << std::endl;
    }
};

#endif // TASKS_HPP_INCLUDED
