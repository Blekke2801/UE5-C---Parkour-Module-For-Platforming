# UE5 C++ Parkour Module For Platforming
A high-performance, modular movement system developed entirely in C++ for Unreal Engine 5. This module is designed to provide fluid, physics-based parkour mechanics for 3D platformers while maintaining a clean and scalable architecture.


## Key Features
The core logic is encapsulated within the UParkourComponent, an Actor Component that extends the base Character capabilities without bloating the main class.


**Dynamic Wall Running**: Implements real-time surface detection and adaptive gravity scaling. The character automatically orients its rotation based on the wall normal to ensure smooth transitions.


**Contextual Vaulting**: Utilizes a Dual Line Tracing system (head and leg height) to dynamically detect obstacle dimensions and execute vaulting maneuvers.


**Advanced Dash System**: Features directional dashing with collision detection to prevent clipping, including a "stun" mechanic when impacting walls directly.


**Physics-Based Wall Jumping**: Calculates directional force based on surface normals and impact velocity for precise platforming.


## Technical Highlights

**Vector Mathematics**: Extensively uses FVector::CrossProduct and DotProduct to calculate movement directions along surfaces.

**Memory Safety**: Implements TOptional<FHitResult> for wall scanning to ensure robust handling of collision data and prevent null pointer exceptions.

**Performance Optimization**: Efficiently manages FTimerHandle within the TickComponent to prevent overhead and ensure stable frame rates during complex movement transitions.

**Expandable Ability System**: Pre-configured for progressive unlocks (e.g., bMagneticGloves) through in-game world interactions.


## Project Structure

**UParkourComponent**: The engine of the system, handling physics, traces, and state management.


**APlatformCharacter**: An extended Character class utilizing the Enhanced Input System to interface with the parkour module.

## Roadmap / Ongoing Development
**[x] Core C++ Logic**: WallRun, Dash, Vault.

**[ ] Interaction Totem**: A C++ Actor class to dynamically unlock player abilities.

**[ ] Ledge Climbing**: Advanced climbing system for vertical exploration.

**[ ] Tutorial Map**: A dedicated test environment to showcase physics and movement feel.
