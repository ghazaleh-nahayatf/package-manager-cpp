#include "CommandInterface.h"
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

CommandInterface::CommandInterface(PackageManager &manager)
    : manager(manager)
{
}

void CommandInterface::processCommand(const string &command)
{
    stringstream ss(command);

    string action;
    string packageName;
    string extra;

    ss >> action;

    if (action.empty())
        return;

    if (action == "install" || action == "remove")
    {
        if (!(ss >> packageName) || (ss >> extra))
        {
            cout << "Invalid command!\n";
            return;
        }
    }
    else if (action == "list" || action == "history" || action == "help")
    {
        if (ss >> extra)
        {
            cout << "Invalid command!\n";
            return;
        }
    }
    else
    {
        cout << "Unknown command!\n";
        return;
    }

    if (action == "install")
    {
        try
        {
            Queue<string> installPlan = manager.installQueue(packageName);

            if (manager.isDirectlyInstalled(packageName))
            {
                cout << "Package '" << packageName
                     << "' is already directly installed.\n";
                return;
            }

            bool promoteToDirect = installPlan.isEmpty();

            if (promoteToDirect)
            {
                cout << "Package '" << packageName
                     << "' is already installed as a dependency.\n";
                cout << "Promote to direct installation? [y/n]: ";
            }
            else
            {
                cout << "The following packages will be installed:\n";

                Queue<string> temp = installPlan;

                while (!temp.isEmpty())
                {
                    cout << "- " << temp.front() << '\n';
                    temp.dequeue();
                }

                cout << "Do you want to continue? (y/n): ";
            }

            string answer;
            getline(cin, answer);

            if (answer == "y" || answer == "Y")
            {
                manager.confirmInstall(installPlan, packageName);

                if (promoteToDirect)
                    cout << "Package promoted to direct installation successfully!\n";
                else
                    cout << "Installation completed successfully!\n";
            }
            else if (answer == "n" || answer == "N")
            {
                cout << "Installation cancelled.\n";
            }
            else
            {
                cout << "Invalid answer. Installation cancelled.\n";
            }
        }
        catch (const PackageManagerException &e)
        {
            cout << "Error: " << e.what() << '\n';
        }

        return;
    }

    if (action == "remove")
    {
        try
        {
            Queue<string> removePlan = manager.removeQueue(packageName);

            if (removePlan.isEmpty())
            {
                cout << "No packages need to be removed.\n";
                return;
            }

            cout << "The following packages will be removed:\n";

            Queue<string> temp = removePlan;

            while (!temp.isEmpty())
            {
                cout << "- " << temp.front() << '\n';
                temp.dequeue();
            }

            cout << "Do you want to continue? (y/n): ";

            string answer;
            getline(cin, answer);

            if (answer == "y" || answer == "Y")
            {
                manager.confirmRemove(removePlan, packageName);
                cout << "Removal completed successfully!\n";
            }
            else if (answer == "n" || answer == "N")
            {
                cout << "Removal cancelled.\n";
            }
            else
            {
                cout << "Invalid answer. Removal cancelled.\n";
            }
        }
        catch (const PackageManagerException &e)
        {
            cout << "Error: " << e.what() << '\n';
        }

        return;
    }

    if (action == "list")
    {
        int count = manager.getInstalledPackageCount();

        if (count == 0)
        {
            cout << "No packages are installed.\n";
            return;
        }

        cout << "Installed packages:\n";

        for (int i = 0; i < count; i++)
        {
            InstalledPackage *package = manager.getInstalledPackageAt(i);

            cout << "- " << package->getName();

            if (package->isDirectlyInstalled())
                cout << " (Direct)";
            else
                cout << " (Dependency)";

            cout << '\n';
        }

        return;
    }

    if (action == "history")
    {
        Stack<string> history = manager.getHistory();

        if (history.isEmpty())
        {
            cout << "No commands in history.\n";
            return;
        }

        cout << "Command history:\n";

        while (!history.isEmpty())
        {
            cout << "- " << history.pop() << '\n';
        }

        return;
    }

    if (action == "help")
    {
        cout << "Available commands:\n";
        cout << "install <package>\n";
        cout << "remove <package>\n";
        cout << "list\n";
        cout << "history\n";
        cout << "help\n";
        cout << "exit or quit\n";

        return;
    }
}

void CommandInterface::run()
{
    string command;

    while (true)
    {
        cout << "<Package Manager> ";

        if (!getline(cin, command))
        {
            cout << "\nGoodbye!\n";
            break;
        }

        stringstream ss(command);
        string action;
        ss >> action;

        if (action == "exit" || action == "quit")
        {
            string extra;

            if (ss >> extra)
            {
                cout << "Invalid command!\n";
                continue;
            }

            cout << "Goodbye!\n";
            break;
        }

        processCommand(command);
    }
}