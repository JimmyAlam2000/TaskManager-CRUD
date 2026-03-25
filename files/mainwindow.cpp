#include "mainwindow.h"

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QSplitter>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFont>
#include <QPalette>
#include <QDate>

// ══════════════════════════════════════════════
//  Constructor / Destructor
// ══════════════════════════════════════════════
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_fileManager("tasks.txt")
{
    setWindowTitle("Task Manager Pro – CRUD + File I/O");
    setMinimumSize(900, 600);
    resize(1100, 680);

    buildUI();
    buildMenuBar();

    // Auto-load on startup
    onLoadFromFile();
}

MainWindow::~MainWindow() {}

// ══════════════════════════════════════════════
//  UI CONSTRUCTION
// ══════════════════════════════════════════════
void MainWindow::buildUI()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    // Main horizontal splitter: form (left) | table (right)
    QSplitter *splitter = new QSplitter(Qt::Horizontal, central);
    splitter->addWidget(buildFormPanel());
    splitter->addWidget(buildTablePanel());
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 2);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->addWidget(splitter);
    mainLayout->addWidget(buildStatusPanel());
    mainLayout->setContentsMargins(8,8,8,4);

    // ── Global style sheet ──────────────────────
    setStyleSheet(R"(
        QMainWindow { background: #1e1e2e; }
        QWidget     { background: #1e1e2e; color: #cdd6f4; font-size: 13px; }

        QGroupBox {
            border: 1px solid #45475a;
            border-radius: 6px;
            margin-top: 10px;
            font-weight: bold;
            color: #89b4fa;
        }
        QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }

        QLineEdit, QTextEdit, QComboBox, QDateEdit {
            background: #313244;
            border: 1px solid #45475a;
            border-radius: 4px;
            padding: 4px 6px;
            color: #cdd6f4;
        }
        QLineEdit:focus, QTextEdit:focus, QComboBox:focus, QDateEdit:focus {
            border-color: #89b4fa;
        }

        QTableWidget {
            background: #181825;
            alternate-background-color: #1e1e2e;
            gridline-color: #313244;
            border: none;
        }
        QTableWidget::item:selected { background: #45475a; color: #cdd6f4; }
        QHeaderView::section {
            background: #313244;
            color: #89b4fa;
            font-weight: bold;
            padding: 6px;
            border: none;
            border-right: 1px solid #45475a;
        }

        QPushButton {
            background: #313244;
            border: 1px solid #45475a;
            border-radius: 5px;
            padding: 6px 14px;
            color: #cdd6f4;
            font-weight: bold;
        }
        QPushButton:hover  { background: #45475a; border-color: #89b4fa; }
        QPushButton:pressed{ background: #585b70; }

        QPushButton#addBtn    { background:#a6e3a1; color:#1e1e2e; border:none; }
        QPushButton#addBtn:hover { background:#94d29a; }

        QPushButton#updateBtn { background:#89b4fa; color:#1e1e2e; border:none; }
        QPushButton#updateBtn:hover { background:#74a5f0; }

        QPushButton#deleteBtn { background:#f38ba8; color:#1e1e2e; border:none; }
        QPushButton#deleteBtn:hover { background:#e07a96; }

        QPushButton#saveBtn   { background:#fab387; color:#1e1e2e; border:none; }
        QPushButton#saveBtn:hover { background:#e8a078; }

        QPushButton#loadBtn   { background:#cba6f7; color:#1e1e2e; border:none; }
        QPushButton#loadBtn:hover { background:#b896e0; }

        QScrollBar:vertical { background:#181825; width:8px; }
        QScrollBar::handle:vertical { background:#45475a; border-radius:4px; }

        QLabel#statusOk  { color: #a6e3a1; font-style: italic; }
        QLabel#statusErr { color: #f38ba8; font-style: italic; }
    )");
}

QWidget *MainWindow::buildFormPanel()
{
    QGroupBox *box = new QGroupBox("📝  Task Form");
    QFormLayout *form = new QFormLayout(box);
    form->setSpacing(10);
    form->setContentsMargins(12,18,12,12);

    // Title
    m_titleEdit = new QLineEdit;
    m_titleEdit->setPlaceholderText("Enter task title…");
    form->addRow("Title *", m_titleEdit);

    // Description
    m_descEdit = new QTextEdit;
    m_descEdit->setPlaceholderText("Enter description…");
    m_descEdit->setMaximumHeight(80);
    form->addRow("Description", m_descEdit);

    // Priority
    m_priorityBox = new QComboBox;
    m_priorityBox->addItems({"High","Medium","Low"});
    form->addRow("Priority", m_priorityBox);

    // Status
    m_statusBox = new QComboBox;
    m_statusBox->addItems({"Pending","In Progress","Done"});
    form->addRow("Status", m_statusBox);

    // Due Date
    m_dueDateEdit = new QDateEdit(QDate::currentDate());
    m_dueDateEdit->setCalendarPopup(true);
    m_dueDateEdit->setDisplayFormat("yyyy-MM-dd");
    form->addRow("Due Date", m_dueDateEdit);

    // ── CRUD buttons ──
    m_addBtn    = new QPushButton("➕  Add Task");     m_addBtn->setObjectName("addBtn");
    m_updateBtn = new QPushButton("✏️  Update Task");   m_updateBtn->setObjectName("updateBtn");
    m_deleteBtn = new QPushButton("🗑️  Delete Task");   m_deleteBtn->setObjectName("deleteBtn");
    m_clearBtn  = new QPushButton("✖  Clear Form");

    m_updateBtn->setEnabled(false);
    m_deleteBtn->setEnabled(false);

    QHBoxLayout *btnRow1 = new QHBoxLayout;
    btnRow1->addWidget(m_addBtn);
    btnRow1->addWidget(m_updateBtn);
    QHBoxLayout *btnRow2 = new QHBoxLayout;
    btnRow2->addWidget(m_deleteBtn);
    btnRow2->addWidget(m_clearBtn);
    form->addRow(btnRow1);
    form->addRow(btnRow2);

    // ── File I/O buttons ──
    QGroupBox *fileBox = new QGroupBox("💾  File Storage");
    QVBoxLayout *fv = new QVBoxLayout(fileBox);

    m_fileLabel = new QLabel("File: tasks.txt");
    m_fileLabel->setWordWrap(true);
    m_fileLabel->setStyleSheet("color:#6c7086; font-size:11px;");

    QPushButton *chooseBtn = new QPushButton("📂  Choose File…");
    m_saveBtn = new QPushButton("💾  Save to File");   m_saveBtn->setObjectName("saveBtn");
    m_loadBtn = new QPushButton("📂  Load from File"); m_loadBtn->setObjectName("loadBtn");

    fv->addWidget(m_fileLabel);
    fv->addWidget(chooseBtn);
    QHBoxLayout *fileBtns = new QHBoxLayout;
    fileBtns->addWidget(m_saveBtn);
    fileBtns->addWidget(m_loadBtn);
    fv->addLayout(fileBtns);

    QVBoxLayout *panelLayout = new QVBoxLayout;
    panelLayout->addWidget(box);
    panelLayout->addWidget(fileBox);
    panelLayout->addStretch();

    QWidget *w = new QWidget;
    w->setLayout(panelLayout);

    // Connect
    connect(m_addBtn,    &QPushButton::clicked, this, &MainWindow::onAddTask);
    connect(m_updateBtn, &QPushButton::clicked, this, &MainWindow::onUpdateTask);
    connect(m_deleteBtn, &QPushButton::clicked, this, &MainWindow::onDeleteTask);
    connect(m_clearBtn,  &QPushButton::clicked, this, &MainWindow::onClearForm);
    connect(m_saveBtn,   &QPushButton::clicked, this, &MainWindow::onSaveToFile);
    connect(m_loadBtn,   &QPushButton::clicked, this, &MainWindow::onLoadFromFile);
    connect(chooseBtn,   &QPushButton::clicked, this, &MainWindow::onChooseFile);

    return w;
}

QWidget *MainWindow::buildTablePanel()
{
    QGroupBox *box = new QGroupBox("📋  Task List");
    QVBoxLayout *vl = new QVBoxLayout(box);

    // Search bar
    m_searchEdit = new QLineEdit;
    m_searchEdit->setPlaceholderText("🔍  Search tasks by title or description…");
    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearch);

    // Table
    m_table = new QTableWidget(0, 6);
    m_table->setHorizontalHeaderLabels({"ID","Title","Description","Priority","Status","Due Date"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);

    connect(m_table, &QTableWidget::itemSelectionChanged,
            this, &MainWindow::onTableRowSelected);

    vl->addWidget(m_searchEdit);
    vl->addWidget(m_table);
    return box;
}

QWidget *MainWindow::buildStatusPanel()
{
    QWidget *w = new QWidget;
    QHBoxLayout *h = new QHBoxLayout(w);
    h->setContentsMargins(4,2,4,2);

    m_statusLabel = new QLabel("Ready.");
    m_statusLabel->setObjectName("statusOk");
    h->addWidget(m_statusLabel);
    h->addStretch();
    return w;
}

void MainWindow::buildMenuBar()
{
    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *saveAct = new QAction("&Save Tasks", this);
    saveAct->setShortcut(QKeySequence::Save);
    connect(saveAct, &QAction::triggered, this, &MainWindow::onSaveToFile);
    fileMenu->addAction(saveAct);

    QAction *loadAct = new QAction("&Load Tasks", this);
    loadAct->setShortcut(QKeySequence::Open);
    connect(loadAct, &QAction::triggered, this, &MainWindow::onLoadFromFile);
    fileMenu->addAction(loadAct);

    fileMenu->addSeparator();

    QAction *chooseAct = new QAction("Choose &File…", this);
    connect(chooseAct, &QAction::triggered, this, &MainWindow::onChooseFile);
    fileMenu->addAction(chooseAct);

    fileMenu->addSeparator();

    QAction *quitAct = new QAction("&Quit", this);
    quitAct->setShortcut(QKeySequence::Quit);
    connect(quitAct, &QAction::triggered, qApp, &QApplication::quit);
    fileMenu->addAction(quitAct);

    QMenu *helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction("&About", this, [this]{
        QMessageBox::information(this,"About",
                                 "Task Manager Pro\nCognifyz Level 3 – Task 5\n\n"
                                 "CRUD + File I/O persistence using QFile / QTextStream.\n"
                                 "Data stored as pipe-delimited text (tasks.txt).");
    });
}

// ══════════════════════════════════════════════
//  CRUD SLOTS
// ══════════════════════════════════════════════
void MainWindow::onAddTask()
{
    if (!validateForm()) return;

    Task t = taskFromForm();
    t.id = nextId();
    m_tasks.append(t);

    populateTable(m_tasks);
    onClearForm();
    setStatus(QString("✅ Task '%1' added (ID %2).").arg(t.title).arg(t.id));
}

void MainWindow::onUpdateTask()
{
    if (m_editingId < 0 || !validateForm()) return;

    for (Task &t : m_tasks) {
        if (t.id == m_editingId) {
            Task updated = taskFromForm();
            updated.id = t.id;
            t = updated;
            break;
        }
    }
    populateTable(m_tasks);
    onClearForm();
    setStatus(QString("✏️ Task ID %1 updated.").arg(m_editingId));
}

void MainWindow::onDeleteTask()
{
    if (m_editingId < 0) return;

    auto it = std::remove_if(m_tasks.begin(), m_tasks.end(),
                             [&](const Task &t){ return t.id == m_editingId; });
    m_tasks.erase(it, m_tasks.end());

    populateTable(m_tasks);
    onClearForm();
    setStatus(QString("🗑️ Task ID %1 deleted.").arg(m_editingId));
}

void MainWindow::onClearForm()
{
    m_titleEdit->clear();
    m_descEdit->clear();
    m_priorityBox->setCurrentIndex(0);
    m_statusBox->setCurrentIndex(0);
    m_dueDateEdit->setDate(QDate::currentDate());
    m_searchEdit->clear();

    m_editingId = -1;
    m_addBtn->setEnabled(true);
    m_updateBtn->setEnabled(false);
    m_deleteBtn->setEnabled(false);
    m_table->clearSelection();
}

// ══════════════════════════════════════════════
//  FILE I/O SLOTS
// ══════════════════════════════════════════════
void MainWindow::onSaveToFile()
{
    if (!m_fileManager.saveTasks(m_tasks)) {
        setStatus("❌ Save failed: " + m_fileManager.lastError(), true);
        QMessageBox::critical(this,"Save Error", m_fileManager.lastError());
        return;
    }
    setStatus(QString("💾 %1 task(s) saved to '%2'.")
                  .arg(m_tasks.size()).arg(m_fileManager.filePath()));
}

void MainWindow::onLoadFromFile()
{
    QVector<Task> loaded;
    if (!m_fileManager.loadTasks(loaded)) {
        setStatus("❌ Load failed: " + m_fileManager.lastError(), true);
        QMessageBox::critical(this,"Load Error", m_fileManager.lastError());
        return;
    }

    m_tasks = loaded;
    populateTable(m_tasks);

    QString msg = QString("📂 %1 task(s) loaded from '%2'.")
                      .arg(m_tasks.size()).arg(m_fileManager.filePath());
    if (!m_fileManager.lastError().isEmpty())
        msg += "\n⚠️ " + m_fileManager.lastError();
    setStatus(msg);
}

void MainWindow::onChooseFile()
{
    QString path = QFileDialog::getSaveFileName(
        this, "Choose task data file", m_fileManager.filePath(),
        "Text Files (*.txt);;All Files (*)");
    if (path.isEmpty()) return;

    m_fileManager.setFilePath(path);
    m_fileLabel->setText("File: " + path);
    setStatus("📁 File changed to: " + path);
}

// ══════════════════════════════════════════════
//  TABLE INTERACTION
// ══════════════════════════════════════════════
void MainWindow::onTableRowSelected()
{
    auto rows = m_table->selectedItems();
    if (rows.isEmpty()) return;

    int row = m_table->currentRow();
    int id  = m_table->item(row, 0)->text().toInt();

    for (const Task &t : std::as_const(m_tasks)) {
        if (t.id == id) {
            fillFormFromTask(t);
            m_editingId = id;
            m_addBtn->setEnabled(false);
            m_updateBtn->setEnabled(true);
            m_deleteBtn->setEnabled(true);
            break;
        }
    }
}

void MainWindow::onSearch(const QString &text)
{
    if (text.trimmed().isEmpty()) {
        populateTable(m_tasks);
        return;
    }
    QVector<Task> filtered;
    for (const Task &t : std::as_const(m_tasks)) {
        if (t.title.contains(text, Qt::CaseInsensitive) ||
            t.description.contains(text, Qt::CaseInsensitive))
            filtered.append(t);
    }
    populateTable(filtered);
}

// ══════════════════════════════════════════════
//  HELPERS
// ══════════════════════════════════════════════
void MainWindow::populateTable(const QVector<Task> &list)
{
    m_table->setRowCount(0);
    for (const Task &t : list) {
        int row = m_table->rowCount();
        m_table->insertRow(row);

        auto item = [](const QString &s) {
            QTableWidgetItem *i = new QTableWidgetItem(s);
            i->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
            return i;
        };

        m_table->setItem(row, 0, item(QString::number(t.id)));
        m_table->setItem(row, 1, item(t.title));
        m_table->setItem(row, 2, item(t.description));

        QTableWidgetItem *pri = item(t.priority);
        if      (t.priority == "High")   pri->setForeground(QColor(243, 139, 168)); // #f38ba8
        else if (t.priority == "Medium") pri->setForeground(QColor(250, 179, 135)); // #fab387
        else                             pri->setForeground(QColor(166, 227, 161)); // #a6e3a1
        m_table->setItem(row, 3, pri);

        QTableWidgetItem *st = item(t.status);
        if      (t.status == "Done")        st->setForeground(QColor(166, 227, 161)); // #a6e3a1
        else if (t.status == "In Progress") st->setForeground(QColor(137, 180, 250)); // #89b4fa
        else                                st->setForeground(QColor(108, 112, 134)); // #6c7086
        m_table->setItem(row, 4, st);

        m_table->setItem(row, 5, item(t.dueDate));
    }
}

Task MainWindow::taskFromForm() const
{
    Task t;
    t.title       = m_titleEdit->text().trimmed();
    t.description = m_descEdit->toPlainText().trimmed();
    t.priority    = m_priorityBox->currentText();
    t.status      = m_statusBox->currentText();
    t.dueDate     = m_dueDateEdit->date().toString("yyyy-MM-dd");
    return t;
}

void MainWindow::fillFormFromTask(const Task &t)
{
    m_titleEdit->setText(t.title);
    m_descEdit->setPlainText(t.description);
    m_priorityBox->setCurrentText(t.priority);
    m_statusBox->setCurrentText(t.status);
    m_dueDateEdit->setDate(QDate::fromString(t.dueDate,"yyyy-MM-dd"));
}

int MainWindow::nextId() const
{
    int maxId = 0;
    for (const Task &t : m_tasks) maxId = qMax(maxId, t.id);
    return maxId + 1;
}

void MainWindow::setStatus(const QString &msg, bool error)
{
    m_statusLabel->setText(msg);
    m_statusLabel->setObjectName(error ? "statusErr" : "statusOk");
    // Force stylesheet refresh
    m_statusLabel->style()->unpolish(m_statusLabel);
    m_statusLabel->style()->polish(m_statusLabel);
}

bool MainWindow::validateForm() const
{
    if (m_titleEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(const_cast<MainWindow*>(this),
                             "Validation", "Title cannot be empty.");
        return false;
    }
    return true;
}
