# Makefile for ToDoListManager Qt Project
# Modular structure: include/, src/, ui/, build/

# Compiler and tools
CXX = g++
UIC = uic
MOC = moc
PKG_CONFIG = pkg-config
MKDIR = mkdir -p
RM = rm -rf

# Directories
INCLUDE_DIR = include
SRC_DIR = src
UI_DIR = ui
BUILD_DIR = build

# Executable name
TARGET = $(BUILD_DIR)/ToDoListManager

# Qt configuration
QT_PKG = Qt5Widgets
QT_CFLAGS = $(shell $(PKG_CONFIG) --cflags $(QT_PKG))
QT_LIBS = $(shell $(PKG_CONFIG) --libs $(QT_PKG))

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -Wextra -fPIC $(QT_CFLAGS) -I$(INCLUDE_DIR) -I$(BUILD_DIR)
LDFLAGS = $(QT_LIBS)

# Source files
SOURCES = main.cpp \
         Task.cpp \
         TaskManager.cpp \
         CommandParser.cpp \
         LogModel.cpp \
         ToDoListApp.cpp \
         TaskModel.cpp \
         mainwindow.cpp

# Header files that need moc
MOC_HEADERS = LogModel.h \
             ToDoListApp.h \
             TaskModel.h \
             mainwindow.h

# UI files
UI_FILES = mainwindow.ui

# Generated files (in build directory)
UI_GENERATED = $(BUILD_DIR)/ui_mainwindow.h
MOC_GENERATED = $(BUILD_DIR)/moc_LogModel.cpp \
                $(BUILD_DIR)/moc_ToDoListApp.cpp \
                $(BUILD_DIR)/moc_TaskModel.cpp \
                $(BUILD_DIR)/moc_mainwindow.cpp

# Object files (in build directory)
SOURCES_OBJ = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)
MOC_OBJ = $(MOC_GENERATED:$(BUILD_DIR)/%.cpp=$(BUILD_DIR)/%.o)
OBJECTS = $(SOURCES_OBJ) $(MOC_OBJ)

# Default target
all: $(BUILD_DIR) $(UI_GENERATED) $(MOC_GENERATED) $(TARGET)

# Create build directory
$(BUILD_DIR):
	$(MKDIR) $(BUILD_DIR)

# Link executable
$(TARGET): $(OBJECTS) | $(BUILD_DIR)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Compile source files from src directory
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile MOC-generated files (already in build directory)
$(BUILD_DIR)/moc_%.o: $(BUILD_DIR)/moc_%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Generate UI header files
$(BUILD_DIR)/ui_mainwindow.h: $(UI_DIR)/mainwindow.ui | $(BUILD_DIR)
	$(UIC) $(UI_DIR)/mainwindow.ui -o $(BUILD_DIR)/ui_mainwindow.h

# Generate MOC files
$(BUILD_DIR)/moc_LogModel.cpp: $(INCLUDE_DIR)/LogModel.h | $(BUILD_DIR)
	$(MOC) $(INCLUDE_DIR)/LogModel.h -o $(BUILD_DIR)/moc_LogModel.cpp

$(BUILD_DIR)/moc_ToDoListApp.cpp: $(INCLUDE_DIR)/ToDoListApp.h | $(BUILD_DIR)
	$(MOC) $(INCLUDE_DIR)/ToDoListApp.h -o $(BUILD_DIR)/moc_ToDoListApp.cpp

$(BUILD_DIR)/moc_TaskModel.cpp: $(INCLUDE_DIR)/TaskModel.h | $(BUILD_DIR)
	$(MOC) $(INCLUDE_DIR)/TaskModel.h -o $(BUILD_DIR)/moc_TaskModel.cpp

$(BUILD_DIR)/moc_mainwindow.cpp: $(INCLUDE_DIR)/mainwindow.h | $(BUILD_DIR)
	$(MOC) $(INCLUDE_DIR)/mainwindow.h -o $(BUILD_DIR)/moc_mainwindow.cpp

# Dependencies for objects that need generated files
$(BUILD_DIR)/mainwindow.o: $(BUILD_DIR)/ui_mainwindow.h $(BUILD_DIR)/moc_mainwindow.cpp
$(BUILD_DIR)/LogModel.o: $(BUILD_DIR)/moc_LogModel.cpp
$(BUILD_DIR)/ToDoListApp.o: $(BUILD_DIR)/moc_ToDoListApp.cpp
$(BUILD_DIR)/TaskModel.o: $(BUILD_DIR)/moc_TaskModel.cpp

# Run target
run: $(TARGET)
	./$(TARGET)

# Clean target - removes entire build directory
clean:
	$(RM) $(BUILD_DIR)

# Phony targets
.PHONY: all clean run

# Prevent make from deleting intermediate files
.SECONDARY: $(MOC_GENERATED) $(UI_GENERATED)
