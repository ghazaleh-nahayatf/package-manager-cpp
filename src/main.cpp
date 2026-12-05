#include <iostream>

#include "PackageRegistry.h"
#include "RegistryLoader.h"
#include "InstalledStore.h"
#include "CommandHistory.h"
#include "PackageManager.h"
#include "CommandInterface.h"

using namespace std;

int main()
{
    try
    {
        PackageRegistry registry;

        RegistryLoader loader;
        loader.loadFromFile("data/registry.json", registry);

        cout << "Registry loaded successfully!" << endl;

        InstalledStore installedStore;

        CommandHistory commandHistory;

        PackageManager manager(registry, installedStore, commandHistory);

        CommandInterface commandInterface(manager);
        commandInterface.run();
    }
    catch (const std::exception &e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}