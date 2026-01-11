# Black Hole Orbit Simulator

A numerical simulator for test particle orbits around Schwarzschild black holes, featuring real-time visualization and nonlinear dynamics analysis.

## Overview

This project simulates geodesic motion in Schwarzschild spacetime using the effective potential formalism. It provides interactive visualizations of orbital trajectories, phase space portraits, and bifurcation analysis of circular orbit stability.

## Features

- **Orbit Simulation**: Numerical integration of geodesic equations using DOP853 (8th order Dormand-Prince)
- **Orbit Classification**: Automatic detection of bound, unbound, and plunge trajectories
- **Phase Space Visualization**: Radial (r, ṙ) and angular (φ, φ̇) phase portraits
- **Effective Potential**: Interactive plot with energy level visualization
- **Bifurcation Analysis**: Stability analysis of circular orbits with eigenvalue classification
- **Responsive UI**: Full-screen support with auto-scaling plots

## Physics Background

### Effective Potential

For a test particle with angular momentum L orbiting a Schwarzschild black hole of mass M:
```
V_eff(r) = -M/r + L²/(2r²) - ML²/r³
```

The relativistic correction term (-ML²/r³) creates a potential barrier absent in Newtonian gravity, enabling plunge orbits.

### Orbit Types

| Type | Condition | Behavior |
|------|-----------|----------|
| **Bound** | V_min < E < 0 | Oscillates between periastron and apoastron |
| **Unbound** | 0 < E < V_max | Deflects and escapes to infinity |
| **Plunge** | E > V_max | Falls into the black hole |

### Fixed Points (Circular Orbits)

Circular orbits occur where dV_eff/dr = 0:

- **Stable (center)**: r > 6M — imaginary eigenvalues, bounded oscillations
- **Unstable (saddle)**: 3M < r < 6M — real eigenvalues, separatrix
- **ISCO**: r = 6M, L = 2√3 M — fold bifurcation point

## Installation

### Prerequisites

- C++23 compiler (clang 16+ or gcc 13+)
- CMake 3.20+
- Node.js 18+

### Backend
```bash
cd backend
mkdir build && cd build
cmake ..
make
./orbits
```

Server runs on `http://localhost:8080`

### Frontend
```bash
cd frontend
npm install
npm run dev
```

App runs on `http://localhost:5173`

## Usage

### Parameters

| Parameter | Symbol | Description | Range |
|-----------|--------|-------------|-------|
| M | Mass | Black hole mass (geometric units) | > 0 |
| L | Angular Momentum | Specific angular momentum | > 0 |
| e | Energy Parameter | e² = 1 + 2E (E = specific energy) | 0 - 2 |
| r₀ | Initial Radius | Starting radial coordinate | > 2M |

### Example Configurations

**Stable Bound Orbit:**
```
M = 1.0, L = 4.6, e = 0.98, r₀ = 45.0
```

**ISCO (Marginally Stable):**
```
M = 1.0, L = 3.464, e = 0.9428, r₀ = 6.0
```

**Plunge Orbit:**
```
M = 1.0, L = 3.0, e = 0.99, r₀ = 10.0
```

## API Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/health` | GET | Server status |
| `/simulate` | POST | Run orbit simulation |
| `/potential` | POST | Compute effective potential curve |
| `/extrema` | POST | Find potential extrema |
| `/classify` | POST | Classify orbit type |
| `/bifurcation` | POST | Generate bifurcation diagram |

### Example Request
```bash
curl -X POST http://localhost:8080/simulate \
  -H "Content-Type: application/json" \
  -d '{"M": 1.0, "L": 4.6, "e": 0.98, "r0": 45.0}'
```

## Project Structure
```
BlackHoleOrbitsCPP/
├── backend/
│   ├── include/
│   │   ├── solver.hpp      # BlackHole class definition
│   │   └── dop853.hpp      # ODE integrator
│   ├── src/
│   │   ├── solver.cpp      # Physics implementation
│   │   └── main.cpp        # HTTP server & endpoints
│   └── CMakeLists.txt
├── frontend/
│   ├── src/
│   │   ├── App.jsx
│   │   ├── api.js
│   │   └── components/
│   │       ├── Controls.jsx
│   │       ├── OrbitPlot.jsx
│   │       ├── PhasePlot.jsx
│   │       ├── PotentialPlot.jsx
│   │       └── BifurcationPlot.jsx
│   └── package.json
└── README.md
```

## Tech Stack

**Backend:**
- C++23
- cpp-httplib (HTTP server)
- nlohmann/json (JSON parsing)
- Custom DOP853 integrator

**Frontend:**
- React 18
- Plotly.js (visualization)
- Vite (build tool)

## Theory References

1. Misner, Thorne, Wheeler — *Gravitation* (1973), Chapter 25
2. Chandrasekhar — *The Mathematical Theory of Black Holes* (1983)
3. Strogatz — *Nonlinear Dynamics and Chaos* (2015), Chapters 2, 8

## License
