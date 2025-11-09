# ToDoListManager

A professional Qt-based desktop application for managing to-do tasks with an intuitive graphical user interface and command-line interface. Built with C++17 and Qt5, implementing Object-Oriented Programming principles with a clean, modular architecture.

## 📋 Project Purpose

ToDoListManager is a feature-rich task management application that allows users to:
- Create, complete, and remove tasks through an interactive GUI with checkboxes
- Execute commands via a text-based interface
- View real-time task updates and operation logs
- Execute batch commands from script files
- Experience a fully responsive, adaptive user interface

## 🏗️ Design and Architecture

### Architecture Pattern: Model-View-Controller (MVC)

The application follows a clean separation of concerns:

- **Model Layer**: `Task` and `TaskManager` classes handle core business logic and data management
- **View Layer**: `MainWindow` and `TaskModel` (Qt Model/View) provide the user interface
- **Controller Layer**: `ToDoListApp` bridges the GUI with business logic, coordinating all interactions

### Key Design Principles

- **Modular Structure**: Source code organized into separate directories (`include/`, `src/`, `ui/`)
- **Encapsulation**: All classes use proper access modifiers and getters/setters
- **Separation of Concerns**: Business logic is completely independent of the GUI
- **Qt Model/View**: Interactive checkboxes using `QAbstractListModel` for proper data binding
- **Responsive UI**: Fully adaptive layout that resizes smoothly with window changes

### Core Components

#### Task (`Task.h` / `Task.cpp`)
- Encapsulates a single task entity with name and completion status
- Provides immutable getters and status modification methods
- Overloads `<<` operator for formatted output

#### TaskManager (`TaskManager.h` / `TaskManager.cpp`)
- Manages task collection using `std::map<std::string, Task>` for O(log n) operations
- Provides CRUD operations: `addTask()`, `removeTask()`, `completeTask()`, `setTaskCompletion()`
- Returns formatted task lists and descriptive log messages

#### CommandParser (`CommandParser.h` / `CommandParser.cpp`)
- Parses and validates text commands with robust error handling
- Supports multi-word task names using brace notation `{Task Name}`
- Handles batch file execution with recursive command processing

#### ToDoListApp (`ToDoListApp.h` / `ToDoListApp.cpp`)
- Controller class that coordinates all application components
- Manages `TaskManager`, `CommandParser`, and `LogModel` instances
- Emits Qt signals for reactive UI updates
- Unifies logging from both command-line and GUI interactions

#### TaskModel (`TaskModel.h` / `TaskModel.cpp`)
- Qt Model/View adapter implementing `QAbstractListModel`
- Enables interactive checkboxes in `QListView`
- Handles checkbox clicks by updating backend and generating logs

#### MainWindow (`mainwindow.h` / `mainwindow.cpp` / `mainwindow.ui`)
- Main application window with responsive layout
- Displays tasks in `QListView` with interactive checkboxes
- Shows log messages in `QTextEdit` with error highlighting
- Provides command input interface

## 📂 Project Structure

```
ToDoListManager/
├── include/              # All header files (.h)
│   ├── CommandParser.h
│   ├── LogModel.h
│   ├── mainwindow.h
│   ├── Task.h
│   ├── TaskManager.h
│   ├── TaskModel.h
│   └── ToDoListApp.h
├── src/                  # All implementation files (.cpp)
│   ├── CommandParser.cpp
│   ├── LogModel.cpp
│   ├── main.cpp
│   ├── mainwindow.cpp
│   ├── Task.cpp
│   ├── TaskManager.cpp
│   ├── TaskModel.cpp
│   └── ToDoListApp.cpp
├── ui/                   # UI design files
│   └── mainwindow.ui
├── build/                # Build artifacts (auto-generated)
│   ├── *.o              # Object files
│   ├── moc_*.cpp        # MOC-generated files
│   ├── ui_mainwindow.h  # Generated UI header
│   └── ToDoListManager  # Executable
├── Makefile              # Build system (primary)
├── ToDoListManager.pro   # Qt project file (optional)
├── README.md             # This file
└── script.txt            # Example command script
```

**Note**: The `build/` directory is automatically created during compilation and contains all generated files. It can be safely deleted with `make clean`.

## 🔧 Dependencies

### Required
- **Qt 5.9+** (Qt5Widgets, Qt5Core, Qt5Gui modules)
- **C++17 compatible compiler** (GCC 7+, Clang 5+, or MSVC 2017+)
- **pkg-config** (for Qt5 detection on Linux)
- **Qt development tools**:
  - `qmake` (optional, for .pro file builds)
  - `uic` (UI Compiler)
  - `moc` (Meta-Object Compiler)

### Platform-Specific
- **Linux**: Qt5 development packages (`libqt5widgets5-dev` on Debian/Ubuntu)
- **Windows**: Qt5 SDK or Qt Creator with Qt5 installation
- **macOS**: Qt5 via Homebrew or Qt official installer

## 🚀 Building and Running

### Method 1: Using Makefile (Recommended)

#### Linux/macOS

```bash
# Navigate to project directory
cd ToDoListManager

# Build the project
make

# Run the application
make run

# Or run directly
./build/ToDoListManager

# Clean build artifacts
make clean
```

