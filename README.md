SummitStream Media Platform
A high-performance C++ media management engine designed to handle polymorphic data streams, dynamic search filtering, and automated resource allocation for a tech conference environment.

🚀 Architectural Overview
The system is built on the principle of Program to an Interface, not an Implementation. By utilizing advanced C++ features, the platform decouples media storage from media playback and search logic, allowing for easy extensibility.

Core Design Patterns
Factory Method Pattern: Implemented PlayerFactory and SearchFactory to centralize object creation. This ensures that the View and SummitStream classes remain agnostic of specific derived types (e.g., VideoPlayer vs AudioPlayer), simplifying future maintenance.

Strategy Pattern: Encapsulated search algorithms within a polymorphic Search hierarchy. This allows the system to switch between Speaker-based, Keyword-based, or Hybrid filtering at runtime.

RAII (Resource Acquisition Is Initialization): Employed strict ownership models in the List<T> templates and the SummitStream manager to ensure that every new allocation has a guaranteed delete, resulting in zero memory leaks.

🛠️ Technical Implementation
1. Generic Programming (Templates)
Developed a custom, array-backed List<T> template. This required deep understanding of:

Template instantiation and the C++ inclusion model.

Overloading operators (+=, []) to provide a natural, STL-like interface.

Exception handling for robust bounds-checking.

2. Polymorphic Rendering
The system differentiates between AudioPlayer (text-only stream) and VideoPlayer (multi-modal stream with ASCII art). This demonstrates mastery of:

Virtual Destructors: Ensuring proper cleanup of derived objects through base class pointers.

Pure Virtual Functions: Defining strict interfaces for the rendering engine.

3. Advanced Filtering logic
The SK_Search class utilizes Multiple Inheritance and Virtual Base Classes to combine speaker and keyword filtering without the "Diamond Problem" of ambiguity.

📈 Performance & Memory Management
Valgrind Verified: The project has been manually profiled to ensure a "clean bill of health" regarding heap usage.

Pass-by-Reference: All heavy objects (like Talk and Search) are passed via const references to avoid unnecessary copy-constructor overhead and minimize stack frame bloat.

💻 How to Run
Prerequisites
G++ compiler (supporting C++11 or higher)

Build Instructions
make

Execution
./final

📂 Project Structure
Search/: Logic for filtering and querying the talk database.

Players/: Rendering logic for Audio and Video output.

Containers/: Custom memory-managed template lists.

SummitStream.cc: The primary controller/manager for the data lifecycle.