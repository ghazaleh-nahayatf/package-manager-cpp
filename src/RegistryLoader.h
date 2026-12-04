#pragma once

#include <string>
#include "PackageRegistry.h"

class RegistryLoader
{
public:
    void loadFromFile(const std::string &filePath,
                      PackageRegistry &registry);
};