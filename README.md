# 🧮 Polygon Collision Simulation (C++ / Raylib)

A real-time **polygon collision detection and animation system** built in **C++** using **Raylib**.  
This project demonstrates **convex polygon collisions** with **animation**, **dynamic scaling**, and **interactive control** (pause, resume, etc).

---

## 🎮 Overview

This program simulates multiple moving polygons that bounce within a window,  
detect collisions using the **Separating Axis Theorem (SAT)**,  
and trigger animations when collisions occur.

Each polygon:
- Moves and rotates independently  
- Detects overlaps with other polygons  
- Reacts to collisions with color and scaling animations  
- Bounces off window borders dynamically  

---

## ⚙️ Features

✅ **Convex Polygon Collision Detection (SAT)**  
✅ **Dynamic Animation System** — scale and rotation over time  
✅ **Randomized Shape Generation** (4–12 sides)  
✅ **Real-Time Raylib Rendering**  
✅ **Pause / Resume Control** (`SPACE` key)  
✅ **Object-Oriented Structure** — clean separation of logic (collision, animation, entity, application)

---

## 🧠 Core Logic

### 🟪 `collision.cpp`
Implements **Separating Axis Theorem** (SAT) to detect intersections between convex polygons:

```cpp
bool overlap(const Polygon& polygon1, const Polygon& polygon2);
bool is_separated(const Vector2* v1, int c1, const Vector2* v2, int c2, Vector2 axis);

