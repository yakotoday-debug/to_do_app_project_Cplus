#pragma once

#include "Task.hpp"
#include <memory>
#include <vector>
#include <string>

class Storage {
public:
    virtual ~Storage() = default;

    virtual void save(const std::vector<std::shared_ptr<Task>>& tasks) = 0;
    virtual std::vector<std::shared_ptr<Task>> load() = 0;
};

class FileStorage : public Storage {
private:
    std::string filename;

public:
    explicit FileStorage(const std::string& filename);

    void save(const std::vector<std::shared_ptr<Task>>& tasks) override;
    std::vector<std::shared_ptr<Task>> load() override;
};