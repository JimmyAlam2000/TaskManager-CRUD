#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QTableWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QLabel>
#include <QPushButton>
#include <QStatusBar>

#include "task.h"
#include "filemanager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // CRUD
    void onAddTask();
    void onUpdateTask();
    void onDeleteTask();
    void onClearForm();

    // File I/O
    void onSaveToFile();
    void onLoadFromFile();
    void onChooseFile();

    // Table interaction
    void onTableRowSelected();

    // Search / filter
    void onSearch(const QString &text);

private:
    // ── UI build helpers ──
    void buildUI();
    void buildMenuBar();
    QWidget *buildFormPanel();
    QWidget *buildTablePanel();
    QWidget *buildStatusPanel();

    // ── Logic helpers ──
    void populateTable(const QVector<Task> &list);
    Task  taskFromForm() const;
    void  fillFormFromTask(const Task &t);
    int   nextId() const;
    void  setStatus(const QString &msg, bool error = false);
    bool  validateForm() const;

    // ── Data ──
    QVector<Task> m_tasks;
    FileManager   m_fileManager;
    int           m_editingId = -1;   // -1 = adding new

    // ── Form widgets ──
    QLineEdit  *m_titleEdit;
    QTextEdit  *m_descEdit;
    QComboBox  *m_priorityBox;
    QComboBox  *m_statusBox;
    QDateEdit  *m_dueDateEdit;
    QLineEdit  *m_searchEdit;
    QLabel     *m_fileLabel;

    // ── Table ──
    QTableWidget *m_table;

    // ── Buttons ──
    QPushButton *m_addBtn;
    QPushButton *m_updateBtn;
    QPushButton *m_deleteBtn;
    QPushButton *m_clearBtn;
    QPushButton *m_saveBtn;
    QPushButton *m_loadBtn;

    // ── Status ──
    QLabel *m_statusLabel;
};

#endif // MAINWINDOW_H
