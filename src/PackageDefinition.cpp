#include "PackageDefinition.h"

PackageDefinition::PackageDefinition(const std::string &name)
    : name(name)
{
}

std::string PackageDefinition::getName() const
{
    return name;
}

void PackageDefinition::addDependency(const std::string &dependency)
{
    for (int i = 0; i < dependencies.getSize(); i++)
    {
        if (dependencies.getAt(i) == dependency)
            return;
    }

    dependencies.addLast(dependency);
}
int PackageDefinition::getDependencyCount() const
{
    return dependencies.getSize();
}

std::string PackageDefinition::getDependency(int index) const
{
    return dependencies.getAt(index);
}