#pragma once

#include <string>
#include "LinkedList.h"
#include "InstalledPackage.h"

class InstalledStore
{
private:
    LinkedList<InstalledPackage *> packages;

public:
    InstalledStore();
    ~InstalledStore();

    void addPackage(InstalledPackage *package);
    InstalledPackage *findPackage(const std::string &name) const;
    bool containsPackage(const std::string &name) const;
    bool removePackage(const std::string &name);
    int getPackageCount() const;
    InstalledPackage *getPackageAt(int index) const;
};