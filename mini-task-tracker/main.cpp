#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

struct Task {
    std::string title;
    bool done;
};

void printMenu() {
    std::cout << "\nMini Task Tracker\n";
    std::cout << "1) Add task\n";
    std::cout << "2) List tasks\n";
    std::cout << "3) Mark task done\n";
    std::cout << "4) Save tasks\n";
    std::cout << "5) Load tasks\n";
    std::cout << "6) Delete task\n";
    std::cout << "0) Quit\n";
    std::cout << "Choose: ";
}

void addTask(std::vector<Task>& tasks) {
    std::cout << "Task title: ";
    std::string title;
    std::getline(std::cin, title);

    if (title.empty()) {
        std::cout << "No title entered.\n";
        return;
    }

    tasks.push_back({ title, false });
    std::cout << "Added.\n";
}

void listTasks(const std::vector<Task>& tasks) {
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

void markDone(std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "No tasks to mark.\n";
        return;
    }

    listTasks(tasks);
    std::cout << "Enter task number to mark done: ";

    int num = 0;
    std::cin >> num;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (num < 1 || num >(int)tasks.size()) {
        std::cout << "Invalid number.\n";
        return;
    }

    tasks[num - 1].done = true;
    std::cout << "Marked done.\n";
}

void deleteTask(std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "No tasks to delete.\n";
        return;
    }

    listTasks(tasks);
    std::cout << "Enter task number to delete: ";

    int num = 0;
    std::cin >> num;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (num < 1 || num >(int)tasks.size()) {
        std::cout << "Invalid number.\n";
        return;
    }

    tasks.erase(tasks.begin() + (num - 1));
    std::cout << "Deleted.\n";
}

bool saveTasks(const std::vector<Task>& tasks, const std::string& filename) {
    std::ofstream out(filename);
    if (!out) return false;

    for (const auto& t : tasks) {
        out << (t.done ? "1" : "0") << "|" << t.title << "\n";
    }
    return true;
}

bool loadTasks(std::vector<Task>& tasks, const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;

    tasks.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (line.size() < 3) continue;
        if (line[1] != '|') continue;

        bool done = (line[0] == '1');
        std::string title = line.substr(2);
        tasks.push_back({ title, done });
    }
    return true;
}

int main() {
    std::vector<Task> tasks;
    const std::string filename = "tasks.txt";

    while (true) {
        printMenu();

        int choice = -1;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) break;

        switch (choice) {
        case 1: addTask(tasks); break;
        case 2: listTasks(tasks); break;
        case 3: markDone(tasks); break;
        case 4:
            if (saveTasks(tasks, filename)) std::cout << "Saved to " << filename << "\n";
            else std::cout << "Save failed.\n";
            break;
        case 5:
            if (loadTasks(tasks, filename)) std::cout << "Loaded from " << filename << "\n";
            else std::cout << "Load failed (file missing?).\n";
            break;
        case 6: 
            deleteTask(tasks);
            break;
        default:
            std::cout << "Unknown option.\n";
        }
    }

    std::cout << "Bye!\n";
    return 0;
}
