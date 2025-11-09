#ifndef TODOLISTAPP_H
#define TODOLISTAPP_H

#include <QObject>
#include <QString>
#include "TaskManager.h"
#include "CommandParser.h"
#include "LogModel.h"

class ToDoListApp : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString taskListString READ taskListString NOTIFY tasksUpdated)
    
public:
    explicit ToDoListApp(QObject *parent = nullptr);
    
    QString taskListString() const;
    LogModel* logModel() const;
    TaskManager* taskManager();

public slots:
    void handleCommandInput(const QString& input);
    void postLogMessage(const QString& message);

signals:
    void tasksUpdated(const QString& taskListString);
    void taskDataModified();
    void logMessage(const QString& message);

private:
    TaskManager m_taskManager;
    CommandParser m_commandParser;
    LogModel* m_logModel;
    QString m_taskListString;
    
    void updateTaskList();
};

#endif // TODOLISTAPP_H

