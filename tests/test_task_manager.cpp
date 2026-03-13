#include "TaskManager.hpp"
#include "Storage.hpp"
#include <gtest/gtest.h>

class MockStorage : public Storage {
public:
    std::vector<std::shared_ptr<Task>> data;

    void save(const std::vector<std::shared_ptr<Task>>& tasks) override {
        data = tasks;
    }

    std::vector<std::shared_ptr<Task>> load() override {
        return data;
    }
};

TEST(TaskTest, EmptyTitleThrowsException) {
    DateTime dt{13, 3, 26, 18, 0};
    EXPECT_THROW(Task(1, "", Priority::Low, Category::Work, dt), std::invalid_argument);
}

TEST(TaskManagerTest, AddTaskWorks) {
    auto storage = std::make_unique<MockStorage>();
    TaskManager manager(std::move(storage));

    DateTime dt{13, 3, 26, 18, 0};
    manager.addTask("Learn C++", Priority::High, Category::Study, dt);

    EXPECT_EQ(manager.getTasks().size(), 1);
    EXPECT_EQ(manager.getTasks()[0]->getTitle(), "Learn C++");
}

TEST(TaskManagerTest, CompleteTaskWorks) {
    auto storage = std::make_unique<MockStorage>();
    TaskManager manager(std::move(storage));

    DateTime dt{13, 3, 26, 18, 0};
    manager.addTask("Write homework", Priority::Medium, Category::Study, dt);
    manager.completeTask(1);

    EXPECT_TRUE(manager.getTasks()[0]->isCompleted());
}

TEST(TaskManagerTest, FindTaskByIdWorks) {
    auto storage = std::make_unique<MockStorage>();
    TaskManager manager(std::move(storage));

    DateTime dt{13, 3, 26, 18, 0};
    manager.addTask("Task A", Priority::Low, Category::Work, dt);

    auto result = manager.findTaskById(1);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value()->getTitle(), "Task A");
}

TEST(TaskManagerTest, FindTaskByIdReturnsNulloptForMissingTask) {
    auto storage = std::make_unique<MockStorage>();
    TaskManager manager(std::move(storage));

    auto result = manager.findTaskById(100);
    EXPECT_FALSE(result.has_value());
}