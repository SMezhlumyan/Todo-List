#ifndef TASK_H
#define TASK_H

#include <string>
#include <iostream>

class Task
{
private:
    std::string name;
    bool is_completed;

public:
    Task(const std::string& taskName);
    
    std::string getName() const;
    bool isCompleted() const;
    void complete();
    void setCompleted(bool status);
    
    friend std::ostream& operator<<(std::ostream& os, const Task& task);
};

#endif // TASK_H

