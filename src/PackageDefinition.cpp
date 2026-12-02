#include "PackageDefinition.h"

int PackageDefinition::getDependencyCount() const
{
    return dependencies.getSize();
}

std::string PackageDefinition::getDependency(int index) const
{
    return dependencies.getAt(index);
}