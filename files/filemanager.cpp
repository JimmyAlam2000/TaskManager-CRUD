#include "filemanager.h"
#include <QFile>
#include <QTextStream>
#include <QFileInfo>

const QString FileManager::HEADER =
    "# TaskManager Pro – Data File\n"
    "# Format: id|title|description|priority|status|dueDate\n"
    "# DO NOT EDIT MANUALLY\n";

FileManager::FileManager(const QString &filePath)
    : m_filePath(filePath)
{}

// ── SAVE ──────────────────────────────────────
bool FileManager::saveTasks(const QVector<Task> &tasks)
{
    QFile file(m_filePath);

    // Error: cannot open for writing
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        m_lastError = QString("Cannot open file for writing: %1\nReason: %2")
        .arg(m_filePath, file.errorString());
        return false;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    out << HEADER;
    for (const Task &t : std::as_const(tasks))
        out << t.toCSV() << "\n";

    file.close();

    // Verify the write succeeded (file exists & not empty if tasks present)
    if (!tasks.isEmpty()) {
        QFileInfo fi(m_filePath);
        if (fi.size() == 0) {
            m_lastError = "File written but appears empty – disk might be full.";
            return false;
        }
    }

    m_lastError.clear();
    return true;
}

// ── LOAD ──────────────────────────────────────
bool FileManager::loadTasks(QVector<Task> &tasks)
{
    tasks.clear();
    QFile file(m_filePath);

    // File doesn't exist yet – not an error on first run
    if (!file.exists()) {
        m_lastError.clear();
        return true;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_lastError = QString("Cannot open file for reading: %1\nReason: %2")
        .arg(m_filePath, file.errorString());
        return false;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);

    int lineNum = 0;
    QStringList parseErrors;

    while (!in.atEnd()) {
        ++lineNum;
        QString line = in.readLine().trimmed();

        if (line.isEmpty() || line.startsWith('#'))
            continue;

        Task t = Task::fromCSV(line);
        if (t.title.isEmpty()) {
            parseErrors << QString("Line %1 skipped (malformed): %2").arg(lineNum).arg(line);
            continue;
        }
        tasks.append(t);
    }

    file.close();

    if (!parseErrors.isEmpty())
        m_lastError = "Warnings during load:\n" + parseErrors.join("\n");
    else
        m_lastError.clear();

    return true;   // partial load is still "success"; caller reads lastError()
}
