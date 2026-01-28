#pragma once
#include <vector>
#include <string>
#include "Task.h"

class TaskManager {
public:
    void addTask(const std::string& title);
    void listTasks() const;
    bool markDoneByNumber(int number);     // 1-based
    bool deleteByNumber(int number);       // 1-based

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

    bool empty() const { return tasks.empty(); }

private:
    std::vector<Task> tasks;
};

