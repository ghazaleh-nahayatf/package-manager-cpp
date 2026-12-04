#include "CommandHistory.h"
#include <stdexcept>

void CommandHistory::addCommand(const std::string &command)
{
    commands.push(command);
}

std::string CommandHistory::getLatestCommand()
{
    if (commands.isEmpty())
        throw std::runtime_error("History is empty");

    return commands.getTop();
}

std::string CommandHistory::removeLatestCommand()
{
    if (commands.isEmpty())
        throw std::runtime_error("History is empty");
    return commands.pop();
}

int CommandHistory::getHistorySize()
{
    return commands.getSize();
}

bool CommandHistory::isEmpty()
{
    return commands.isEmpty();
}

void CommandHistory::clearHistory()
{
    while (!commands.isEmpty())
    {
        commands.pop();
    }
}
Stack<std::string> CommandHistory::getCommands() const
{
    return commands;
}