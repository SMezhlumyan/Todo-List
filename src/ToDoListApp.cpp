#include "ToDoListApp.h"
#include <QDebug>

ToDoListApp::ToDoListApp(QObject *parent)
    : QObject(parent)
    , m_logModel(new LogModel(this))
{
    updateTaskList();
}

QString ToDoListApp::taskListString() const
{
    return m_taskListString;
}

LogModel* ToDoListApp::logModel() const
{
    return m_logModel;
}

TaskManager* ToDoListApp::taskManager()
{
    return &m_taskManager;
}

void ToDoListApp::handleCommandInput(const QString& input)
{
    if (input.trimmed().isEmpty())
    {
        return;
    }
    
    std::string command = input.toStdString();
    std::string result = m_commandParser.executeCommand(command, m_taskManager);
    
    QString qResult = QString::fromStdString(result);
    
    m_logModel->addLog(qResult);
    
    emit logMessage(qResult);
    
    QString cmdLower = input.trimmed().toLower();
    if (cmdLower.startsWith("add_task") || cmdLower.startsWith("remove_task") || 
        cmdLower.startsWith("complete_task") || cmdLower.startsWith("execute_file"))
    {
        emit taskDataModified();
    }
    
    updateTaskList();
}

void ToDoListApp::postLogMessage(const QString& message)
{
    m_logModel->addLog(message);
    
    emit logMessage(message);
}

void ToDoListApp::updateTaskList()
{
    std::string taskList = m_taskManager.listTasks();
    m_taskListString = QString::fromStdString(taskList);
    emit tasksUpdated(m_taskListString);
}

