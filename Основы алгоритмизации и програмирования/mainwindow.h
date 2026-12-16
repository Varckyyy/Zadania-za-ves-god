#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QTimer>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QList>

struct Task {
    QString title;
    QString category;
    QString priority;
    int minutes;
    bool isDone;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addTask();
    void deleteTask();
    void toggleTaskStatus();
    void filterTasks();
    void toggleTimer();
    void updateTimer();
    void saveTasksToFile();
    void loadTasksFromFile();

private:
    void setupUI();
    void refreshTable();
    void updateStats();

    QList<Task> tasks;

    QLineEdit *editTitle;
    QComboBox *boxCategory;
    QComboBox *boxPriority;
    QSpinBox *spinMinutes;
    QPushButton *btnAdd;

    QLineEdit *editSearch;
    QComboBox *boxFilter;

    QTableWidget *table;
    QPushButton *btnDone;
    QPushButton *btnDel;

    QLabel *lblTimer;
    QPushButton *btnTimer;
    QTimer *timer;
    int secondsLeft;
    bool timerActive;

    QLabel *lblStats;
};

#endif // MAINWINDOW_H