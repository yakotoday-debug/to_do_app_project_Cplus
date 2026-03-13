#pragma once

#include "DateTime.hpp"
#include <optional>
#include <string>

enum class Priority {
    Low,
    Medium,
    High
};

enum class Category {
    Work,
    Study,
    Personal
};

constexpr const char* priorityToString(Priority p) {
    switch (p) {
        case Priority::Low: return "Low";
        case Priority::Medium: return "Medium";
        case Priority::High: return "High";
    }
    return "Unknown";
}

constexpr const char* categoryToString(Category c) {
    switch (c) {
        case Category::Work: return "Work";
        case Category::Study: return "Study";
        case Category::Personal: return "Personal";
    }
    return "Unknown";
}

class Task {
private:
    int id;
    std::string title;
    bool completed;
    Priority priority;
    Category category;
    DateTime dueTime;

public:
    Task(int id,
         const std::string& title,
         Priority priority,
         Category category,
         const DateTime& dueTime);

    [[nodiscard]] int getId() const;
    [[nodiscard]] std::string getTitle() const;
    [[nodiscard]] bool isCompleted() const;
    [[nodiscard]] Priority getPriority() const;
    [[nodiscard]] Category getCategory() const;
    [[nodiscard]] DateTime getDueTime() const;

    void markCompleted();

    [[nodiscard]] std::string statusString() const;
};