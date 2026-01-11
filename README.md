# Black Hole Orbit Simulator

A C++ simulation of particle orbits around a Schwarzschild black hole with a React.js visualization frontend.

## Physics

Simulates geodesic motion in Schwarzschild spacetime using:
- Effective potential formalism
- DOP853 adaptive integrator (8th order Dormand-Prince)
- Orbit classification (bound, unbound, plunge)

## Project Structure
```
BlackHoleOrbitsCPP/
├── backend/
│   ├── include/
│   │   ├── dop853.hpp          # ODE integrator
│   │   ├── solver.hpp          # BlackHole class
│   │   ├── cpp-httplib/        # HTTP server library
│   │   └── json/               # nlohmann JSON library
│   ├── src/
│   │   ├── solver.cpp          # Physics implementation
│   │   └── main.cpp            # REST API server
│   ├── build/
│   └── CMakeLists.txt
└── frontend/
    ├── src/
    │   ├── App.jsx
    │   ├── api.js
    │   └── components/
    │       ├── Controls.jsx
    │       ├── OrbitPlot.jsx
    │       ├── PhasePlot.jsx
    │       └── PotentialPlot.jsx
    └── package.json
```

## Requirements

### Backend
- C++23 compatible compiler
- CMake 3.10+

### Frontend
- Node.js 18+
- npm

## Building

### Backend
```bash
cd backend
mkdir build && cd build
cmake ..
make
```

### Frontend
```bash
cd frontend
npm install
```

## Running

### Start Backend Server
```bash
cd backend/build
./orbits
# Server running on http://localhost:8080
```

### Start Frontend
```bash
cd frontend
npm run dev
# Running on http://localhost:5173
```

## API Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/health` | GET | Health check |
| `/simulate` | POST | Run orbit simulation |
| `/potential` | POST | Get effective potential curve |
| `/extrema` | POST | Get potential extrema |
| `/classify` | POST | Classify orbit type |

### Request Body
```json
{
  "M": 1.0,
  "L": 4.6,
  "e": 0.98,
  "r0": 45.0
}
```

| Parameter | Description | Default |
|-----------|-------------|---------|
| `M` | Black hole mass | 1.0 |
| `L` | Angular momentum | 4.6 |
| `e` | Eccentricity parameter | 0.98 |
| `r0` | Initial radius | 45.0 |

### Response
```json
{
  "success": true,
  "t": [0.0, 0.1, ...],
  "r": [45.0, 44.8, ...],
  "phi": [0.0, 0.02, ...],
  "dr": [-0.1, -0.12, ...],
  "dphi": [0.002, 0.003, ...],
  "numPoints": 1000
}
```

## Orbit Types

| Type | Description |
|------|-------------|
| BOUND | Stable orbit, particle remains bound |
| UNBOUND | Escape trajectory |
| PLUNGE | Falls into black hole (r < 2M) |

## Numerical Method

The DOP853 integrator features:
- 8th order accuracy
- Embedded 5th order error estimate
- Adaptive step size control
- FSAL (First Same As Last) optimization

## Dependencies

- [cpp-httplib](https://github.com/yhirose/cpp-httplib) - HTTP server
- [nlohmann/json](https://github.com/nlohmann/json) - JSON parsing
- [react-plotly.js](https://github.com/plotly/react-plotly.js) - Visualization

## License

MIT