#include "Storage.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

FileStorage::FileStorage(const std::string& filename) : filename(filename) {}

void FileStorage::save(const std::vector<std::shared_ptr<Task>>& tasks) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for saving");
    }

    for (const auto& task : tasks) {
        const DateTime due = task->getDueTime();

        file << task->getId() << '|'
             << task->getTitle() << '|'
             << task->isCompleted() << '|'
             << static_cast<int>(task->getPriority()) << '|'
             << static_cast<int>(task->getCategory()) << '|'
             << due.day << '|'
             << due.month << '|'
             << due.year << '|'
             << due.hour << '|'
             << due.minute << '\n';
    }
}

std::vector<std::shared_ptr<Task>> FileStorage::load() {
    std::vector<std::shared_ptr<Task>> tasks;
    std::ifstream file(filename);

    if (!file.is_open()) {
        return tasks;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);

        std::string idStr;
        std::string title;
        std::string completedStr;
        std::string priorityStr;
        std::string categoryStr;
        std::string dayStr;
        std::string monthStr;
        std::string yearStr;
        std::string hourStr;
        std::string minuteStr;

        std::getline(ss, idStr, '|');
        std::getline(ss, title, '|');
        std::getline(ss, completedStr, '|');
        std::getline(ss, priorityStr, '|');
        std::getline(ss, categoryStr, '|');
        std::getline(ss, dayStr, '|');
        std::getline(ss, monthStr, '|');
        std::getline(ss, yearStr, '|');
        std::getline(ss, hourStr, '|');
        std::getline(ss, minuteStr);

        DateTime due;
        due.day = std::stoi(dayStr);
        due.month = std::stoi(monthStr);
        due.year = std::stoi(yearStr);
        due.hour = std::stoi(hourStr);
        due.minute = std::stoi(minuteStr);

        auto task = std::make_shared<Task>(
            std::stoi(idStr),
            title,
            static_cast<Priority>(std::stoi(priorityStr)),
            static_cast<Category>(std::stoi(categoryStr)),
            due
        );

        if (completedStr == "1") {
            task->markCompleted();
        }

        tasks.push_back(task);
    }

    return tasks;
}