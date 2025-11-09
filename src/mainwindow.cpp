#include "mainwindow.h"
#include "../build/ui_mainwindow.h"
#include <QTextEdit>
#include <QListView>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_todoApp(new ToDoListApp(this))
    , m_taskModel(new TaskModel(m_todoApp->taskManager(), m_todoApp, this))
{
    ui->setupUi(this);
    
    ui->taskListView->setModel(m_taskModel);
    
    setupConnections();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupConnections()
{
    connect(m_todoApp, &ToDoListApp::taskDataModified, m_taskModel, &TaskModel::refreshModel);
    connect(m_todoApp, &ToDoListApp::logMessage, this, &MainWindow::addLogMessage);
}

void MainWindow::on_executeButton_clicked()
{
    QString command = ui->commandInput->text();
    if (!command.isEmpty())
    {
        m_todoApp->handleCommandInput(command);
        ui->commandInput->clear();
    }
}

void MainWindow::on_commandInput_returnPressed()
{
    on_executeButton_clicked();
}

void MainWindow::addLogMessage(const QString& message)
{
    if (message.contains("Error:", Qt::CaseInsensitive))
    {
        ui->logTextEdit->setTextColor(Qt::red);
        ui->logTextEdit->append(message);
        ui->logTextEdit->setTextColor(Qt::black);
    }
    else
    {
        ui->logTextEdit->setTextColor(Qt::black);
        ui->logTextEdit->append(message);
    }
}
