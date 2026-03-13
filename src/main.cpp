#include "TaskManager.hpp"
#include "Storage.hpp"
#include <iostream>
#include <limits>
#include <string>

Priority inputPriority() {
    int choice;
    std::cout << "Choose priority:\n";
    std::cout << "1. Low\n";
    std::cout << "2. Medium\n";
    std::cout << "3. High\n";
    std::cout << "Your choice: ";
    std::cin >> choice;

    if (choice == 1) return Priority::Low;
    if (choice == 2) return Priority::Medium;
    if (choice == 3) return Priority::High;

    throw std::runtime_error("Invalid priority");
}

Category inputCategory() {
    int choice;
    std::cout << "Choose category:\n";
    std::cout << "1. Work\n";
    std::cout << "2. Study\n";
    std::cout << "3. Personal\n";
    std::cout << "Your choice: ";
    std::cin >> choice;

    if (choice == 1) return Category::Work;
    if (choice == 2) return Category::Study;
    if (choice == 3) return Category::Personal;

    throw std::runtime_error("Invalid category");
}

DateTime inputDateTime() {
    std::string dateStr;
    std::string timeStr;

    std::cout << "Enter date (dd/mm/yy): ";
    std::cin >> dateStr;

    std::cout << "Enter time (hh:mm): ";
    std::cin >> timeStr;

    return DateTime::parse(dateStr, timeStr);
}

int main() {
    try {
        auto storage = std::make_unique<FileStorage>("tasks.txt");
        TaskManager manager(std::move(storage));
        manager.loadTasks();

        int choice = 0;

        while (choice != 6) {
            std::cout << "\n===== TASK PLANNER MENU =====\n";
            std::cout << "1. Add a task\n";
            std::cout << "2. Show all tasks\n";
            std::cout << "3. Complete task\n";
            std::cout << "4. Show by category\n";
            std::cout << "5. Save tasks\n";
            std::cout << "6. Exit\n";
            std::cout << "Enter your choice: ";
            std::cin >> choice;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (choice == 1) {
                std::string title;

                std::cout << "Enter task title: ";
                std::getline(std::cin, title);

                Priority priority = inputPriority();
                Category category = inputCategory();
                DateTime dueTime = inputDateTime();

                manager.addTask(title, priority, category, dueTime);
                std::cout << "Task added successfully.\n";
            }
            else if (choice == 2) {
                manager.showAllTasks();
            }
            else if (choice == 3) {
                int id;
                std::cout << "Enter task id: ";
                std::cin >> id;

                manager.completeTask(id);
                std::cout << "Task marked as completed.\n";
            }
            else if (choice == 4) {
                Category category = inputCategory();
                manager.showTasksByCategory(category);
            }
            else if (choice == 5) {
                manager.saveTasks();
                std::cout << "Tasks saved.\n";
            }
            else if (choice == 6) {
                manager.saveTasks();
                std::cout << "Goodbye!\n";
            }
            else {
                std::cout << "Invalid choice.\n";
            }
        }
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << '\n';
    }

    return 0;
}