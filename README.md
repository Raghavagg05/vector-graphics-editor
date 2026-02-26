# Vector Graphics Editor (C++ & Qt)

A feature-rich, object-oriented vector drawing application built using the **Qt Framework**. This project demonstrates advanced C++ concepts including polymorphism, design patterns (Command, Prototype), and a clean separation of concerns between UI, logic, and data.


### Build Instructions (VS Code Terminal)

Since this project is hosted locally, follow these steps to build and run the application from your command line or VS Code terminal:

1.  **Navigate to Project Directory**
    Open your terminal and ensure you are in the root folder of the project (where `CMakeLists.txt` is located).

2.  **Configure the Project**
    Generate the build files in a separate `build` directory:
    ```bash
    cmake -S . -B build
    ```

3.  **Compile the Code**
    Run the build command to compile the executable:
    ```bash
    cmake --build build
    ```

4.  **Run the Application**
    Execute the newly created binary based on your operating system:

    **For Linux / macOS:**
    ```bash
    ./build/VectorEditor
    ```

    **For Windows (MinGW):**
    ```cmd
    .\build\VectorEditor.exe
    ```

    **For Windows (MSVC):**
    *(Note: MSVC creates a multi-configuration build, so the executable is placed inside a `Debug` or `Release` folder)*
    ```cmd
    .\build\Debug\VectorEditor.exe
    ```

## Project Overview

This application allows users to create, manipulate, and persist vector graphics. The core engine is built on a robust **Undo/Redo stack** that captures granular state changes, and the architecture has been refactored to separate event handling from business logic.

### Key Features

#### Drawing Tools
* **Shapes**: Line, Rectangle, Circle, Hexagon, Rounded Rectangle, Freehand Drawing.
* **Text Tool**: Insert editable text strings directly onto the canvas.
* **Styling**: Independent control over **Pen Color** (Stroke) and **Fill Color** (including transparency).

#### Editing & Manipulation
* **Smart Selection**: Click to select shapes. The selection highlights with a dashed bounding box and control handles.
* **Constraint-Based Resizing**: Resize shapes using anchors. Includes **clamping logic** to prevent shapes from flipping or inverting when dragged past their opposite edge.
* **Clipboard Operations**: Full support for **Cut**, **Copy**, and **Paste** of shape objects.
* **Move**: Drag and drop translation of objects.

#### History Management
* **Infinite Undo/Redo**: Every action (Create, Move, Resize, Delete, Style Change) is reversible.
* **Smart State Detection**: The system intelligently detects modifications by comparing deep copies of shape states to ensure every subtle change is recorded.

#### File I/O
* **Save/Save As**: distinct logic for saving new files vs. overwriting existing ones.
* **Load**: Serialize drawings to a custom file format to save your work and resume later.

---

## Technical Architecture

### 1. The Command Pattern (Undo/Redo)
To support Undo/Redo, the application does not simply save snapshots of the whole screen. Instead, it encapsulates every user action as a `Command` object.
* **Implementation**: A `Command` struct holds the `type` (ADD, MODIFY, DELETE), a pointer to the target `Shape`, and snapshots of the `before_state` and `after_state`.
* **Benefit**: This allows for memory-efficient history tracking and precise restoration of object properties.

### 2. The Prototype Pattern
* **Usage**: The `Shape::clone()` virtual method.
* **Purpose**: When a user selects a shape to edit or copy, the system creates a "deep copy" clone. This allows operations on abstract `Shape` pointers without knowing the concrete class type.

---

## File Structure

| File | Description |
| :--- | :--- |
| **`mainwindow.cpp / .h`** | Manages the top-level UI, toolbar buttons, menus, and file dialogs. |
| **`canvas.cpp / .h`** | The main widget surface. It delegates logic to the helper files below. |
| **`canvas_funcs.cpp`** | Implements backend logic for Undo, Redo, Cut, Copy, and Paste. |
| **`mouse_handlers.cpp`** | Implements interaction logic: `handle_press`, `handle_move`, `handle_release`. |
| **`std_ops.cpp / .h`** | Defines core data structures: `Point`, `Color` (with Alpha), and `RectBounds`. |
| **`shape.h`** | Abstract base class defining the virtual interface (`draw`, `clone`, `contains`). |
| **`line.h`, `rect.h`, etc.** | Concrete implementations of specific geometric shapes. |
| **`helper_func.h`** | Static utility class for file serialization (Save/Load logic). |

---

## Getting Started

### Prerequisites
* **C++ Compiler**: MinGW, MSVC, or GCC supporting C++17.
* **Qt Framework**: Qt 6.0+ (Ensure it is found in your system PATH or CMake prefix).
* **Build System**: CMake (Version 3.5 or later).

## Usage Guide

1.  **Select a Tool**: Choose a shape from the toolbar (Line, Rect, Circle, etc.).
2.  **Draw**: Click and drag on the white canvas to create the shape.
3.  **Select & Edit**:
    * Switch to the **Select Tool**.
    * Click a shape to reveal its bounding box.
    * **Move**: Drag the shape body.
    * **Resize**: Drag the white square handles.
4.  **Style**: With a shape selected, click "Pen Color" or "Fill Color" to change appearance.
5.  **Clipboard**: Select a shape, use **Copy** and **Paste** to duplicate it.
6.  **Undo/Redo**: Use the toolbar buttons or standard shortcuts (`Ctrl+Z`, `Ctrl+Y`) to revert changes.