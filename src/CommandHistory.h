#pragma once

#include <string>
#include "Stack.h"

class CommandHistory
{
private:
    Stack<std::string> commands;

public:
    void addCommand(const std::string &command);
    std::string getLatestCommand();
    std::string removeLatestCommand();
    int getHistorySize();
    Stack<std::string> getCommands() const;
    bool isEmpty();
    void clearHistory();
};