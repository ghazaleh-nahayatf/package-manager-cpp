#pragma once

#include <string>
#include "LinkedList.h"
#include "Queue.h"
#include "PackageRegistry.h"
#include "InstalledStore.h"
#include "Exceptions.h"

using namespace std;

struct VisitInfo
{
    string packageName;
    bool visited;
    bool visiting;
};

class DependencyResolver
{
private:
    LinkedList<VisitInfo> visitList;
    LinkedList<string> dfsPath;

    void dfs(
        const string &packageName,
        PackageRegistry &registry,
        Queue<string> &installQueue,
        InstalledStore &installedStore);

    VisitInfo *findVisitInfo(const string &packageName);

public:
    Queue<string> getInstallOrder(
        const string &packageName,
        PackageRegistry &registry,
        InstalledStore &installedStore);

    bool isRequiredByOthers(
        const string &packageName,
        PackageRegistry &registry,
        InstalledStore &installedStore,
        LinkedList<string> &removeList);

    bool canRemove(
        const string &packageName,
        PackageRegistry &registry,
        InstalledStore &installedStore);

    void dfsRemove(
        const string &packageName,
        PackageRegistry &registry,
        InstalledStore &installedStore,
        LinkedList<string> &removeList);

    Queue<string> removeOrder(
        const string &packageName,
        PackageRegistry &registry,
        InstalledStore &installedStore);
};