#include "InstalledStore.h"

InstalledStore::InstalledStore()
{
}

InstalledStore::~InstalledStore()
{
    while (!packages.isEmpty())
    {
        InstalledPackage *package = packages.removeFirst();
        delete package;
    }
}
InstalledPackage *InstalledStore::findPackage(const std::string &name) const
{
    for (int i = 0; i < packages.getSize(); i++)
    {
        InstalledPackage *current = packages.getAt(i);

        if (current->getName() == name)
        {
            return current;
        }
    }

    return nullptr;
}
bool InstalledStore::containsPackage(const std::string &name) const
{
    return findPackage(name) != nullptr;
}
void InstalledStore::addPackage(InstalledPackage *package)
{
    if (package == nullptr)
    {
        return;
    }

    InstalledPackage *existing = findPackage(package->getName());

    if (existing != nullptr)
    {
        if (package->isDirectlyInstalled())
        {
            existing->markAsDirect();
        }

        delete package;
        return;
    }

    packages.addLast(package);
}
bool InstalledStore::removePackage(const std::string &name)
{
    for (int i = 0; i < packages.getSize(); i++)
    {
        InstalledPackage *current = packages.getAt(i);

        if (current->getName() == name)
        {
            delete packages.removeAt(i);
            return true;
        }
    }

    return false;
}
int InstalledStore::getPackageCount() const
{
    return packages.getSize();
}
InstalledPackage *InstalledStore::getPackageAt(int index) const
{
    return packages.getAt(index);
}