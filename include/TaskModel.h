#ifndef TASKMODEL_H
#define TASKMODEL_H

#include <QAbstractListModel>
#include <QModelIndex>
#include <QVariant>
#include <vector>
#include "Task.h"
#include "TaskManager.h"

class ToDoListApp;

class TaskModel : public QAbstractListModel
{
    Q_OBJECT

public:
    explicit TaskModel(TaskManager* taskManager, ToDoListApp* todoApp, QObject *parent = nullptr);
    
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

public slots:
    void refreshModel();

private:
    TaskManager* m_taskManager;
    ToDoListApp* m_todoApp;
    std::vector<Task> m_tasks;
    
    void updateTasks();
};

#endif // TASKMODEL_H

