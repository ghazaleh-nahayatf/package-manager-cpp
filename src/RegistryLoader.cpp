#include "RegistryLoader.h"

#include <fstream>
#include <stdexcept>

#include "PackageDefinition.h"
#include "json.hpp"

using json = nlohmann::json;

void RegistryLoader::loadFromFile(
    const std::string &filePath,
    PackageRegistry &registry)
{
    std::ifstream file(filePath);

    if (!file.is_open())
        throw std::runtime_error("Cannot open registry file: " + filePath);

    json data;

    try
    {
        file >> data;
        if (file.bad())
            throw std::runtime_error("Error while reading registry file.");
    }
    catch (const json::parse_error &)
    {
        throw std::runtime_error("Invalid JSON format in registry file.");
    }

    if (!data.is_object())
        throw std::runtime_error("Registry must be a JSON object.");

    for (json::iterator it = data.begin(); it != data.end(); ++it)
    {
        if (!it.value().is_array())
            throw std::runtime_error(
                "Dependencies must be an array for package: " + it.key());

        for (int i = 0; i < static_cast<int>(it.value().size()); i++)
        {
            if (!it.value()[i].is_string())
                throw std::runtime_error(
                    "Invalid dependency in package: " + it.key());
        }
    }

    for (json::iterator it = data.begin(); it != data.end(); ++it)
    {
        PackageDefinition *package =
            new PackageDefinition(it.key());

        for (int i = 0; i < static_cast<int>(it.value().size()); i++)
        {
            package->addDependency(it.value()[i].get<std::string>());
        }

        registry.addPackage(package);
    }
}