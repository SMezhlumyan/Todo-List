#ifndef COMMANDPARSER_H
#define COMMANDPARSER_H

#include <string>
#include "TaskManager.h"

class CommandParser
{
public:
    CommandParser();
    
    std::string executeCommand(const std::string& input, TaskManager& manager);
    
private:
    std::string parseCommand(const std::string& input, std::string& command, std::string& arg);
    std::string executeFile(const std::string& filePath, TaskManager& manager);
};

#endif // COMMANDPARSER_H

