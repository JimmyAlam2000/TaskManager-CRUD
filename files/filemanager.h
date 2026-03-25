#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "task.h"
#include <QVector>
#include <QString>

// ─────────────────────────────────────────────
//  FileManager  – all File I/O lives here
// ─────────────────────────────────────────────
class FileManager
{
public:
    explicit FileManager(const QString &filePath = "tasks.txt");

    // Returns true on success; sets lastError() on failure
    bool saveTasks(const QVector<Task> &tasks);
    bool loadTasks(QVector<Task> &tasks);

    QString lastError() const { return m_lastError; }
    QString filePath()  const { return m_filePath;  }
    void    setFilePath(const QString &p) { m_filePath = p; }

private:
    QString m_filePath;
    QString m_lastError;

    static const QString HEADER;
};

#endif // FILEMANAGER_H
