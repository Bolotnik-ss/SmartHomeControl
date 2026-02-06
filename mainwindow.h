#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QCalendarWidget>
#include <QListView>
#include <QTableView>
#include <QHeaderView>
#include <QUndoView>
#include <QUndoStack>
#include <QSlider>
#include <QLCDNumber>
#include <QTimeEdit>
#include <QStandardItemModel>
#include <QSplitter>
#include <QGroupBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStringListModel>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onTemperatureChanged(int value);
    void onLightBrightnessChanged(int value);
    void onDateSelected();
    void onAddSchedule();
    void onClearSchedule();

private:
    void setupUI();
    void createClimateTab();
    void createScheduleTab();
    void createStatisticsTab();
    void createHistoryTab();

    // Основные элементы
    QTabWidget *tabWidget;
    QUndoStack *undoStack;

    // Вкладка "Климат"
    QSlider *temperatureSlider;
    QLCDNumber *temperatureLCD;
    QSlider *lightSlider;
    QLCDNumber *lightLCD;
    QLabel *statusLabel;

    // Вкладка "Расписание"
    QCalendarWidget *calendar;
    QTimeEdit *timeEdit;
    QListView *scheduleListView;
    QStringListModel *scheduleModel;
    QStringList scheduleItems;

    // Вкладка "Статистика"
    QTableView *statisticsTable;
    QStandardItemModel *statisticsModel;

    // Вкладка "История"
    QUndoView *historyView;
};

// Команда для Undo/Redo
class TemperatureCommand : public QUndoCommand
{
public:
    TemperatureCommand(QSlider *slider, int oldValue, int newValue,
                       QLCDNumber *lcd, QLabel *label);
    void undo() override;
    void redo() override;

private:
    QSlider *m_slider;
    QLCDNumber *m_lcd;
    QLabel *m_label;
    int m_oldValue;
    int m_newValue;
};

#endif // MAINWINDOW_H
