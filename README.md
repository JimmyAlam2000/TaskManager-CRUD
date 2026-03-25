# Task Manager Pro – Qt Creator
## Cognifyz Level 3 | Task 5: CRUD + File I/O Persistence

---

## 1. SYSTEM ARCHITECTURE

```
┌─────────────────────────────────────────────────────┐
│                   Presentation Layer                │
│                   MainWindow (UI)                   │
│  ┌──────────────┐           ┌─────────────────────┐ │
│  │  Form Panel  │           │    Table Panel      │ │
│  │  (Add/Edit)  │◄─signals─►│  (Display/Select)  │ │
│  └──────────────┘           └─────────────────────┘ │
└─────────────────┬───────────────────────────────────┘
                  │ calls
┌─────────────────▼───────────────────────────────────┐
│                   Business Logic Layer              │
│          Task Model (struct Task)                   │
│   • toCSV()  – serialize to pipe-delimited string  │
│   • fromCSV()– deserialize from string             │
└─────────────────┬───────────────────────────────────┘
                  │ calls
┌─────────────────▼───────────────────────────────────┐
│                  Data / File I/O Layer              │
│            FileManager (QFile + QTextStream)        │
│   • saveTasks() – WriteOnly | Text                 │
│   • loadTasks() – ReadOnly  | Text                 │
│   • Error handling + validation                    │
└─────────────────┬───────────────────────────────────┘
                  │ reads/writes
┌─────────────────▼───────────────────────────────────┐
│               tasks.txt  (Persistent Storage)       │
│  # Header lines (ignored on load)                  │
│  1|Buy groceries|...|High|Pending|2026-03-30        │
│  2|Write report|...|Medium|Done|2026-03-25          │
└─────────────────────────────────────────────────────┘
```

### File Structure
```
TaskManager_Qt/
├── TaskManager.pro    ← Qt project file
├── main.cpp           ← Entry point
├── task.h             ← Task model (struct + CSV codec)
├── filemanager.h/cpp  ← All file I/O (QFile, QTextStream)
├── mainwindow.h/cpp   ← Full UI (CRUD + file operations)
└── tasks.txt          ← Auto-generated data file
```

### Design Patterns Used
| Pattern | Where |
|---|---|
| MVC (Model-View-Controller) | Task = Model, QTableWidget = View, MainWindow = Controller |
| Single Responsibility | FileManager only does I/O; Task only holds data |
| Error Propagation | FileManager returns bool + sets lastError() string |

---

## 2. HOW TO SET UP IN QT CREATOR

### Step 1 – Create the Project
1. Open **Qt Creator**
2. Click **File → New File or Project**
3. Choose **Qt Widgets Application** → Next
4. Name it `TaskManager`, choose a folder → Next
5. Select **Desktop Qt** kit → Next → Finish

### Step 2 – Replace Generated Files
Qt Creator generates `main.cpp`, `mainwindow.h`, `mainwindow.cpp`.
**Delete** the generated content and paste in the code from this project.

### Step 3 – Add New Files
In Qt Creator's project tree:
- Right-click the project → **Add New → C++ Header File** → name it `task.h`
- Right-click → **Add New → C++ Class** → name it `FileManager`  
  (produces `filemanager.h` + `filemanager.cpp`)

### Step 4 – Copy the Code
Paste each file's contents from this project into the corresponding Qt Creator files.

### Step 5 – Check the .pro File
Your `TaskManager.pro` should have:
```
QT += core gui widgets
CONFIG += c++17
SOURCES += main.cpp mainwindow.cpp filemanager.cpp
HEADERS += mainwindow.h filemanager.h task.h
```

### Step 6 – Build and Run
- Press **Ctrl+R** (Run) or click the green ▶ button
- The app opens; `tasks.txt` is created automatically in the build folder

---

## 3. HOW THE CODE WORKS (Procedure)

### A. Adding a Task (CREATE)
1. User fills the form (title, description, priority, status, due date)
2. Clicks **Add Task**
3. `onAddTask()` calls `validateForm()` → checks title not empty
4. `taskFromForm()` creates a `Task` struct from the form fields
5. `nextId()` returns `maxId + 1` (auto-increment)
6. Task is appended to `m_tasks` (in-memory vector)
7. `populateTable()` re-renders the table

### B. Reading Tasks (READ)
- All tasks displayed in `QTableWidget`
- Color-coded: High=red, Medium=orange, Low=green; Done=green, In Progress=blue
- Live search via `onSearch()` filters rows by title/description

### C. Updating a Task (UPDATE)
1. User clicks a row in the table
2. `onTableRowSelected()` fills the form and sets `m_editingId`
3. Add button disables; Update/Delete buttons enable
4. User edits and clicks **Update Task**
5. `onUpdateTask()` finds the task by ID in `m_tasks` and replaces it

### D. Deleting a Task (DELETE)
1. Row selected → `m_editingId` set
2. User clicks **Delete Task**
3. `onDeleteTask()` uses `std::remove_if` to erase from vector
4. Table refreshed

### E. Saving to File (FILE WRITE)
```
onSaveToFile()
  └─► FileManager::saveTasks(m_tasks)
        └─► QFile::open(WriteOnly | Text)
              └─► QTextStream writes header + task.toCSV() per line
                    └─► QFile::close()
                          └─► Verify file size > 0
```
Each task becomes one pipe-delimited line:
```
1|Buy groceries|Get milk and eggs|High|Pending|2026-03-30
```

### F. Loading from File (FILE READ)
```
onLoadFromFile()
  └─► FileManager::loadTasks(tasks)
        └─► Check file exists (no error if not – first run)
              └─► QFile::open(ReadOnly | Text)
                    └─► Read line by line, skip '#' comments
                          └─► Task::fromCSV(line) per data line
                                └─► Append to vector
```

### G. Error Handling
| Scenario | Handling |
|---|---|
| File doesn't exist on load | Silent – treated as empty list |
| File can't be opened (permissions) | `QMessageBox::critical` + status bar error |
| Malformed line in file | Skipped with warning in `lastError()` |
| Disk full on save | File size check after write |
| Empty title | `QMessageBox::warning` – operation blocked |

---

## 4. TESTING THE PERSISTENCE

1. **Add** 3–4 tasks with different priorities/statuses
2. Click **💾 Save to File** → confirm success message
3. Click **File → Quit** to close the application
4. Re-open the application → tasks load automatically ✅
5. Open `tasks.txt` in Notepad to inspect the raw data
6. Manually corrupt a line in the file → reload → verify graceful error handling

---

## 5. SAMPLE tasks.txt OUTPUT
```
# TaskManager Pro – Data File
# Format: id|title|description|priority|status|dueDate
# DO NOT EDIT MANUALLY
1|Buy groceries|Get milk, eggs, and bread|High|Pending|2026-03-30
2|Write report|Monthly progress report for team|Medium|In Progress|2026-03-28
3|Call dentist|Book annual checkup|Low|Done|2026-03-25
```
## Download & Run
No Qt installation needed!

1. Go to [Releases](../../releases)
2. Download `TaskManager-v1.0.zip`
3. Extract the zip
4. Double-click `TaskManager.exe`
