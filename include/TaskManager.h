#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <string>
#include <map>
#include <vector>
#include "Task.h"

class TaskManager
{
private:
    std::map<std::string, Task> tasks;

public:
    TaskManager();
    
    bool addTask(const std::string& name);
    bool removeTask(const std::string& name);
    bool completeTask(const std::string& name);
    bool setTaskCompleted(const std::string& name, bool status);
    std::string setTaskCompletion(const std::string& name, bool isComplete);
    std::string listTasks() const;
    
    const std::map<std::string, Task>& getTasks() const;
    std::vector<Task> getAllTasks() const;
};

#endif // TASKMANAGER_H

