#pragma once
#include <stdexcept>
#include <string>

class PackageManagerException : public std::runtime_error
{
public:
    PackageManagerException(const std::string &message)
        : std::runtime_error(message)
    {
    }
};

class PackageNotFoundException : public PackageManagerException
{
public:
    PackageNotFoundException(const std::string &name)
        : PackageManagerException("Package not found: " + name)
    {
    }
};

class PackageDependencyCycleException : public PackageManagerException
{
public:
    PackageDependencyCycleException(const std::string &path)
        : PackageManagerException("Dependency cycle detected: " + path)
    {
    }
};

class PackageInUseException : public PackageManagerException
{
public:
    PackageInUseException(const std::string &name)
        : PackageManagerException("Package is still required: " + name)
    {
    }
};

class InvalidCommandException : public PackageManagerException
{
public:
    InvalidCommandException()
        : PackageManagerException("Invalid command")
    {
    }
};

class PackageNotDirectlyInstalledException : public PackageManagerException
{
public:
    PackageNotDirectlyInstalledException(const std::string &name)
        : PackageManagerException("Package is not directly installed: " + name)
    {
    }
};