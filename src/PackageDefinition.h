#pragma once

#include <string>
#include "LinkedList.h"

class PackageDefinition
{
private:
    std::string name;
    LinkedList<std::string> dependencies;

public:
    PackageDefinition(const std::string &name);

    std::string getName() const;

    void addDependency(const std::string &dependency);

    int getDependencyCount() const;
    std::string getDependency(int index) const;
};