#include "mainwindow.h"
#include <QDateTime>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("SmartHomeControl");
    resize(900, 600);

    undoStack = new QUndoStack(this);
    setupUI();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    tabWidget = new QTabWidget(this);
    setCentralWidget(tabWidget);

    createClimateTab();
    createScheduleTab();
    createStatisticsTab();
    createHistoryTab();
}

void MainWindow::createClimateTab()
{
    QWidget *climateWidget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(climateWidget);

    // Группа температуры
    QGroupBox *tempGroup = new QGroupBox("Контроль температуры");
    QHBoxLayout *tempLayout = new QHBoxLayout();

    QLabel *tempLabel = new QLabel("Температура (°C):");
    temperatureSlider = new QSlider(Qt::Horizontal);
    temperatureSlider->setRange(16, 30);
    temperatureSlider->setValue(22);

    temperatureLCD = new QLCDNumber();
    temperatureLCD->setSegmentStyle(QLCDNumber::Flat);
    temperatureLCD->display(22);
    temperatureLCD->setMinimumHeight(60);

    tempLayout->addWidget(tempLabel);
    tempLayout->addWidget(temperatureSlider);
    tempLayout->addWidget(temperatureLCD);
    tempGroup->setLayout(tempLayout);

    // Группа освещения
    QGroupBox *lightGroup = new QGroupBox("Контроль освещения");
    QHBoxLayout *lightLayout = new QHBoxLayout();

    QLabel *lightLabel = new QLabel("Яркость (%):");
    lightSlider = new QSlider(Qt::Horizontal);
    lightSlider->setRange(0, 100);
    lightSlider->setValue(75);

    lightLCD = new QLCDNumber();
    lightLCD->setSegmentStyle(QLCDNumber::Flat);
    lightLCD->display(75);
    lightLCD->setMinimumHeight(60);

    lightLayout->addWidget(lightLabel);
    lightLayout->addWidget(lightSlider);
    lightLayout->addWidget(lightLCD);
    lightGroup->setLayout(lightLayout);

    // Статус
    statusLabel = new QLabel("Система активна. Комфортный режим.");
    statusLabel->setStyleSheet("QLabel { background-color: #e8f5e9; padding: 10px; "
                               "border-radius: 5px; color: #2e7d32; font-weight: bold; }");

    mainLayout->addWidget(tempGroup);
    mainLayout->addWidget(lightGroup);
    mainLayout->addWidget(statusLabel);
    mainLayout->addStretch();

    // Подключение сигналов
    connect(temperatureSlider, &QSlider::valueChanged,
            this, &MainWindow::onTemperatureChanged);
    connect(lightSlider, &QSlider::valueChanged,
            this, &MainWindow::onLightBrightnessChanged);

    tabWidget->addTab(climateWidget, "Климат-контроль");
}

void MainWindow::createScheduleTab()
{
    QWidget *scheduleWidget = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(scheduleWidget);

    // Левая часть - календарь
    QVBoxLayout *leftLayout = new QVBoxLayout();
    calendar = new QCalendarWidget();
    calendar->setGridVisible(true);
    calendar->setMinimumDate(QDate::currentDate());

    QHBoxLayout *timeLayout = new QHBoxLayout();
    timeEdit = new QTimeEdit();
    timeEdit->setDisplayFormat("HH:mm");
    timeEdit->setTime(QTime::currentTime());

    QPushButton *addBtn = new QPushButton("Добавить задачу");
    QPushButton *clearBtn = new QPushButton("Очистить");

    timeLayout->addWidget(new QLabel("Время:"));
    timeLayout->addWidget(timeEdit);
    timeLayout->addWidget(addBtn);
    timeLayout->addWidget(clearBtn);

    leftLayout->addWidget(new QLabel("Выберите дату и время:"));
    leftLayout->addWidget(calendar);
    leftLayout->addLayout(timeLayout);

    // Правая часть - список задач
    QVBoxLayout *rightLayout = new QVBoxLayout();
    rightLayout->addWidget(new QLabel("Запланированные задачи:"));

    scheduleListView = new QListView();
    scheduleModel = new QStringListModel(this);
    scheduleListView->setModel(scheduleModel);
    scheduleListView->setAlternatingRowColors(true);

    rightLayout->addWidget(scheduleListView);

    // Использование QSplitter для разделения
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    QWidget *leftWidget = new QWidget();
    QWidget *rightWidget = new QWidget();
    leftWidget->setLayout(leftLayout);
    rightWidget->setLayout(rightLayout);

    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 1);

    mainLayout->addWidget(splitter);

    connect(calendar, &QCalendarWidget::selectionChanged,
            this, &MainWindow::onDateSelected);
    connect(addBtn, &QPushButton::clicked,
            this, &MainWindow::onAddSchedule);
    connect(clearBtn, &QPushButton::clicked,
            this, &MainWindow::onClearSchedule);

    tabWidget->addTab(scheduleWidget, "Расписание");
}

