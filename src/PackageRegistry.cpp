#include "PackageRegistry.h"

PackageRegistry::PackageRegistry()
{
}

PackageRegistry::~PackageRegistry()
{
    while (!packages.isEmpty())
    {
        PackageDefinition *package = packages.removeFirst();
        delete package;
    }
}

void PackageRegistry::addPackage(PackageDefinition *package)
{
    if (package == nullptr)
    {
        return;
    }

    if (containsPackage(package->getName()))
    {
        delete package;
        return;
    }

    packages.addLast(package);
}

PackageDefinition *PackageRegistry::findPackage(const std::string &name) const
{
    for (int i = 0; i < packages.getSize(); i++)
    {
        if (packages.getAt(i)->getName() == name)
            return packages.getAt(i);
    }
    return nullptr;
}
bool PackageRegistry::containsPackage(const std::string &name) const
{
    return findPackage(name) != nullptr;
}
PackageDefinition *PackageRegistry::getPackageAt(int index) const
{
    return packages.getAt(index);
}
int PackageRegistry::getPackageCount() const
{
    return packages.getSize();
}