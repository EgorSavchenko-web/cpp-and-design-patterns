# File System Directory Walker

## Overview

This C++ program implements a hierarchical file system simulator that applies three key design patterns: **Flyweight**, **Iterator**, and **Visitor**. The system efficiently manages files and directories with shared properties, provides tree traversal capabilities, and allows for extensible operations on the filesystem structure.

## Problem Description

The task involves designing a file system that handles files and directories in a hierarchical structure. The system must:

1. **Manage File Properties Efficiently**: Use the Flyweight pattern to share common file attributes (extension, permissions, owner, group) across multiple files to minimize memory usage.
2. **Traverse Directory Trees**: Implement an Iterator pattern to navigate and display directory contents in a Linux-style tree format.
3. **Perform Operations on File System**: Utilize the Visitor pattern to compute total sizes of directory subtrees without modifying the node classes.

## Design Patterns Implemented

### 1. **Flyweight Pattern**

- **Purpose**: Share immutable file property objects across multiple files to reduce memory footprint
- **Implementation**:
  - `FileAttributes` struct stores owner, group, extension, and read-only flag
  - `FileAttrFactory` class caches and reuses `FileAttributes` instances
  - Custom hasher (`FileAttrKeyHasher`) and key structure (`FileAttrKey`) for cache lookups

### 2. **Iterator Pattern**

- **Purpose**: Provide uniform traversal of directory trees with depth-first ordering
- **Implementation**:
  - `FileSystemIterator` abstract interface
  - `FolderTraverser` concrete iterator for depth-first traversal
  - `EmptyIterator` for leaf (file) nodes
  - Tree visualization with proper indentation and branch characters

### 3. **Visitor Pattern**

- **Purpose**: Separate operations (size calculation) from the object structure
- **Implementation**:
  - `FileSystemVisitor` abstract interface
  - `TotalSizeCalculator` concrete visitor that accumulates file sizes
  - `accept()` methods in `Node` subclasses to enable visitation

## Class Structure

### Core Classes:

- **`Node`**: Abstract base class for all filesystem nodes
- **`Folder`**: Composite node representing directories (contains child nodes)
- **`DataFile`**: Leaf node representing individual files
- **`FileAttributes`**: Immutable structure for file metadata (Flyweight object)
- **`FileAttrFactory`**: Factory that creates and caches shared `FileAttributes` instances
- **`FileSystemIterator`**: Abstract iterator interface
- **`FolderTraverser`**: Concrete iterator for directory traversal
- **`FileSystemVisitor`**: Abstract visitor interface
- **`TotalSizeCalculator`**: Concrete visitor for size calculation

### Key Methods:

- **Flyweight Management**: `FileAttrFactory::get()` retrieves or creates shared properties
- **Tree Traversal**: `Folder::createIterator()` returns a depth-first iterator
- **Size Calculation**: `TotalSizeCalculator::visit()` accumulates sizes
- **Command Processing**: `parseCommand()` handles input parsing

## Input Format

The program reads commands from standard input:

1. First line: Number of commands `N` (1 ≤ N ≤ 10⁶)
2. Subsequent `N` lines: One command per line

### Command Types:

#### Directory Creation:

```
DIR <id> <parent_id> <name>
```

- `id`: Unique identifier for the directory
- `parent_id`: ID of parent directory (0 for root)
- `name`: Directory name

#### File Creation:

```
FILE <parent_id> <readonly_flag> <owner> <group> <size> <filename>
```

- `parent_id`: ID of containing directory
- `readonly_flag`: "T" for read-only, "F" otherwise
- `owner`: File owner string
- `group`: File group string
- `size`: File size in KB (can be decimal)
- `filename`: File name with optional extension

## Output Format

### Tree Display:

- Directories displayed with names only
- Files displayed with names and sizes in parentheses
- Tree structure shown with Unicode box-drawing characters (│, ├──, └──)
- Proper indentation based on depth in hierarchy

### Total Size:

- Total size of all files displayed at the beginning
- Format: "total: X.YKB" where X is whole KB, Y is tenths of KB

## Example Input/Output

### Input:

```
5
FILE 0 F root docker 12 note.txt
DIR 1234 0 project
DIR 4567 1234 src
FILE 4567 F root docker 35 code.cpp
FILE 0 F root docker 80.4 image.png
```

### Output:

```
total: 97.4KB
.
├── note.txt (12KB)
├── project
│   └── src
│       └── code.cpp (35KB)
└── image.png (80.4KB)
```

## Key Features

1. **Memory Efficiency**: Flyweight pattern minimizes memory usage for common file attributes
2. **Flexible Traversal**: Iterator pattern enables multiple traversal strategies
3. **Extensible Operations**: Visitor pattern allows adding new operations without modifying node classes
4. **Proper Tree Visualization**: Linux-style tree display with correct indentation
5. **Decimal Size Support**: Handles file sizes with tenths of KB precision

## Performance Considerations

- **Flyweight Cache**: Uses `unordered_map` with custom hash for O(1) property lookups
- **Tree Traversal**: Iterative depth-first traversal avoids recursion depth limits
- **Memory Management**: Proper cleanup of dynamically allocated nodes
- **Input Processing**: Efficient command parsing with tokenization

## Limitations

1. **Fixed Root**: Root directory always has ID 0 and name "."
2. **No Error Recovery**: Invalid commands are silently skipped
3. **Single Visitor Type**: Example implements only size calculation
4. **No File System Operations**: Read-only simulation (no create/delete/modify at runtime)

## UML Diagram

![UML Diagram](UML-Diagram.png)
