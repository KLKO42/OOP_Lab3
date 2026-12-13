#pragma once
#include "domain/InMemoryRepository.h"
#include <string>

class JsonFileRepository : public InMemoryRepository {
private:
    std::string filepath_;
    void load();

public:
    explicit JsonFileRepository(const std::string& filepath);
    void save() override;
};