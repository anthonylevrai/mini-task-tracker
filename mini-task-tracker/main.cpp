#include <iostream>
#include <string>
#include <limits>
#include "TaskManager.h"

static void printMenu() {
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

static int readInt() {
    int x = 0;
    std::cin >> x;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return x;
}

static std::string readLine(const char* prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

int main() {
    TaskManager tm;
    const std::string filename = "tasks.txt";

    while (true) {
        printMenu();
        int choice = readInt();

        if (choice == 0) break;

        switch (choice) {
        case 1: {
            std::string title = readLine("Task title: ");
            if (title.empty()) std::cout << "No title entered.\n";
            else { tm.addTask(title); std::cout << "Added.\n"; }
            break;
        }
        case 2:
            tm.listTasks();
            break;

        case 3: {
            tm.listTasks();
            int num = readInt();
            if (!tm.markDoneByNumber(num)) std::cout << "Invalid number.\n";
            else std::cout << "Marked done.\n";
            break;
        }
        case 4:
            if (tm.saveToFile(filename)) std::cout << "Saved to " << filename << "\n";
            else std::cout << "Save failed.\n";
            break;

        case 5:
            if (tm.loadFromFile(filename)) std::cout << "Loaded from " << filename << "\n";
            else std::cout << "Load failed (file missing?).\n";
            break;

        case 6: {
            tm.listTasks();
            int num = readInt();
            if (!tm.deleteByNumber(num)) std::cout << "Invalid number.\n";
            else std::cout << "Deleted.\n";
            break;
        }
        default:
            std::cout << "Unknown option.\n";
            break;
        }
    }

    std::cout << "Bye!\n";
    return 0;
}
