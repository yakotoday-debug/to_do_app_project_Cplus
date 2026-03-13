#include "TaskManager.hpp"
#include <iostream>
#include <stdexcept>

TaskManager::TaskManager(std::unique_ptr<Storage> storage)
    : storage(std::move(storage)), nextId(1) {}

void TaskManager::addTask(const std::string& title,
                          Priority priority,
                          Category category,
                          const DateTime& dueTime) {
    auto task = std::make_shared<Task>(nextId, title, priority, category, dueTime);
    tasks.push_back(task);
    nextId++;
}

void TaskManager::completeTask(int id) {
    auto task = findTaskById(id);

    if (!task.has_value()) {
        throw std::runtime_error("Task not found");
    }

    task.value()->markCompleted();
}

std::optional<std::shared_ptr<Task>> TaskManager::findTaskById(int id) const {
    for (const auto& task : tasks) {
        if (task->getId() == id) {
            return task;
        }
    }
    return std::nullopt;
}

TimeGroup TaskManager::getTimeGroup(const Task& task) const {
    const DateTime now = DateTime::now();
    const DateTime due = task.getDueTime();

    if (!task.isCompleted() && due < now) {
        return TimeGroup::Overdue;
    }

    if (due.sameDate(now)) {
        return TimeGroup::Now;
    }

    return TimeGroup::Future;
}

void TaskManager::printOneTask(const Task& task) const {
    std::cout << task.getId() << ". "
              << task.getTitle()
              << " [" << priorityToString(task.getPriority()) << "] "
              << "[" << categoryToString(task.getCategory()) << "] "
              << task.getDueTime().toString()
              << " (" << task.statusString() << ")\n";
}

void TaskManager::printGroupedTasks(const std::vector<std::shared_ptr<Task>>& source) const {
    std::cout << "NOW:\n";
    bool hasNow = false;
    for (const auto& task : source) {
        if (getTimeGroup(*task) == TimeGroup::Now) {
            printOneTask(*task);
            hasNow = true;
        }
    }
    if (!hasNow) {
        std::cout << "No tasks.\n";
    }

    std::cout << "\nOVERDUE:\n";
    bool hasOverdue = false;
    for (const auto& task : source) {
        if (getTimeGroup(*task) == TimeGroup::Overdue) {
            printOneTask(*task);
            hasOverdue = true;
        }
    }
    if (!hasOverdue) {
        std::cout << "No tasks.\n";
    }

    std::cout << "\nFUTURE:\n";
    bool hasFuture = false;
    for (const auto& task : source) {
        if (getTimeGroup(*task) == TimeGroup::Future) {
            printOneTask(*task);
            hasFuture = true;
        }
    }
    if (!hasFuture) {
        std::cout << "No tasks.\n";
    }
}

void TaskManager::showAllTasks() const {
    if (tasks.empty()) {
        std::cout << "No tasks found.\n";
        return;
    }

    printGroupedTasks(tasks);
}

void TaskManager::showTasksByCategory(Category category) const {
    std::vector<std::shared_ptr<Task>> filtered;

    for (const auto& task : tasks) {
        if (task->getCategory() == category) {
            filtered.push_back(task);
        }
    }

    if (filtered.empty()) {
        std::cout << "No tasks in this category.\n";
        return;
    }

    printGroupedTasks(filtered);
}

void TaskManager::saveTasks() {
    storage->save(tasks);
}

void TaskManager::loadTasks() {
    tasks = storage->load();

    int maxId = 0;
    for (const auto& task : tasks) {
        if (task->getId() > maxId) {
            maxId = task->getId();
        }
    }

    nextId = maxId + 1;
}

const std::vector<std::shared_ptr<Task>>& TaskManager::getTasks() const {
    return tasks;
}