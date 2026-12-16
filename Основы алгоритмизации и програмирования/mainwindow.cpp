#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    secondsLeft = 25 * 60;
    timerActive = false;

    setupUI();

    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(btnDel, &QPushButton::clicked, this, &MainWindow::deleteTask);
    connect(btnDone, &QPushButton::clicked, this, &MainWindow::toggleTaskStatus);
    connect(editSearch, &QLineEdit::textChanged, this, &MainWindow::filterTasks);
    connect(boxFilter, &QComboBox::currentTextChanged, this, &MainWindow::filterTasks);
    connect(btnTimer, &QPushButton::clicked, this, &MainWindow::toggleTimer);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateTimer);

    loadTasksFromFile();
    refreshTable();
    updateStats();
}

MainWindow::~MainWindow()
{
    saveTasksToFile();
}

void MainWindow::setupUI()
{
    setWindowTitle("ТаймПланнер — Планировщик рабочего времени");
    resize(900, 560);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QHBoxLayout *topLayout = new QHBoxLayout();
    editTitle = new QLineEdit(this);
    editTitle->setPlaceholderText("Введите название задачи...");
    boxCategory = new QComboBox(this);
    boxCategory->addItems({"Работа", "Учёба", "Личное"});
    boxPriority = new QComboBox(this);
    boxPriority->addItems({"Низкий", "Обычный", "Высокий"});
    boxPriority->setCurrentIndex(1);

    spinMinutes = new QSpinBox(this);
    spinMinutes->setRange(5, 480);
    spinMinutes->setValue(30);
    spinMinutes->setSuffix(" мин");

    btnAdd = new QPushButton("+ Добавить", this);
    btnAdd->setStyleSheet("background-color: #f39c12; color: white; font-weight: bold; padding: 6px 12px;");

    topLayout->addWidget(editTitle, 3);
    topLayout->addWidget(boxCategory, 1);
    topLayout->addWidget(boxPriority, 1);
    topLayout->addWidget(spinMinutes, 1);
    topLayout->addWidget(btnAdd, 1);
    mainLayout->addLayout(topLayout);

    QHBoxLayout *filterLayout = new QHBoxLayout();
    editSearch = new QLineEdit(this);
    editSearch->setPlaceholderText("Поиск по названию задачи...");
    boxFilter = new QComboBox(this);
    boxFilter->addItems({"Все категории", "Работа", "Учёба", "Личное"});

    filterLayout->addWidget(new QLabel("Фильтр:", this));
    filterLayout->addWidget(editSearch, 3);
    filterLayout->addWidget(boxFilter, 1);
    mainLayout->addLayout(filterLayout);

    table = new QTableWidget(0, 5, this);
    table->setHorizontalHeaderLabels({"Задача", "Категория", "Приоритет", "Время (мин)", "Статус"});
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(table);

    QHBoxLayout *bottomLayout = new QHBoxLayout();
    btnDone = new QPushButton("Выполнено / Вернуть", this);
    btnDel = new QPushButton("Удалить задачу", this);

    lblTimer = new QLabel("Таймер: 25:00", this);
    lblTimer->setStyleSheet("font-size: 14px; font-weight: bold; margin-left: 15px;");
    btnTimer = new QPushButton("Старт таймера", this);
    btnTimer->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold; padding: 6px 12px;");

    bottomLayout->addWidget(btnDone);
    bottomLayout->addWidget(btnDel);
    bottomLayout->addStretch();
    bottomLayout->addWidget(lblTimer);
    bottomLayout->addWidget(btnTimer);
    mainLayout->addLayout(bottomLayout);

    lblStats = new QLabel("Всего задач: 0 | Выполнено: 0 | Запланировано: 0 мин", this);
    mainLayout->addWidget(lblStats);
}

