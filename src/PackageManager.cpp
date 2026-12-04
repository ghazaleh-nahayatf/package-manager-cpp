#include "PackageManager.h"

PackageManager::PackageManager(
    PackageRegistry &registry,
    InstalledStore &installedStore,
    CommandHistory &history)
    : registry(registry),
      installedStore(installedStore),
      history(history)
{
}

Queue<string> PackageManager::installQueue(const string &packageName)
{
    InstalledPackage *existingPackage = installedStore.findPackage(packageName);

    if (existingPackage != nullptr)
        return Queue<string>();

    return resolver.getInstallOrder(
        packageName,
        registry,
        installedStore);
}

void PackageManager::confirmInstall(
    const Queue<string> &installQueue,
    const string &rootPackageName)
{
    Queue<string> tempQueue = installQueue;

    InstalledPackage *rootExisting = installedStore.findPackage(rootPackageName);

    if (rootExisting != nullptr)
    {
        if (rootExisting->isDirectlyInstalled())
            return;

        rootExisting->markAsDirect();

        history.addCommand("install " + rootPackageName);
        return;
    }

    bool installationDone = false;

    while (!tempQueue.isEmpty())
    {
        string packageName = tempQueue.dequeue();

        if (installedStore.containsPackage(packageName))
            continue;

        bool directlyInstalled;
        if (packageName == rootPackageName)
            directlyInstalled = true;
        else
            directlyInstalled = false;

        InstalledPackage *newPackage = new InstalledPackage(packageName, directlyInstalled);

        installedStore.addPackage(newPackage);
        installationDone = true;
    }

    if (installationDone)
        history.addCommand("install " + rootPackageName);
}

Stack<string> PackageManager::getHistory()
{
    return history.getCommands();
}

Queue<string> PackageManager::removeQueue(const string &packageName)
{
    return resolver.removeOrder(
        packageName,
        registry,
        installedStore);
}

void PackageManager::confirmRemove(
    const Queue<string> &removeQueue,
    const string &rootPackageName)
{
    Queue<string> tempQueue = removeQueue;

    while (!tempQueue.isEmpty())
    {
        string packageName = tempQueue.dequeue();

        installedStore.removePackage(packageName);
    }

    history.addCommand("remove " + rootPackageName);
}

int PackageManager::getInstalledPackageCount() const
{
    return installedStore.getPackageCount();
}

InstalledPackage *PackageManager::getInstalledPackageAt(int index) const
{
    return installedStore.getPackageAt(index);
}

bool PackageManager::isDirectlyInstalled(const std::string &packageName) const
{
    InstalledPackage *package = installedStore.findPackage(packageName);

    return package != nullptr && package->isDirectlyInstalled();
}