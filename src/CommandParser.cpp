#include "CommandParser.h"
#include <sstream>
#include <fstream>

CommandParser::CommandParser()
{
}

std::string CommandParser::parseCommand(const std::string& input, std::string& command, std::string& arg)
{
    std::istringstream iss(input);
    std::string token;
    
    if (!(iss >> command))
    {
        return "Error: Empty command.";
    }
    
    if (command == "add_task" || command == "remove_task" || command == "complete_task")
    {
        std::string flag;
        if (!(iss >> flag) || flag != "-name")
        {
            return "Error: Missing -name flag.";
        }
        
        std::string namePart;
        if (iss >> namePart)
        {
            if (namePart.front() == '{' && namePart.back() == '}')
            {
                arg = namePart.substr(1, namePart.length() - 2);
            }
            else if (namePart.front() == '{')
            {
                arg = namePart.substr(1);
                std::string nextPart;
                while (iss >> nextPart)
                {
                    if (nextPart.back() == '}')
                    {
                        arg += " " + nextPart.substr(0, nextPart.length() - 1);
                        break;
                    }
                    else
                    {
                        arg += " " + nextPart;
                    }
                }
            }
            else
            {
                arg = namePart;
            }
        }
        else
        {
            return "Error: Missing task name.";
        }
    }
    else if (command == "execute_file")
    {
        std::string flag;
        if (!(iss >> flag) || flag != "-file_path")
        {
            return "Error: Missing -file_path flag.";
        }
        
        std::string pathPart;
        if (iss >> pathPart)
        {
            if (pathPart.front() == '{' && pathPart.back() == '}')
            {
                arg = pathPart.substr(1, pathPart.length() - 2);
            }
            else if (pathPart.front() == '{')
            {
                arg = pathPart.substr(1);
                std::string nextPart;
                while (iss >> nextPart)
                {
                    if (nextPart.back() == '}')
                    {
                        arg += " " + nextPart.substr(0, nextPart.length() - 1);
                        break;
                    }
                    else
                    {
                        arg += " " + nextPart;
                    }
                }
            }
            else
            {
                arg = pathPart;
            }
        }
        else
        {
            return "Error: Missing file path.";
        }
    }
    else if (command == "list_tasks")
    {
        arg = "";
    }
    else
    {
        return "Error: Unknown command '" + command + "'. Available commands: add_task, remove_task, complete_task, list_tasks, execute_file.";
    }
    
    return "";
}

std::string CommandParser::executeFile(const std::string& filePath, TaskManager& manager)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        return "Error: Cannot open file '" + filePath + "'.";
    }
    
    std::string line;
    std::ostringstream result;
    bool firstResult = true;
    
    while (std::getline(file, line))
    {
        if (line.empty() || (line.find_first_not_of(" \t") == std::string::npos))
        {
            continue;
        }
        
        std::string commandResult = executeCommand(line, manager);
        if (!firstResult)
        {
            result << "\n";
        }
        result << commandResult;
        firstResult = false;
    }
    
    file.close();
    return result.str();
}

std::string CommandParser::executeCommand(const std::string& input, TaskManager& manager)
{
    std::string command, arg;
    std::string parseError = parseCommand(input, command, arg);
    
    if (!parseError.empty())
    {
        return parseError;
    }
    
    if (command == "add_task")
    {
        if (manager.addTask(arg))
        {
            return "Task '" + arg + "' added.";
        }
        else
        {
            return "Error: Task '" + arg + "' already exists.";
        }
    }
    else if (command == "remove_task")
    {
        if (manager.removeTask(arg))
        {
            return "Task '" + arg + "' removed.";
        }
        else
        {
            return "Error: Task '" + arg + "' not found.";
        }
    }
    else if (command == "complete_task")
    {
        if (manager.completeTask(arg))
        {
            return "Task '" + arg + "' completed.";
        }
        else
        {
            return "Error: Task '" + arg + "' not found.";
        }
    }
    else if (command == "list_tasks")
    {
        std::string taskList = manager.listTasks();
        int taskCount = manager.getTasks().size();
        return taskList + "\n" + std::to_string(taskCount) + " task" + (taskCount != 1 ? "s" : "") + " listed.";
    }
    else if (command == "execute_file")
    {
        return executeFile(arg, manager);
    }
    
    return "Error: Command execution failed.";
}