void MainWindow::createStatisticsTab()
{
    QWidget *statsWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(statsWidget);

    layout->addWidget(new QLabel("Статистика потребления энергии:"));

    statisticsTable = new QTableView();
    statisticsModel = new QStandardItemModel(7, 4, this);

    statisticsModel->setHorizontalHeaderLabels(
        QStringList() << "День" << "Отопление (кВт·ч)"
                      << "Освещение (кВт·ч)" << "Всего (кВт·ч)");

    QStringList days = {"Понедельник", "Вторник", "Среда", "Четверг",
                        "Пятница", "Суббота", "Воскресенье"};

    for (int row = 0; row < 7; ++row) {
        statisticsModel->setItem(row, 0, new QStandardItem(days[row]));
        statisticsModel->setItem(row, 1,
                                 new QStandardItem(QString::number(15.0 + (row * 2.3), 'f', 1)));
        statisticsModel->setItem(row, 2,
                                 new QStandardItem(QString::number(8.5 + (row * 1.2), 'f', 1)));

        double heating = 15.0 + (row * 2.3);
        double lighting = 8.5 + (row * 1.2);
        statisticsModel->setItem(row, 3,
                                 new QStandardItem(QString::number(heating + lighting, 'f', 1)));
    }

    statisticsTable->setModel(statisticsModel);
    statisticsTable->horizontalHeader()->setStretchLastSection(true);
    statisticsTable->setAlternatingRowColors(true);
    statisticsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(statisticsTable);

    tabWidget->addTab(statsWidget, "Статистика");
}

void MainWindow::createHistoryTab()
{
    QWidget *historyWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(historyWidget);

    layout->addWidget(new QLabel("История изменений системы:"));

    historyView = new QUndoView(undoStack);
    historyView->setAlternatingRowColors(true);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *undoBtn = new QPushButton("Отменить");
    QPushButton *redoBtn = new QPushButton("Повторить");

    connect(undoBtn, &QPushButton::clicked, undoStack, &QUndoStack::undo);
    connect(redoBtn, &QPushButton::clicked, undoStack, &QUndoStack::redo);

    btnLayout->addWidget(undoBtn);
    btnLayout->addWidget(redoBtn);
    btnLayout->addStretch();

    layout->addWidget(historyView);
    layout->addLayout(btnLayout);

    tabWidget->addTab(historyWidget, "История действий");
}

void MainWindow::onTemperatureChanged(int value)
{
    static int lastValue = 22;

    undoStack->push(new TemperatureCommand(temperatureSlider, lastValue,
                                           value, temperatureLCD, statusLabel));
    lastValue = value;
}

void MainWindow::onLightBrightnessChanged(int value)
{
    lightLCD->display(value);

    if (value < 30) {
        statusLabel->setText("Освещение: Тусклый режим");
        statusLabel->setStyleSheet("QLabel { background-color: #fff3e0; padding: 10px; "
                                   "border-radius: 5px; color: #e65100; font-weight: bold; }");
    } else if (value < 70) {
        statusLabel->setText("Освещение: Комфортный режим");
        statusLabel->setStyleSheet("QLabel { background-color: #e8f5e9; padding: 10px; "
                                   "border-radius: 5px; color: #2e7d32; font-weight: bold; }");
    } else {
        statusLabel->setText("Освещение: Яркий режим");
        statusLabel->setStyleSheet("QLabel { background-color: #e3f2fd; padding: 10px; "
                                   "border-radius: 5px; color: #1565c0; font-weight: bold; }");
    }
}

void MainWindow::onDateSelected()
{
    // Слот вызывается при изменении выбранной даты
}

void MainWindow::onAddSchedule()
{
    QDate selectedDate = calendar->selectedDate();
    QTime selectedTime = timeEdit->time();

    QString scheduleText = QString("%1 %2 - Автоматическая настройка климата")
                               .arg(selectedDate.toString("dd.MM.yyyy"))
                               .arg(selectedTime.toString("HH:mm"));

    scheduleItems.append(scheduleText);
    scheduleModel->setStringList(scheduleItems);
}

void MainWindow::onClearSchedule()
{
    scheduleItems.clear();
    scheduleModel->setStringList(scheduleItems);
}

// Реализация команды для Undo/Redo
TemperatureCommand::TemperatureCommand(QSlider *slider, int oldValue,
                                       int newValue, QLCDNumber *lcd, QLabel *label)
    : m_slider(slider), m_lcd(lcd), m_label(label),
    m_oldValue(oldValue), m_newValue(newValue)
{
    setText(QString("Температура: %1°C → %2°C").arg(oldValue).arg(newValue));
}

void TemperatureCommand::undo()
{
    m_slider->blockSignals(true);
    m_slider->setValue(m_oldValue);
    m_lcd->display(m_oldValue);
    m_slider->blockSignals(false);

    m_label->setText(QString("Температура установлена: %1°C").arg(m_oldValue));
}

void TemperatureCommand::redo()
{
    m_slider->blockSignals(true);
    m_slider->setValue(m_newValue);
    m_lcd->display(m_newValue);
    m_slider->blockSignals(false);

    m_label->setText(QString("Температура установлена: %1°C").arg(m_newValue));
}
