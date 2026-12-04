#pragma once

#include <string>

#include "PackageRegistry.h"
#include "InstalledStore.h"
#include "DependencyResolver.h"
#include "CommandHistory.h"
#include "InstalledPackage.h"
#include "Stack.h"
#include "Queue.h"

using namespace std;

class PackageManager
{
private:
    PackageRegistry &registry;
    InstalledStore &installedStore;
    CommandHistory &history;

    DependencyResolver resolver;

public:
    PackageManager(
        PackageRegistry &registry,
        InstalledStore &installedStore,
        CommandHistory &history);

    Queue<string> installQueue(const string &packageName);

    void confirmInstall(
        const Queue<string> &installQueue,
        const string &rootPackageName);

    Queue<string> removeQueue(const string &packageName);

    int getInstalledPackageCount() const;

    InstalledPackage *getInstalledPackageAt(int index) const;

    void confirmRemove(
        const Queue<string> &removeQueue,
        const string &rootPackageName);

    bool isDirectlyInstalled(const std::string &packageName) const;

    Stack<string> getHistory();
};