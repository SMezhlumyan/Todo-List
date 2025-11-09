#include "TaskManager.h"
#include <sstream>

TaskManager::TaskManager()
{
}

bool TaskManager::addTask(const std::string& name)
{
    if (tasks.find(name) != tasks.end())
    {
        return false;
    }
    
    tasks.insert(std::make_pair(name, Task(name)));
    return true;
}

bool TaskManager::removeTask(const std::string& name)
{
    auto it = tasks.find(name);
    if (it == tasks.end())
    {
        return false;
    }
    
    tasks.erase(it);
    return true;
}

bool TaskManager::completeTask(const std::string& name)
{
    auto it = tasks.find(name);
    if (it == tasks.end())
    {
        return false;
    }
    
    it->second.complete();
    return true;
}

bool TaskManager::setTaskCompleted(const std::string& name, bool status)
{
    auto it = tasks.find(name);
    if (it == tasks.end())
    {
        return false;
    }
    
    it->second.setCompleted(status);
    return true;
}

std::string TaskManager::setTaskCompletion(const std::string& name, bool isComplete)
{
    auto it = tasks.find(name);
    if (it == tasks.end())
    {
        return "Error: Task '" + name + "' not found.";
    }
    
    if (it->second.isCompleted() == isComplete)
    {
        if (isComplete)
        {
            return "Task '" + name + "' is already completed.";
        }
        else
        {
            return "Task '" + name + "' is already pending.";
        }
    }
    
    it->second.setCompleted(isComplete);
    if (isComplete)
    {
        return "Task '" + name + "' marked as completed.";
    }
    else
    {
        return "Task '" + name + "' marked as pending.";
    }
}

std::string TaskManager::listTasks() const
{
    if (tasks.empty())
    {
        return "No tasks.";
    }
    
    std::ostringstream oss;
    for (const auto& pair : tasks)
    {
        oss << pair.second << "\n";
    }
    
    std::string result = oss.str();
    if (!result.empty() && result.back() == '\n')
    {
        result.pop_back();
    }
    
    return result;
}

const std::map<std::string, Task>& TaskManager::getTasks() const
{
    return tasks;
}

std::vector<Task> TaskManager::getAllTasks() const
{
    std::vector<Task> taskList;
    for (const auto& pair : tasks)
    {
        taskList.push_back(pair.second);
    }
    return taskList;
}

