#pragma once

#include <string>
#include "PackageManager.h"

class CommandInterface
{
private:
    PackageManager &manager;

public:
    CommandInterface(PackageManager &manager);
    void processCommand(const string &command);
    void run();
};