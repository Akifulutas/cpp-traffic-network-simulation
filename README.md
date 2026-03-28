# 🚦 C++ Urban Traffic Network Simulation

A highly modular, object-oriented traffic network simulator developed in modern C++ (C++14/17). This project was built as part of the Computer Engineering coursework at **RWTH Aachen University**. It simulates complex urban traffic dynamics, vehicle routing algorithms, fuel consumption, and interactive pathfinding across a network of roads and intersections.

## 🚀 Key Technical Highlights

Unlike basic university assignments, this project implements advanced software engineering patterns and modern C++ memory management techniques:

* **Advanced Memory Management:** Heavy utilization of Smart Pointers (`std::unique_ptr`, `std::shared_ptr`). Successfully eliminated cyclic reference memory leaks between Intersections (`Kreuzung`) and Roads (`Weg`) by implementing `std::weak_ptr`.
* **Custom Deferred-Update Data Structure (Command Pattern):** Developed a thread-safe-like deferred list (`vertagt::VListe`) using templates. Iterating over active vehicles while simultaneously adding/removing them is handled via queued operations (`VPushBack`, `VErase`) that execute only after the simulation step completes.
* **Strategy Design Pattern:** Vehicle behavior is decoupled using a behavior interface (`Verhalten`). Vehicles seamlessly switch between `Fahren` (Driving) and `Parken` (Parking) states dynamically at runtime.
* **Exception-Driven Flow Control:** Core simulation events (e.g., a vehicle reaching the end of a road) are handled via custom C++ exceptions (`Streckenende`, `Losfahren`). Catching these exceptions triggers intersection logic, refueling, and dynamic re-routing.
* **TCP Socket GUI Integration:** Uses `boost::asio` for real-time TCP socket communication, sending live simulation coordinates to an external Java-based graphical frontend.

## 📂 Architecture Overview

The simulation domain is divided into distinct real-world entities:

* **`Simulationsobjekt` (Base):** Abstract base class handling global time tracking and unique ID generation.
* **`Fahrzeug` (Vehicles):** Polymorphic base class for `PKW` (Cars, with fuel logic) and `Fahrrad` (Bicycles, with distance-based speed degradation).
* **`Weg` (Roads):** Manages a deferred list of vehicles, speed limits, and distance calculations.
* **`Kreuzung` (Intersections):** Acts as network nodes. Connects multiple `Weg` objects, provides refueling stations, and handles random routing decisions when vehicles arrive.

## 🛠️ Technologies & Libraries

* **Language:** Modern C++ (C++14/17 standard)
* **Libraries:** STL (Vectors, Lists, Maps), `<memory>`, `<random>`, `<exception>`
* **Networking:** Boost.Asio (`boost::asio::ip::tcp`)
* **Concepts:** Object-Oriented Programming, Polymorphism, Design Patterns (Strategy, Command), RAII

## ⚙️ How to Build and Run

To compile the simulation engine via terminal:

1. **Clone the repository:**
   git clone https://github.com/Akifulutas/cpp-traffic-network-simulation.git
   cd cpp-traffic-network-simulation
2.   Compile the source code:
(Ensure you have g++ and Boost libraries installed)
3. Run the simulation:
./traffic_sim
