#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ToDoListApp.h"
#include "TaskModel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_executeButton_clicked();
    void on_commandInput_returnPressed();
    void addLogMessage(const QString& message);

private:
    Ui::MainWindow *ui;
    ToDoListApp* m_todoApp;
    TaskModel* m_taskModel;
    
    void setupConnections();
};

#endif // MAINWINDOW_H
