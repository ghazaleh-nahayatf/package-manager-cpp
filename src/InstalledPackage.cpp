#include "InstalledPackage.h"

InstalledPackage::InstalledPackage(const std::string &name, bool directlyInstalled)
{
    this->name = name;
    this->directlyInstalled = directlyInstalled;
}
std::string InstalledPackage::getName() const
{
    return name;
}
bool InstalledPackage::isDirectlyInstalled() const
{
    return directlyInstalled;
}
void InstalledPackage::markAsDirect()
{
    directlyInstalled = true;
}
