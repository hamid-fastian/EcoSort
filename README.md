\<!-- PROJECT HEADER -->

\<div align="center">

&#x20; \<h1>♻️ EcoSort\</h1>   \<h3>Smart Waste Management System\</h3>

&#x20; \<p>     An intelligent waste management solution powered by     \<b>C++ and Data Structures & Algorithms.\</b>   \</p>

&#x20; \<p>     \<img src="[https://img.shields.io/badge/Language-C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white](https://img.shields.io/badge/Language-C++-00599C?style=for-the-badge\&logo=cplusplus\&logoColor=white)" />     \<img src="[https://img.shields.io/badge/Domain-DSA-2E8B57?style=for-the-badge](https://img.shields.io/badge/Domain-DSA-2E8B57?style=for-the-badge)" />     \<img src="[https://img.shields.io/badge/Status-Completed-28A745?style=for-the-badge](https://img.shields.io/badge/Status-Completed-28A745?style=for-the-badge)" />   \</p>

&#x20; \<p>     \<a href="[https://github.com/hamid-fastian/EcoSort](https://github.com/hamid-fastian/EcoSort)">       \<strong>Explore Repository\</strong>     \</a>   \</p>

\</div>

---

## 📌 About The Project

**EcoSort** is a Smart Waste Management System developed using C++ and fundamental Data Structures and Algorithms. The project focuses on organizing and managing waste collection operations through efficient request handling, priority-based processing, waste bin management, and graph-based route planning.

The system integrates multiple custom data structures to simulate a structured waste collection workflow. It demonstrates how different data structures and algorithms can work together to solve practical problems involving data organization, request processing, and network optimization.

EcoSort was developed as an academic project to apply theoretical concepts of Data Structures and Algorithms in a practical software development environment.

## 🎯 Project Objectives

- Develop a waste management system using C++ and Object-Oriented Programming.
- Implement fundamental data structures from scratch.
- Manage waste bins and collection requests efficiently.
- Organize pending requests using a queue.
- Process collection requests according to priority.
- Manage truck rotation using a circular linked list.
- Implement hash tables for efficient data retrieval.
- Represent collection networks using graph structures.
- Apply graph algorithms for traversal and shortest-path calculations.
- Integrate individual modules into a complete system.

## ✨ Key Features

- **Collection Request Management:** Create, maintain, and process waste collection requests.
- **Waste Bin Management:** Maintain bin records and their associated information.
- **Priority-Based Processing:** Organize collection requests using a Max Heap.
- **Pending Request Management:** Handle pending requests through a FIFO queue.
- **Truck Rotation:** Manage truck rotation using a Circular Linked List.
- **Efficient Data Retrieval:** Use Hash Tables for request and bin lookup.
- **Graph Representation:** Represent collection locations through a weighted graph.
- **Graph Traversal:** Explore the network using BFS and DFS.
- **Cycle Detection:** Detect cycles within the graph.
- **Shortest Path Calculation:** Implement Dijkstra's algorithm using a custom priority queue.
- **Modular Architecture:** Separate functionality into independent and reusable modules.

---

## 🏗️ Data Structures & Algorithms

EcoSort incorporates several data structures and algorithms to manage different system operations.

| Data Structure / Algorithm | Application                                  |
| -------------------------- | -------------------------------------------- |
| Queue                      | Managing pending collection requests         |
| Circular Linked List       | Managing truck rotation                      |
| Max Heap                   | Priority-based request processing            |
| Hash Table                 | Efficient request and bin lookup             |
| Graph                      | Representing collection locations and routes |
| BFS                        | Breadth-First Search traversal               |
| DFS                        | Depth-First Search traversal                 |
| Cycle Detection            | Detecting cycles in the graph                |
| Dijkstra's Algorithm       | Calculating shortest paths                   |
| Custom Priority Queue      | Supporting Dijkstra's algorithm              |

## ⚙️ System Modules

### 1. Collection Request Management

Handles the creation, validation, and processing of waste collection requests.

Each collection request maintains relevant information:

- Request ID
- Bin ID
- Location ID
- Priority
- Request Status
- Assigned Truck ID

The module supports duplicate request checking, bin validation, and management of pending and assigned requests.

### 2. Queue Module

Implements a linked-list-based FIFO queue for managing pending collection requests.

**Implemented Operations:**

- `Enqueue()` – Insert a new request.
- `Dequeue()` – Remove the front request.
- `Peek()` – View the front request.
- `Remove()` – Remove a specific request.
- `IsEmpty()` – Check whether the queue is empty.
- `Size()` – Return the number of pending requests.
- `Display()` – Display pending requests.

### 3. Circular Linked List Module

Implements a Circular Linked List to manage truck rotation.

The circular structure allows continuous traversal through available trucks, supporting an organized truck assignment workflow.

### 4. Heap Module

Implements a Max Heap for priority-based collection request processing.

Requests are organized according to their priority, allowing the system to retrieve the highest-priority request efficiently.

**Implemented Operations:**

- `insert()` – Insert a new request.
- `extractMax()` – Retrieve and remove the highest-priority request.
- `isEmpty()` – Check whether the heap is empty.

### 5. Graph Module

Represents the waste collection network using a weighted adjacency list.

The graph module implements different graph algorithms for exploring the collection network and calculating shortest paths.

