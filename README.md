# Montecarlo
Montecarlo Integration  
This project implements a Monte Carlo integration algorithm in C++ to calculate definite integrals over N-dimensional hyperspheres and hyperrectangles. The software can use the **muParserX** library to parse mathematical functions at runtime.

## ⚙️ Configuration

Before compiling, you can configure the simulation parameters by modifying the macros defined in the main source file.

Open `src/main.cpp` and adjust the following `#define` values according to your needs:

```cpp
// Configuration examples in src/main.cpp

// Dimension of the space (e.g., 1 for line, 2 for plane, 3 for 3D space, etc.)
#define DIM 3 

// Radius of the integration hypersphere
#define RADIUS 10.0

// Sides of the hyperrectangle by modifying the values of the variablez
std::array<double, DIM>

// Number of random samples to generate (higher values increase precision)
#define NUM_POINTS 1000000

// If you want to plot the generated points to visualize the integration in 1D,2D or 3D
#define PLOT true
```
## 📝 How to Write the Function (muParserX)

Before compiling the program, enter the function to integrate in the function.txt file located in the root of the repository.  
Use standard mathematical notation such as:

* **Variables:** Use the variable names defined in your code (e.g., `x`, `y`, `z` or `x[0]`, `x[1]`).
* **Operators:** `+`, `-`, `*`, `/`, `^` (power).
* **Common Functions:** `sin()`, `cos()`, `tan()`, `exp()`, `log()`, `sqrt()`, `abs()`.
* **Constants:** `_pi`, `_e`.

**Example Input:**
```text
sin(x) * exp(y) + (z^2 / 2)
```
## 🚀 Build and Run
Ensure you have CMake, a C++ compiler, and muParserX installed.  
1. Navigate to the source directory:
  ```bash
  cd src
  ```
2. Create the build directory and enter it:
  ```bash
  mkdir build
  ```
3. Generate the build files:
  ```bash
  cmake ..
  ```
4. Compile the project:
  ```bash
  make
  ```
5. Run the executable:
  ```bash
  ./montecarlo_1
  ```
