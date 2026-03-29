# 2D Stack-Based Linked Grid Game

This project implements a sophisticated **2D Four-Way Linked List** (also known as an Orthogonal List) where every node acts as a container for a **LIFO Stack**. Developed as a part of a Computer Science & Engineering assignment, it demonstrates advanced pointer management, dynamic memory allocation, and data structure design.

## 🏗️ Data Structure Architecture

The core of the project is a custom-built 2D grid where nodes are interconnected via pointers in four directions. Unlike a standard array, this structure allows for flexible navigation and dynamic memory control.

### Node Structure
Each `Node` object consists of:
* **`CharStack stack`**: A fixed-capacity stack holding player pieces (`'W'` or `'B'`).
* **`Node* up, down, left, right`**: Pointers to adjacent neighbors in the grid.

### Visual Representation
```text
      [Node] <---> [Node] <---> [Node]
        ^            ^            ^
        |            |            |
        v            v            v
      [Node] <---> [Node] <---> [Node]