**Implemented Functionality:**

- Weighted graph representation
- Edge insertion
- Breadth-First Search (BFS)
- Depth-First Search (DFS)
- Cycle detection
- Connected component traversal
- Dijkstra's shortest-path algorithm
- Custom priority queue implementation

A custom priority queue is used in the Dijkstra implementation instead of the STL `priority_queue`.

### 6. Hash Table Module

Implements Hash Tables for efficient storage and retrieval of system records.

The module supports searching and managing collection request and waste bin information through hashing techniques.

---

## 🛠️ Technology Stack

| Technology | Purpose                              |
| ---------- | ------------------------------------ |
| C++        | Core system implementation           |
| C++17      | Programming language standard        |
| HTML       | Frontend structure                   |
| CSS        | Frontend styling                     |
| JavaScript | Frontend functionality               |
| Node.js    | Backend bridge and integration       |
| Git        | Version control                      |
| GitHub     | Repository hosting and collaboration |

## 📂 Project Structure

```text
EcoSort/
│
├── Collection_Request/
│
├── Graph/
│
├── Hash_Table/
│
├── Heap/
│
├── Linked_List/
│
├── Queue/
│
├── frontend/
│
├── CollectionRequest.h
│
├── Graph.h
├── Graph.cpp
│
├── Hash_Table.h
├── Hash_tables.cpp
│
├── Heap.h
├── Heap.cpp
│
├── Linked_List.h
├── Linked_List.cpp
│
├── Queue.h
├── Queue.cpp
│
├── main.cpp
├── bridge.cpp
├── bridge_server.js
│
├── package.json
├── package-lock.json
│
└── README.md
```

## 🚀 Installation & Setup

### Prerequisites

Make sure the following tools are installed:

- Git
- G++ compiler with C++17 support
- Node.js
- npm

### Step 1: Clone the Repository

```bash
git clone https://github.com/hamid-fastian/EcoSort.git
```

### Step 2: Navigate to the Project Directory

```bash
cd EcoSort
```

### Step 3: Install Dependencies

```bash
npm install
```

### Step 4: Build the C++ Integration

```bash
npm run build:cpp
```

### Step 5: Start the Application

```bash
npm start
```

The application uses the Node.js bridge to connect the frontend with the C++ functionality.

---

## 🧠 Development Highlights

Throughout the development of EcoSort, the following concepts were applied:

- Implementation of custom data structures.
- Object-Oriented Programming principles.
- Modular programming and code organization.
- Efficient memory management using pointers.
- Dynamic memory allocation.
- Algorithm design and complexity analysis.
- Graph representation and traversal techniques.
- Priority-based request processing.
- Integration of multiple data structures.
- Collaborative development using Git and GitHub.

## 👨‍💻 Team Contributions

EcoSort was developed collaboratively by:

| Team Member          | Contributions                                                                                                      |
| -------------------- | ------------------------------------------------------------------------------------------------------------------ |
| **Malik Hamid Raza** | Queue implementation, Graph algorithms, Dijkstra's shortest-path algorithm, route planning, and system integration |
| **Furqan Mahmood**   | Circular Linked List and collection management contributions                                                       |

Both team members contributed to developing and integrating the project modules.

## 📚 Learning Outcomes

This project provided practical experience in:

- Understanding and implementing Data Structures and Algorithms.
- Applying OOP principles in a real-world-inspired application.
- Managing dynamic data using pointers and linked structures.
- Implementing priority-based operations using heaps.
- Understanding hashing and efficient data retrieval.
- Solving graph-related problems using BFS, DFS, and Dijkstra's algorithm.
- Integrating multiple modules into a complete system.
- Working collaboratively with Git and GitHub.

---

## 📌 Project Status

\<p align="center">   \<img src="[https://img.shields.io/badge/Project-Completed-success?style=for-the-badge](https://img.shields.io/badge/Project-Completed-success?style=for-the-badge)" /> \</p>

**EcoSort is a completed academic project** demonstrating the practical implementation and integration of Data Structures and Algorithms using C++.

## 🔗 Repository

\<p align="center">
&#x20; \<a href="[https://github.com/hamid-fastian/EcoSort](https://github.com/hamid-fastian/EcoSort)">
&#x20;   \<img src="[https://img.shields.io/badge/GitHub-EcoSort-181717?style=for-the-badge&logo=github](https://img.shields.io/badge/GitHub-EcoSort-181717?style=for-the-badge\&logo=github)" />
&#x20; \</a>
\</p>

---

## ⭐ Support

If you find this project interesting, consider giving the repository a star!

\<p align="center">
&#x20; \<a href="[https://github.com/hamid-fastian/EcoSort](https://github.com/hamid-fastian/EcoSort)">
&#x20;   \<img src="[https://img.shields.io/badge/⭐\_Star_EcoSort-on_GitHub-yellow?style=for-the-badge](https://img.shields.io/badge/⭐_Star_EcoSort-on_GitHub-yellow?style=for-the-badge)" />
&#x20; \</a>
\</p>

\<p align="center">
&#x20; \<b>♻️ EcoSort\</b>
&#x20; \<br/>
&#x20; Smarter Systems. Cleaner Environment.
&#x20; \<br/>\<br/>
&#x20; Made with ❤️ using C++
\</p>