#### Windows (MinGW/MSYS2)

```bash
# Ensure Qt5 is in PATH and pkg-config is available
# Navigate to project directory
cd ToDoListManager

# Build
mingw32-make

# Run
build\ToDoListManager.exe

# Clean
mingw32-make clean
```

### Method 2: Using qmake

```bash
# Navigate to project directory
cd ToDoListManager

# Generate Makefile from .pro file
qmake ToDoListManager.pro

# Build (Linux/macOS)
make

# Build (Windows MinGW)
mingw32-make

# Run
./build/ToDoListManager    # Linux/macOS
build\ToDoListManager.exe  # Windows
```

### Method 3: Using Qt Creator

1. Open Qt Creator
2. **File** → **Open File or Project**
3. Select `ToDoListManager.pro`
4. Configure build settings (if prompted)
5. Click **Build** (or press `Ctrl+B`)
6. Click **Run** (or press `Ctrl+R`)

## 📖 Usage Guide

### Basic Operations

#### Adding Tasks

**Via Command:**
```
add_task -name {Buy groceries}
```

**Via GUI:**
- Tasks are added through the command interface only

#### Completing Tasks

**Via Command:**
```
complete_task -name {Buy groceries}
```

**Via GUI:**
- Click the checkbox next to a task in the task list
- The task status updates immediately
- A log message appears confirming the action

#### Removing Tasks

**Via Command:**
```
remove_task -name {Buy groceries}
```

#### Listing Tasks

**Via Command:**
```
list_tasks
```

**Via GUI:**
- Tasks are automatically displayed in the task list view
- Completed tasks show a checked checkbox `[X]`
- Pending tasks show an unchecked checkbox `[ ]`

#### Batch Execution

Execute multiple commands from a file:
```
execute_file -file_path {script.txt}
```

Example `script.txt`:
```
add_task -name {Task 1}
add_task -name {Task 2}
complete_task -name {Task 1}
list_tasks
```

### Command Syntax

- **Task names with spaces**: Use braces `{Task Name}`
- **Single-word tasks**: Braces optional: `add_task -name Task1`
- **File paths**: Use braces for paths with spaces: `execute_file -file_path {/path/to/file.txt}`

### UI Features

- **Responsive Layout**: Window resizes smoothly; widgets adapt automatically
- **Interactive Checkboxes**: Click to toggle task completion
- **Log Display**: All operations logged with error messages highlighted in red
- **Command History**: Previous commands visible in log area

## ⚠️ Known Issues and Limitations

1. **No Persistent Storage**: Tasks are stored in-memory only. All data is lost when the application closes.

2. **Task Name Uniqueness**: Task names must be unique. Attempting to add a duplicate task will result in an error.

3. **File Path Handling**: File paths in `execute_file` command must be relative to the current working directory or absolute paths.

4. **No Undo/Redo**: There is no undo functionality for task operations.

5. **Single Window**: The application supports only one main window instance.

6. **No Task Prioritization**: All tasks are treated equally; no priority levels or categories.

7. **No Task Descriptions**: Tasks only have names; no additional description fields.

## 🎨 Features

- ✅ **Modular Architecture**: Clean separation of business logic and UI
- ✅ **Interactive GUI**: Click checkboxes to toggle task completion
- ✅ **Command Interface**: Text-based commands for all operations
- ✅ **Batch Processing**: Execute multiple commands from files
- ✅ **Real-time Updates**: UI updates immediately on task changes
- ✅ **Error Handling**: Descriptive error messages for all operations
- ✅ **Responsive Design**: Adaptive layout that works at any window size
- ✅ **Logging System**: Comprehensive logging with error highlighting
- ✅ **Qt Model/View**: Proper data binding with interactive checkboxes
- ✅ **Cross-platform**: Works on Linux, Windows, and macOS

## 🧪 Testing

A sample command script (`script.txt`) is included for testing:

```bash
# Execute the test script
./build/ToDoListManager
# Then enter: execute_file -file_path {script.txt}
```

## 🔍 Troubleshooting

### Build Issues

**Error: "pkg-config: command not found"**
- Install pkg-config: `sudo apt-get install pkg-config` (Linux)

**Error: "Qt5Widgets not found"**
- Install Qt5 development packages: `sudo apt-get install libqt5widgets5-dev` (Linux)
- Ensure Qt5 is in your PATH (Windows)

**Error: "uic: command not found"**
- Install Qt5 development tools
- Add Qt5 bin directory to PATH

### Runtime Issues

**Application won't start**
- Ensure Qt5 runtime libraries are installed
- Check that `build/ToDoListManager` has execute permissions: `chmod +x build/ToDoListManager`

**UI not displaying correctly**
- Rebuild the project: `make clean && make`
- Ensure `ui_mainwindow.h` is generated in `build/` directory

## 📝 Development Notes

- All build artifacts are isolated in the `build/` directory
- Source code is organized into `include/`, `src/`, and `ui/` directories
- The Makefile automatically handles MOC and UIC code generation
- The `clean` target removes the entire `build/` directory
- No generated files are stored in source directories

## 📄 License

This project is provided as-is for educational and demonstration purposes.

---

**Developed with Qt and C++.**
