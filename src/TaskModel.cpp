#include "TaskModel.h"
#include "ToDoListApp.h"
#include <QDebug>

TaskModel::TaskModel(TaskManager* taskManager, ToDoListApp* todoApp, QObject *parent)
    : QAbstractListModel(parent)
    , m_taskManager(taskManager)
    , m_todoApp(todoApp)
{
    updateTasks();
}

int TaskModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return static_cast<int>(m_tasks.size());
}

QVariant TaskModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= static_cast<int>(m_tasks.size()))
    {
        return QVariant();
    }
    
    const Task& task = m_tasks[index.row()];
    
    switch (role)
    {
        case Qt::DisplayRole:
            return QString::fromStdString(task.getName());
            
        case Qt::CheckStateRole:
            return task.isCompleted() ? Qt::Checked : Qt::Unchecked;
            
        default:
            return QVariant();
    }
}

bool TaskModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
    if (!index.isValid() || index.row() >= static_cast<int>(m_tasks.size()))
    {
        return false;
    }
    
    if (role == Qt::CheckStateRole)
    {
        const Task& task = m_tasks[index.row()];
        QString taskName = QString::fromStdString(task.getName());
        bool checked = (value.toInt() == Qt::Checked);
        
        if (task.isCompleted() == checked)
        {
            return false;
        }
        
        std::string logMessage = m_taskManager->setTaskCompletion(taskName.toStdString(), checked);
        
        if (m_todoApp)
        {
            m_todoApp->postLogMessage(QString::fromStdString(logMessage));
        }
        
        updateTasks();
        
        int newIndex = -1;
        for (size_t i = 0; i < m_tasks.size(); ++i)
        {
            if (m_tasks[i].getName() == taskName.toStdString())
            {
                newIndex = static_cast<int>(i);
                break;
            }
        }
        
        if (newIndex >= 0)
        {
            QModelIndex updatedIndex = createIndex(newIndex, 0);
            emit dataChanged(updatedIndex, updatedIndex, QVector<int>() << role);
        }
        else
        {
            beginResetModel();
            endResetModel();
        }
        return true;
    }
    
    return false;
}

Qt::ItemFlags TaskModel::flags(const QModelIndex& index) const
{
    if (!index.isValid())
    {
        return Qt::NoItemFlags;
    }
    
    return Qt::ItemIsEnabled | Qt::ItemIsUserCheckable | Qt::ItemIsSelectable;
}

void TaskModel::refreshModel()
{
    beginResetModel();
    updateTasks();
    endResetModel();
}

void TaskModel::updateTasks()
{
    m_tasks = m_taskManager->getAllTasks();
}