void MainWindow::deleteTask()
{
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите задачу для удаления!");
        return;
    }
    tasks.removeAt(row);
    refreshTable();
    updateStats();
}
void MainWindow::addTask(){
    QString title = editTitle->text().trimmed();
    if (title.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите название задачи!");
        return;
    }

    Task newTask;
    newTask.title = title;
    newTask.category = boxCategory->currentText();
    newTask.priority = boxPriority->currentText();
    newTask.minutes = spinMinutes->value();
    newTask.isDone = false;

    tasks.append(newTask);
    editTitle->clear();

    refreshTable();
    updateStats();
}

void MainWindow::updateStats()
{
    int totalMinutes = 0;
    int doneCount = 0;

    for (int i = 0; i < tasks.size(); i ++){
        totalMinutes += tasks[i].minutes;
        if (tasks[i].isDone == true){
            doneCount++;
        }
    }

    QString text = QString("Всего задач: %1 | Выполнено: %2 | Запланировано: %3 мин")
                       .arg(tasks.size())
                       .arg(doneCount)
                       .arg(totalMinutes);
    lblStats->setText(text);
}

void MainWindow::toggleTimer()
{
    if (timerActive) {
        timer->stop();
        timerActive = false;
        btnTimer->setText("Продолжить");
    } else {
        timer->start(1000); // срабатывает каждые 1000 мс (1 секунда)
        timerActive = true;
        btnTimer->setText("Пауза");
    }
}

void MainWindow::updateTimer()
{
    secondsLeft--;
    if (secondsLeft <= 0) {
        timer->stop();
        timerActive = false;
        secondsLeft = 25 * 60;
        btnTimer->setText("Старт таймера");
        QMessageBox::information(this, "Таймер", "Время вышло! Сделайте перерыв.");
    }

    int mins = secondsLeft / 60;
    int secs = secondsLeft % 60;
    lblTimer->setText(QString("Таймер: %1:%2")
                          .arg(mins, 2, 10, QChar('0'))
                          .arg(secs, 2, 10, QChar('0')));
}

void MainWindow::saveTasksToFile()
{
    QFile file("tasks.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return;
    }

    QTextStream out(&file);
    for (int i = 0; i < tasks.size(); i++) {
        out << tasks[i].title << "|"
            << tasks[i].category << "|"
            << tasks[i].priority << "|"
            << tasks[i].minutes << "|"
            << (tasks[i].isDone ? "1" : "0") << "\n";
    }
    file.close();
}

void MainWindow::loadTasksFromFile()
{
    QFile file("tasks.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    tasks.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split("|");
        if (parts.size() == 5) {
            Task t;
            t.title = parts[0];
            t.category = parts[1];
            t.priority = parts[2];
            t.minutes = parts[3].toInt();
            t.isDone = (parts[4] == "1");
            tasks.append(t);
        }
    }
    file.close();
}
void MainWindow::toggleTaskStatus()
{
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите задачу в таблице!");
        return;
    }

    tasks[row].isDone = !tasks[row].isDone;
    refreshTable();
    updateStats();
}

void MainWindow::filterTasks()
{
    refreshTable();
}

void MainWindow::refreshTable()
{
    table->setRowCount(0);
    QString search = editSearch->text().trimmed().toLower();
    QString catFilter = boxFilter->currentText();

    for (int i = 0; i < tasks.size(); ++i) {
        const Task &t = tasks[i];

        if (!search.isEmpty() && !t.title.toLower().contains(search)) {
            continue;
        }
        if (catFilter != "Все категории" && t.category != catFilter) {
            continue;
        }

        int row = table->rowCount();
        table->insertRow(row);

        table->setItem(row, 0, new QTableWidgetItem(t.title));
        table->setItem(row, 1, new QTableWidgetItem(t.category));
        table->setItem(row, 2, new QTableWidgetItem(t.priority));
        table->setItem(row, 3, new QTableWidgetItem(QString::number(t.minutes)));
        table->setItem(row, 4, new QTableWidgetItem(t.isDone ? "Выполнено" : "В работе"));
    }
}