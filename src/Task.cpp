#include "Task.h"

Task::Task(const std::string& taskName)
    : name(taskName), is_completed(false)
{
}

std::string Task::getName() const
{
    return name;
}

bool Task::isCompleted() const
{
    return is_completed;
}

void Task::complete()
{
    is_completed = true;
}

void Task::setCompleted(bool status)
{
    is_completed = status;
}

std::ostream& operator<<(std::ostream& os, const Task& task)
{
    if (task.is_completed)
    {
        os << "[X] " << task.name;
    }
    else
    {
        os << "[ ] " << task.name;
    }
    return os;
}

