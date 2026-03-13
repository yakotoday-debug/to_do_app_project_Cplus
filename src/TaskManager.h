#pragma once

#include "Storage.hpp"
#include <memory>
#include <optional>
#include <vector>

enum class TimeGroup {
    Now,
    Overdue,
    Future
};

class TaskManager {
private:
    std::vector<std::shared_ptr<Task>> tasks;
    std::unique_ptr<Storage> storage;
    int nextId;

    [[nodiscard]] TimeGroup getTimeGroup(const Task& task) const;
    void printGroupedTasks(const std::vector<std::shared_ptr<Task>>& source) const;
    void printOneTask(const Task& task) const;

public:
    explicit TaskManager(std::unique_ptr<Storage> storage);

    void addTask(const std::string& title,
                 Priority priority,
                 Category category,
                 const DateTime& dueTime);

    void completeTask(int id);

    [[nodiscard]] std::optional<std::shared_ptr<Task>> findTaskById(int id) const;

    void showAllTasks() const;
    void showTasksByCategory(Category category) const;

    void saveTasks();
    void loadTasks();

    [[nodiscard]] const std::vector<std::shared_ptr<Task>>& getTasks() const;
};