#pragma once

#include <string>

class InstalledPackage
{
private:
    std::string name;
    bool directlyInstalled;

public:
    InstalledPackage(const std::string &name, bool directlyInstalled);

    std::string getName() const;
    bool isDirectlyInstalled() const;

    void markAsDirect();
};