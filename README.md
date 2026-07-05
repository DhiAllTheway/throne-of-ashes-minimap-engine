# Throne of Ashes – Minimap & Collision Engine

A standalone SDL2 module implementing a real-time minimap system and pixel-perfect collision detection for **Throne of Ashes**, a 2D action-adventure game.

This project demonstrates rendering techniques, image-based collision detection, coordinate scaling, and modular game programming in C.

---

## Features

- Real-time minimap rendering
- Scaled player position tracking
- Pixel-perfect collision detection using a color mask
- Interactive collision zones
- Visual collision feedback
- Modular SDL2 implementation
- Custom fonts and game assets support

---

## Technical Overview

The engine is composed of three main parts:

### Minimap System

- Displays a scaled version of the game map.
- Updates the player's marker in real time.
- Converts world coordinates into minimap coordinates.

### Collision Engine

Collision is performed using a dedicated mask image.

Each pixel color represents a different type of area:

- Walkable terrain
- Solid obstacles
- Interactive zones

Instead of relying on bounding boxes, the engine reads pixel colors directly from the collision mask, allowing precise movement restrictions.

### Rendering

The module uses SDL2 for:

- Texture loading
- Rendering
- Image processing
- Font rendering (SDL_ttf)

---

## Project Structure

```
.
├── main.c
├── minmap.c
├── minmap.h
├── makefile
├── map.png
├── mask.png
├── minmap.png
├── perso.png
├── persoMinmap.png
├── Minecraft.ttf
├── 28 Days Later.ttf
└── tic/
```

---

## Technologies

- C
- SDL2
- SDL_image
- SDL_ttf

---

## Build

Compile using:

```bash
make
```

Run:

```bash
./prog
```

---

## Skills Demonstrated

- C Programming
- SDL2 Development
- Modular Software Design
- Real-Time Rendering
- Pixel-Based Collision Detection
- Coordinate Transformations
- Game Engine Programming

---

## About Throne of Ashes

This module was developed for **Throne of Ashes**, a personal 2D game project.

The story follows **Isaiah**, the prince of a once-powerful futuristic African kingdom. After witnessing the massacre of his family and the destruction of his homeland, he embarks on a journey of vengeance while uncovering the forces responsible for the kingdom's fall.

This repository contains the minimap and collision engine developed for that project.

---

## Author

**Dhia Dridi**

Computer Science Student

GitHub: https://github.com/DhiAllTheway
