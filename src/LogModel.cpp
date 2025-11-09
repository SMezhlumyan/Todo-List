#include "LogModel.h"

LogModel::LogModel(QObject *parent)
    : QObject(parent)
{
}

QStringList LogModel::logs() const
{
    return m_logs;
}

void LogModel::addLog(const QString& message)
{
    m_logs.append(message);
    emit logsChanged();
}

void LogModel::clearLogs()
{
    m_logs.clear();
    emit logsChanged();
}

