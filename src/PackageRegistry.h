#pragma once

#include "LinkedList.h"
#include "PackageDefinition.h"

class PackageRegistry
{
private:
    LinkedList<PackageDefinition *> packages;

public:
    PackageRegistry();
    ~PackageRegistry();

    PackageRegistry(const PackageRegistry &) = delete;
    PackageRegistry &operator=(const PackageRegistry &) = delete;

    void addPackage(PackageDefinition *package);
    PackageDefinition *findPackage(const std::string &name) const;
    bool containsPackage(const std::string &name) const;
    int getPackageCount() const;
    PackageDefinition *getPackageAt(int index) const;
};