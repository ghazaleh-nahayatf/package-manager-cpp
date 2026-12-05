# C++ Package Manager

## Introduction

This project is a command line package manager implemented in C++.

User can install , remove packages ,view instlled packages and show their command history.

This project uses three data structures, linked lists , queues and stacks.

## Features

- Package Installation: Install packages along with their required dependencies.
- Package Removal: Remove directly installed packages and their unnecessary dependencies.
- Dependency Management: Automatically resolve package dependencies before installation.
- Cycle Detection: Detect circular dependencies and prevent invalid installations.
- Missing Dependency Handling: Detect dependencies that do not exist in the registry.
- Installation Promotion: Promote an already installed dependency to a directly installed package.
- Installation Status: Display all installed packages and distinguish between direct installations and dependencies.
- Command History: Store and display previously executed commands.
- Confirmation Before Changes: Ask the user for confirmation before installing or removing packages.

## Custom Data Structures

The project uses three generic data structures implemented from scratch:

-Linked List: Used to store package information and manage installed packages.

-Queue: Used to process package installation and removal operations in the required order.

-Stack: Used to store command history, allowing the most recent commands to be accessed first.

## Project Structure

The project is organized into the following directories and files:

```text
package-manager-cpp/
│
├── data/
│   └── registry.json
│
├── src/
│   ├── LinkedList.h
│   ├── Queue.h
│   ├── Stack.h
│   ├── Exceptions.h
│   ├── PackageDefinition.h
│   ├── PackageDefinition.cpp
│   ├── PackageRegistry.h
│   ├── PackageRegistry.cpp
│   ├── InstalledPackage.h
│   ├── InstalledPackage.cpp
│   ├── InstalledStore.h
│   ├── InstalledStore.cpp
│   ├── CommandHistory.h
│   ├── CommandHistory.cpp
│   ├── DependencyResolver.h
│   ├── DependencyResolver.cpp
│   ├── PackageManager.h
│   ├── PackageManager.cpp
│   ├── CommandInterface.h
│   ├── CommandInterface.cpp
│   ├── RegistryLoader.h
│   ├── RegistryLoader.cpp
│   ├── json.hpp
│   └── main.cpp
│
├── .vscode/
│   ├── tasks.json
│   └── launch.json
│
└── README.md
```

### Directory and File Description

- data/: Contains the initial package registry in JSON format.
- src/: Contains the source code, custom data structures, and project classes.
- LinkedList.h, Queue.h, Stack.h: Implement the three generic data structures.
- PackageRegistry: Manages available package definitions.
- InstalledStore: Stores information about installed packages.
- DependencyResolver: Resolves dependencies and detects dependency cycles.
- PackageManager: Handles package installation and removal operations.
- CommandInterface: Processes user commands through the command-line interface.
- RegistryLoader: Loads package definitions from the JSON registry file.
- main.cpp: Initializes the application and starts the command interface.
- json.hpp: Provides JSON parsing functionality.
- .vscode/: Contains Visual Studio Code build and debug configurations.

## Architecture

The project follows an MVC-based architecture (Model-View-Controller) to separate data management, application logic, and user interaction.

### Model

The Model layer manages package information and the installation state.

Main components:

- PackageDefinition: Stores a package name and its dependencies.
- PackageRegistry: Stores all available package definitions.
- InstalledPackage: Represents an installed package and its installation status.
- InstalledStore: Manages the collection of installed packages.
- CommandHistory: Stores previously executed commands.

### Controller

The Controller layer handles the main application logic and coordinates operations between the Model and the View.

Main components:

- PackageManager: Manages installation and removal operations.
- DependencyResolver: Resolves package dependencies, determines operation order, and detects dependency cycles.

### View

The View layer handles communication with the user.

- CommandInterface: Receives user commands, validates them, displays results, and asks for confirmation before installation or removal.

### Initialization

- RegistryLoader: Loads the initial package definitions from `data/registry.json` and initializes the registry.
- main.cpp: Creates the required objects and starts the command-line interface.

## Installation & Usage

### Requirements

- Windows operating system
- C++ compiler with C++17 support (MSVC)
- Visual Studio Code (recommended)

### Build the Project

1. Clone or download the project repository.
2. Open the project folder in Visual Studio Code.
3. Make sure the Microsoft C++ compiler is available.
4. Press `Ctrl + Shift + B` to build the project using the provided build task.

### Run the Project

Open the terminal in the project root directory and run:

```powershell
.\package-manager.exe
```

Important: Run the executable from the project root directory because the registry file is loaded using the relative path `data/registry.json`.

### Available Commands

| Command             | Description                            |
| ------------------- | -------------------------------------- |
| `install <package>` | Install a package and its dependencies |
| `remove <package>`  | Remove a directly installed package    |
| `list`              | Display installed packages             |
| `history`           | Display command history                |
| `help`              | Display available commands             |
| `exit` or `quit`    | Exit the program                       |

### Example

```text
> install app
> list
> history
> remove app
> quit
```

## Data Structures & Complexity Analysis

### 1. Linked List

A generic Linked List is used to store package definitions, installed packages, dependencies, and other collections.

- Adding an element at the beginning: O(1)
- Adding an element at the end: O(1)
- Removing the first element: O(1)
- Searching for an element: O(n)
- Accessing an element by index: O(n)

**Reason for use:** It provides dynamic memory allocation and efficient insertion and removal at the beginning or end.

### 2. Queue

A generic Queue is used to process package installation and removal plans.

- Enqueue: O(1)
- Dequeue: O(1)
- Accessing the front element: O(1)

**Reason for use:** It follows the FIFO (First In, First Out) principle and helps process planned operations in order.

### 3. Stack

A generic Stack is used to maintain command history.

- Push: O(1)
- Pop: O(1)
- Accessing the top element: O(1)

**Reason for use:** It follows the LIFO (Last In, First Out) principle, making the most recent command available first.

### Main Operation Complexity

Let:

- P = Number of packages in the registry
- I = Number of installed packages
- E = Number of dependency relationships

| Operation                            | Time Complexity                                         |
| ------------------------------------ | ------------------------------------------------------- |
| Finding a package in the registry    | O(P)                                                    |
| Finding an installed package         | O(I)                                                    |
| Adding an element to the Linked List | O(1)                                                    |
| Queue operations                     | O(1)                                                    |
| Stack operations                     | O(1)                                                    |
| Dependency resolution                | O(P(P + E)) in the worst case with Linked List searches |

The dependency resolution complexity includes the cost of searching for package and visit information using Linked Lists.

## Error Handling & Test Cases

### Error Handling

The application handles common errors to prevent unexpected termination and maintain a consistent installation state.

Handled cases include:

- Package not found in the registry.
- Missing package dependencies.
- Circular dependencies.
- Attempting to remove a package that is still required by another installed package.
- Attempting to remove a package that is not directly installed.
- Invalid commands and arguments.
- Invalid confirmation responses.

### Test Cases

The following scenarios are tested:

- Installing a package with multiple levels of dependencies.
- Promoting an installed dependency to a directly installed package.
- Reinstalling an already directly installed package.
- Removing a package and its unnecessary dependencies.
- Detecting circular dependencies.
- Handling missing dependencies.
- Cancelling an installation or removal operation without changing the installation state.
