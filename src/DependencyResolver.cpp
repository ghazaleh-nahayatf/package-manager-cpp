#include "DependencyResolver.h"

VisitInfo *DependencyResolver::findVisitInfo(const string &packageName)
{
    for (int i = 0; i < visitList.getSize(); i++)
    {
        VisitInfo *info = &visitList.getAt(i);

        if (info->packageName == packageName)
            return info;
    }

    return nullptr;
}

Queue<string> DependencyResolver::getInstallOrder(
    const string &packageName,
    PackageRegistry &registry,
    InstalledStore &installedStore)
{
    visitList.clear();
    dfsPath.clear();

    for (int i = 0; i < registry.getPackageCount(); i++)
    {
        PackageDefinition *package = registry.getPackageAt(i);

        VisitInfo info;

        info.packageName = package->getName();
        info.visited = false;
        info.visiting = false;

        visitList.addLast(info);
    }

    Queue<string> installQueue;

    dfs(packageName, registry, installQueue, installedStore);

    return installQueue;
}

void DependencyResolver::dfs(
    const string &packageName,
    PackageRegistry &registry,
    Queue<string> &installQueue,
    InstalledStore &installedStore)
{
    VisitInfo *info = findVisitInfo(packageName);

    if (info == nullptr)
        throw PackageNotFoundException(packageName);

    if (info->visiting)
    {
        string cyclePath;
        bool startAdding = false;

        for (int i = 0; i < dfsPath.getSize(); i++)
        {
            string name = dfsPath.getAt(i);

            if (name == packageName)
                startAdding = true;

            if (startAdding)
            {
                if (!cyclePath.empty())
                    cyclePath += " -> ";

                cyclePath += name;
            }
        }

        cyclePath += " -> " + packageName;

        throw PackageDependencyCycleException(cyclePath);
    }
    if (info->visited)
        return;

    if (installedStore.containsPackage(packageName))
        return;

    dfsPath.addLast(packageName);
    info->visiting = true;

    PackageDefinition *package = registry.findPackage(packageName);

    if (package == nullptr)
        throw PackageNotFoundException(installedPackage->getName());

    for (int i = 0; i < package->getDependencyCount(); i++)
    {
        string dependency = package->getDependency(i);
        dfs(dependency, registry, installQueue, installedStore);
    }

    info->visited = true;
    info->visiting = false;

    installQueue.enqueue(packageName);
    dfsPath.removeLast();
}

bool DependencyResolver::isRequiredByOthers(
    const string &packageName,
    PackageRegistry &registry,
    InstalledStore &installedStore,
    LinkedList<string> &removeList)
{
    for (int i = 0; i < installedStore.getPackageCount(); i++)
    {
        InstalledPackage *installedPackage = installedStore.getPackageAt(i);

        bool shouldBeRemoved = false;

        for (int k = 0; k < removeList.getSize(); k++)
        {
            if (removeList.getAt(k) == installedPackage->getName())
            {
                shouldBeRemoved = true;
                break;
            }
        }

        if (shouldBeRemoved)
            continue;

        PackageDefinition *package = registry.findPackage(installedPackage->getName());

        if (package == nullptr)
            throw PackageNotFoundException(installedPackage->getName());

        for (int j = 0; j < package->getDependencyCount(); j++)
        {
            if (package->getDependency(j) == packageName)
                return true;
        }
    }

    return false;
}

bool DependencyResolver::canRemove(
    const string &packageName,
    PackageRegistry &registry,
    InstalledStore &installedStore)
{
    InstalledPackage *package = installedStore.findPackage(packageName);

    if (package == nullptr)
        throw PackageNotFoundException(packageName);

    if (!package->isDirectlyInstalled())
        throw PackageNotDirectlyInstalledException(packageName);

    LinkedList<string> emptyList;

    if (isRequiredByOthers(packageName, registry, installedStore, emptyList))
        throw PackageInUseException(packageName);

    return true;
}

void DependencyResolver::dfsRemove(
    const string &packageName,
    PackageRegistry &registry,
    InstalledStore &installedStore,
    LinkedList<string> &removeList)
{
    bool alreadyAdded = false;

    for (int i = 0; i < removeList.getSize(); i++)
    {
        if (removeList.getAt(i) == packageName)
        {
            alreadyAdded = true;
            break;
        }
    }

    if (alreadyAdded)
        return;

    removeList.addLast(packageName);

    PackageDefinition *package = registry.findPackage(packageName);
    for (int i = 0; i < package->getDependencyCount(); i++)
    {
        string dependency = package->getDependency(i);

        if (!installedStore.containsPackage(dependency))
            continue;

        InstalledPackage *installedDependency = installedStore.findPackage(dependency);

        if (!installedDependency->isDirectlyInstalled() && !isRequiredByOthers(dependency, registry, installedStore, removeList))
        {
            dfsRemove(dependency, registry, installedStore, removeList);
        }
    }
}

Queue<string> DependencyResolver::removeOrder(
    const string &packageName,
    PackageRegistry &registry,
    InstalledStore &installedStore)
{
    canRemove(packageName, registry, installedStore);

    LinkedList<string> removeList;
    dfsRemove(packageName, registry, installedStore, removeList);

    Queue<string> removeQueue;

    for (int i = 0; i < removeList.getSize(); i++)
    {
        removeQueue.enqueue(removeList.getAt(i));
    }

    return removeQueue;
}