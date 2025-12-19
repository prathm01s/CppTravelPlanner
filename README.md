
# 🌍 Travel Planner System v5.0

A high-performance, production-grade C++ application for planning optimal travel routes. This project demonstrates advanced software engineering concepts including **Design Patterns**, **Concurrency**, **Modern C++ (C++17)**, and **System Architecture**.

## 🚀 Key Features

### 🧠 Advanced Algorithms
- **Dijkstra's Algorithm**: Finds the absolute shortest path based on distance.
- **A* Search (A-Star)**: Uses the **Haversine Formula** as a heuristic to optimize search speed using geospatial data (Latitude/Longitude).
- **BFS (Breadth-First Search)**: Finds routes with the minimum number of hops/transfers.

### 🏗️ Robust Architecture & Design Patterns
- **Observer Pattern**: Event-driven architecture allowing the `HistoryManager` to track searches automatically.
- **Strategy Pattern**: Runtime switching between pathfinding algorithms (`IPathfinder` interface).
- **Factory Pattern**: Centralized creation of pathfinding strategies (`PathfinderFactory`).
- **Decorator Pattern**: Adds benchmarking/profiling to algorithms without modifying their code (`BenchmarkDecorator`).
- **Command Pattern**: Encapsulates UI actions into objects, decoupling the menu from logic (`ICommand`).
- **Singleton Pattern**: Thread-safe logging system (`Logger` class).
- **Generic Programming**: Templated `Graph<T, E>` class supporting arbitrary node and edge types.

### ⚡ Performance & Concurrency
- **Asynchronous Loading**: Uses `std::async` and `std::future` to load large datasets (Cities & Routes) in parallel without blocking the main thread.
- **Move Semantics**: Optimized for high-throughput data handling.

### 🛡️ Reliability & Modern C++
- **std::optional**: Used for cleaner error handling in pathfinding results.
- **std::function & Lambdas**: Used for flexible event callbacks.
- **Custom Exception Hierarchy**: Granular error handling (`CityNotFoundException`, `FileLoadException`).
- **Unit Testing**: Integrated test suite verifying graph logic and algorithms.
- **Logging**: Detailed execution logs written to `travel_system.log`.

### 🌿 Sustainability
- **Carbon Footprint Analysis**: Automatically calculates CO2 emissions for every route based on transport mode (Car, Train, Flight).

---

## 🛠️ Tech Stack

- **Language**: C++17
- **Build System**: CMake
- **Data Format**: Structured Text (Extensible to JSON)
- **Tools**: Git, Make, GDB

---

## 📦 How to Build & Run

### Prerequisites
- C++ Compiler (GCC/Clang/MSVC) supporting C++17
- CMake (Version 3.10+)

### Build Steps
```bash
mkdir build
cd build
cmake ..
make
```

### Running the Application
```bash
./TravelPlanner
```
*The system automatically loads `cities.txt` and `routes.txt` asynchronously.*

### Running Tests
```bash
./run_tests
```

---

## 📂 Project Structure

```
├── main.cpp                # CLI Entry point (Command Invoker)
├── TravelSystem.hpp        # Facade class (Subject in Observer Pattern)
├── HistoryManager.hpp      # Observer Pattern (Tracks History)
├── Pathfinder.hpp          # Strategy Pattern (Dijkstra, A*, BFS)
├── PathfinderFactory.hpp   # Factory Pattern
├── PathfinderDecorators.hpp# Decorator Pattern (Benchmarking)
├── Commands.hpp            # Command Pattern (UI Actions)
├── Graph.hpp               # Generic Graph Template
├── Models.hpp              # Domain Models (City, Route, CO2 Logic)
├── Logger.hpp              # Thread-safe Singleton Logger
├── Exceptions.hpp          # Custom Exception Classes
├── tests.cpp               # Unit Test Suite
├── cities.txt              # Geospatial Data (Lat/Lon)
├── routes.txt              # Edge Data (Distance, Mode)
└── CMakeLists.txt          # Build Configuration
```

## 📝 Sample Data Format

**cities.txt**
```text
Delhi 28.7041 77.1025
Mumbai 19.0760 72.8777
...
```

**routes.txt**
```text
Delhi Mumbai 1400 120 Flight
Delhi Agra 220 180 Car
...
```

---
*Designed & Developed for High-Performance Computing Applications*
- Error handling and input validation

---

##  Project Structure

```
travel_planner/
│
├── main.cpp              # Main program entry
├── graph.hpp             # Graph class
├── dijkstra.hpp          # Dijkstra’s algorithm
├── bfs_dfs.hpp           # BFS and DFS logic
├── sample_data.txt       # Input file with city routes
└── README.md             # Project documentation
```

---

##  Input File Format: `sample_data.txt`

Each line represents a **route between two cities** with the **distance**.

```
# Format: City1 City2 Distance
Delhi Mumbai 1400
Delhi Agra 220
Agra Bhopal 500
Mumbai Bhopal 800
Bhopal Chennai 1200
Chennai Bangalore 350
Bangalore Hyderabad 570
Delhi Jaipur 270
Jaipur Udaipur 400
Udaipur Ahmedabad 260
Ahmedabad Mumbai 530
```

- File should not contain duplicate or cyclic data unless intentional.
- Lines beginning with `#` or blank lines are ignored.

---

##  Build & Run Instructions

###  Prerequisites
- A C++ compiler supporting C++11 or higher (e.g., `g++`)
- Linux/Mac/WSL/Windows (via MinGW)

###  Compile

```bash
g++ main.cpp -o travel_planner
```

###  Run

```bash
./travel_planner
```

Make sure `sample_data.txt` is in the **same directory** as the executable.

---

## Sample Output

```
Enter source city: delhi

--- BFS Traversal ---
Delhi Mumbai Agra Jaipur Bhopal Ahmedabad Chennai Udaipur Bangalore Hyderabad

--- DFS Traversal ---
Delhi Mumbai Bhopal Chennai Bangalore Hyderabad Agra Jaipur Udaipur Ahmedabad

--- Dijkstra's Shortest Paths ---
Distance from Delhi to Delhi: 0
Distance from Delhi to Mumbai: 1400
Distance from Delhi to Agra: 220
Distance from Delhi to Bhopal: 720
Distance from Delhi to Chennai: 1920
Distance from Delhi to Bangalore: 2270
Distance from Delhi to Hyderabad: 2840
Distance from Delhi to Jaipur: 270
Distance from Delhi to Udaipur: 670
Distance from Delhi to Ahmedabad: 930
```

---

## 🚀 Extensions & Ideas

You can build on top of this project to add:

| Feature                        | Description |
|-------------------------------|-------------|
| 🔁 **Path Reconstruction**     | Show actual path, not just distance |
| 📍 **Multiple Destinations**   | Allow multiple city queries in one run |
| 💸 **Constraints Support**     | Filter by cost, budget, stopovers |
| 🧭 **A\* Algorithm**           | Use heuristics to improve performance |
| 🌐 **Web API Integration**     | Load real-world data via Google Maps or OpenStreetMap |
| 🖼️ **Visualization**          | Use SFML or Graphviz for route drawing |
| 📦 **Save/Load State**         | Let users save/load their trip plans |

---

