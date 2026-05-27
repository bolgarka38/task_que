#ifndef TASK_QUE_HPP_INCLUDED
#define TASK_QUE_HPP_INCLUDED

#include <vector>
#include <string>

class Task {
public:
    virtual void execute() = 0;
    virtual ~Task() = default;
};

class TaskQueue {
private:
    struct Item {
        Task* task;
        int priority;
    };
    std::vector<Item> heap;
    size_t max_size;

    void heapify_up(size_t idx) {
        while (idx > 0) {
            size_t parent = (idx - 1) / 2;
            if (heap[parent].priority >= heap[idx].priority)
                break;
            std::swap(heap[parent], heap[idx]);
            idx = parent;
        }
    }

    void heapify_down(size_t idx) {
        size_t n = heap.size();
        while (true) {
            size_t left = 2 * idx + 1;
            size_t right = 2 * idx + 2;
            size_t largest = idx;
            if (left < n && heap[left].priority > heap[largest].priority)
                largest = left;
            if (right < n && heap[right].priority > heap[largest].priority)
                largest = right;
            if (largest == idx) break;
            std::swap(heap[idx], heap[largest]);
            idx = largest;
        }
    }
public:
    explicit TaskQueue(size_t max_size) : max_size(max_size) {
        heap.reserve(max_size);
    }

    bool push(Task* task, int priority) {
        if (task == nullptr || heap.size() >= max_size)
            return false;
        heap.push_back({task, priority});
        heapify_up(heap.size() - 1);
        return true;
    }

    Task* pop() {
        if (heap.empty())
            return nullptr;
        Task* top = heap[0].task;
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty())
            heapify_down(0);
        return top;
    }

    bool is_empty() const { return heap.empty(); }
    size_t size() const { return heap.size(); }
};

#endif // TASK_QUE_HPP_INCLUDED
