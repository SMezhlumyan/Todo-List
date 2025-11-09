#ifndef LOGMODEL_H
#define LOGMODEL_H

#include <QObject>
#include <QStringList>

class LogModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList logs READ logs NOTIFY logsChanged)

private:
    QStringList m_logs;

public:
    explicit LogModel(QObject *parent = nullptr);
    
    QStringList logs() const;
    
public slots:
    void addLog(const QString& message);
    void clearLogs();

signals:
    void logsChanged();
};

#endif // LOGMODEL_H

