#include "TaskManager.h"
#include <iostream>
#include <fstream>

void TaskManager::addTask(const std::string& title) {
    if (title.empty()) return;
    tasks.push_back(Task{ title, false });
}

void TaskManager::listTasks() const {
    if (tasks.empty()) {
        std::cout << "No tasks yet.\n";
        return;
    }

    for (size_t i = 0; i < tasks.size(); i++) {
        std::cout << (i + 1) << ") "
            << (tasks[i].done ? "[x] " : "[ ] ")
            << tasks[i].title << "\n";
    }
}

bool TaskManager::markDoneByNumber(int number) {
    if (number < 1 || number >(int)tasks.size()) return false;
    tasks[number - 1].done = true;
    return true;
}

bool TaskManager::deleteByNumber(int number) {
    if (number < 1 || number >(int)tasks.size()) return false;
    tasks.erase(tasks.begin() + (number - 1));
    return true;
}

bool TaskManager::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) return false;

    for (const auto& t : tasks) {
        out << (t.done ? "1" : "0") << "|" << t.title << "\n";
    }
    return true;
}

bool TaskManager::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;

    tasks.clear();

    std::string line;
    while (std::getline(in, line)) {
        if (line.size() < 3) continue;
        if (line[1] != '|') continue;

        bool done = (line[0] == '1');
        std::string title = line.substr(2);
        tasks.push_back(Task{ title, done });
    }
    return true;
}
