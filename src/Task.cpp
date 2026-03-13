#include "Task.hpp"
#include <stdexcept>

Task::Task(int id,
           const std::string& title,
           Priority priority,
           Category category,
           const DateTime& dueTime)
    : id(id),
      title(title),
      completed(false),
      priority(priority),
      category(category),
      dueTime(dueTime) {
    if (title.empty()) {
        throw std::invalid_argument("Task title cannot be empty");
    }
}

int Task::getId() const {
    return id;
}

std::string Task::getTitle() const {
    return title;
}

bool Task::isCompleted() const {
    return completed;
}

Priority Task::getPriority() const {
    return priority;
}

Category Task::getCategory() const {
    return category;
}

DateTime Task::getDueTime() const {
    return dueTime;
}

void Task::markCompleted() {
    completed = true;
}

std::string Task::statusString() const {
    if (completed) {
        return "done";
    }
    return "not done";
}