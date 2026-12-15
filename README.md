# Cab Ride Fare Estimator with Surge Pricing

A console-based C++ project that estimates and compares fares for Mini, Sedan, and Pool cab rides.

## Features

- Three ride types: Mini, Sedan, and Pool
- Different base fares and per-kilometre rates
- 1.5x surge multiplier during peak hours
- 20% sharing discount for Pool rides
- Minimum fare for each ride type
- Input validation and exception handling
- Fare comparison table for the same trip
- Demonstrates inheritance and runtime polymorphism

## Fare Rules

| Ride | Base charge | Per km | Minimum fare |
|---|---:|---:|---:|
| Mini | Rs. 30 | Rs. 10 | Rs. 50 |
| Sedan | Rs. 50 | Rs. 15 | Rs. 80 |
| Pool | Rs. 20 | Rs. 8 | Rs. 30 |

Pool rides receive a 20% sharing discount. If the trip is during peak hours, a 1.5x surge multiplier is applied. The minimum fare is checked after the surge calculation.

## Requirements

- A C++ compiler (GCC, MinGW, or Clang)
- C++11 or later

## Compile and Run

### Windows (MinGW / GCC)

Compile:
```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o cab_fare_estimator.exe

### Windows (MinGW / GCC)

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o cab_fare_estimator.exe
.\cab_fare_estimator.exe
```

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o cab_fare_estimator
./cab_fare_estimator
```

## Sample Run

```text
============================================
       CAB RIDE FARE ESTIMATOR
          Surge Pricing System
============================================

Enter trip distance (in km): 10
Enter travel time (in minutes): 25
Is this a peak-hour trip? (1 = Yes, 0 = No): 1

--------------- FARE COMPARISON ---------------
Ride              Base Fare      Final Fare
-----------------------------------------------
Mini              Rs. 130.00      Rs. 195.00
Sedan             Rs. 200.00      Rs. 300.00
Pool              Rs. 80.00       Rs. 120.00
-----------------------------------------------
```

## OOP Concepts Used

| Concept | Where it is used |
|---|---|
| Inheritance | `MiniRide`, `SedanRide`, and `PoolRide` inherit from `Ride` |
| Virtual functions | `fare()`, `rideName()`, and `baseFare()` |
| Function overriding | Each derived class provides its own implementation |
| Constant members | `minimumFare` and `surgeMultiplier` |
| Constructors | Initialize trip and ride objects |
| Exception handling | `try`, `throw`, and `catch` |
| Runtime polymorphism | Base-class pointers call derived-class functions |

## Project Structure

```text
Cab-Ride-Fare-Estimator/
├── src/
│   └── main.cpp
├── .gitignore
└── README.md
```

## Author

## Author

Abhinav Gupta

B.Tech - Cyber Security
