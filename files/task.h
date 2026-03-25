#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QStringList>

// ─────────────────────────────────────────────
//  Task Model  – single unit of data
// ─────────────────────────────────────────────
struct Task {
    int     id;
    QString title;
    QString description;
    QString priority;   // "High" | "Medium" | "Low"
    QString status;     // "Pending" | "In Progress" | "Done"
    QString dueDate;    // "YYYY-MM-DD"

    // Serialize to one CSV line
    QString toCSV() const {
        // Escape pipes inside fields
        auto esc = [](QString s){ return s.replace("|","\\|"); };
        return QString("%1|%2|%3|%4|%5|%6")
            .arg(QString::number(id), esc(title), esc(description),
                 esc(priority), esc(status), esc(dueDate));
    }

    // Deserialize from one CSV line
    static Task fromCSV(const QString &line) {
        QStringList f = line.split("|");
        Task t;
        if (f.size() < 6) return t;
        t.id          = f[0].toInt();
        t.title       = f[1];
        t.description = f[2];
        t.priority    = f[3];
        t.status      = f[4];
        t.dueDate     = f[5];
        // Unescape
        for (QString *s : {&t.title,&t.description,&t.priority,&t.status,&t.dueDate})
            s->replace("\\|","|");
        return t;
    }
};

#endif // TASK_H
