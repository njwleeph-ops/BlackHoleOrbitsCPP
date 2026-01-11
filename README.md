# Black Hole Orbit Simulator

Numerical integration of timelike geodesics in Schwarzschild and Kerr spacetimes. C++ backend with DOP853 integrator, React frontend with 3D visualization.

## Overview

Simulates test particle motion around non-rotating (Schwarzschild) and rotating (Kerr) black holes using the geodesic equations of general relativity. The Schwarzschild solver uses effective potential methods; the Kerr solver uses Hamiltonian mechanics with Boyer-Lindquist coordinates and the Carter constant.

## Building

Requirements: CMake 3.14+, C++17 compiler, Node.js 16+

```bash
mkdir build && cd build
cmake ..
make

cd ../frontend
npm install
npm run build
```

The server hosts both the API and the built frontend.

## Running

```bash
./blackhole_server --port 8080
```

Frontend at `http://localhost:8080`, API at `/api/*`.

## Physics

### Schwarzschild Geodesics

For a non-rotating black hole of mass M, the metric is:

```
ds² = -(1 - 2M/r)dt² + (1 - 2M/r)⁻¹dr² + r²dΩ²
```

Particle motion is characterized by conserved energy E and angular momentum L per unit mass. The effective potential:

```
V_eff(r) = (1 - 2M/r)(1 + L²/r²)
```

Bound orbits exist when E² < 1 and the particle oscillates between turning points where E² = V_eff(r).

### Kerr Geodesics

For a rotating black hole with spin parameter a (0 ≤ a < M), the metric in Boyer-Lindquist coordinates:

```
Σ = r² + a²cos²θ
Δ = r² - 2Mr + a²

ds² = -(1 - 2Mr/Σ)dt² - (4Mar sin²θ/Σ)dtdφ 
      + (Σ/Δ)dr² + Σdθ² + sin²θ(r² + a² + 2Ma²r sin²θ/Σ)dφ²
```

The equations separate due to the Carter constant Q, yielding potentials R(r) and Θ(θ):

```
R(r) = [E(r² + a²) - aL]² - Δ[r² + (L - aE)² + Q]
Θ(θ) = Q - cos²θ[a²(1 - E²) + L²/sin²θ]
```

The geodesic equations in Hamiltonian form:

```
Σ(dr/dτ) = ±√R
Σ(dθ/dτ) = ±√Θ
Σ(dφ/dτ) = (L/sin²θ - aE) + aP/Δ
Σ(dt/dτ) = E(r² + a²)²/Δ - 2aMrL/Δ - a²E sin²θ
```

where P = E(r² + a²) - aL.

Bound orbits require R(r) to have two positive roots above the outer horizon r₊ = M + √(M² - a²).

### Numerical Method

Integration uses DOP853, an 8th-order Dormand-Prince method with adaptive step size and dense output. Relative tolerance 1e-12, absolute tolerance 1e-14. The integrator terminates if the particle crosses the horizon or exceeds the outer boundary.

## API

### POST /api/simulate

Schwarzschild orbit integration.

```json
{
  "e": 0.5,
  "L": 4.2,
  "r0": 10.0,
  "phi0": 0.0,
  "tau_max": 1000.0
}
```

### POST /api/kerr/orbit

Kerr orbit integration.

```json
{
  "M": 1.0,
  "a": 0.5,
  "E": 0.97,
  "L": 4.0,
  "Q": 0.0,
  "r0": 15.0,
  "theta0": 1.5708,
  "tau_max": 1000.0
}
```

Response includes `{r, theta, phi, x, y, z, t}` arrays and orbit metadata (horizon radii, ISCO, turning points if applicable).

### POST /api/bifurcation

Compute bifurcation diagram data for Schwarzschild orbits.

### POST /api/parameter_space

3D parameter space exploration.

## Frontend

Four visualization tabs:

1. **Schwarzschild Orbit** - Single orbit with effective potential plot
2. **Bifurcation Diagram** - r_min/r_max vs eccentricity at fixed L
3. **Parameter Space** - 3D scatter of (e, L, r_peri) colored by orbit type
4. **Kerr Orbit** - 3D trajectory around rotating black hole

NOTE: Want to eventually find a way to perform nonlinear analysis on the now 3D Kerr system
      but have not figured it out yet lol.

Kerr tab includes presets for common orbit types:
- Eccentric Equatorial
- Zoom-Whirl
- Polar Orbit
- Retrograde
- Near-ISCO Plunge

## File Structure

```
├── include/
│   ├── solver.hpp      # Schwarzschild integrator
│   ├── kerr.hpp        # Kerr integrator  
│   ├── dop853.hpp      # Adaptive RK8 integrator
│   └── nonlinear.hpp   # Root finding utilities
├── src/
│   ├── main.cpp        # HTTP server, API routes
│   ├── solver.cpp      # Schwarzschild implementation
│   ├── kerr.cpp        # Kerr implementation
│   └── nonlinear.cpp   # Newton-Raphson, bisection
└── frontend/
    └── src/
        ├── App.jsx
        ├── api.js
        └── components/
```

## Parameter Selection

Finding valid Kerr parameters is nontrivial. Not all (E, L, Q) combinations yield bound orbits. Requirements:

1. E < 1 (bound orbit condition)
2. R(r) must have two roots r_peri < r_apo both above the horizon
3. Θ(θ) ≥ 0 in the range of motion
4. Initial r₀ should be between the turning points

The presets provide known-good combinations. For custom parameters, start from a preset and adjust incrementally.

General guidelines:
- Higher spin (a → M) allows orbits closer to the horizon
- Negative L gives retrograde orbits (larger ISCO)
- Q > 0 produces non-equatorial motion
- E closer to 1 gives wider orbits

## References

Chandrasekhar, S. (1983). *The Mathematical Theory of Black Holes*. Oxford University Press.

Hartle, J. B. (2003). *Gravity: An Introduction to Einstein's General Relativity*. Addison-Wesley.

Misner, C. W., Thorne, K. S., & Wheeler, J. A. (1973). *Gravitation*. W. H. Freeman.

Fuerst, S. V., & Wu, K. (2004). Radiation transfer of emission lines in curved space-time. *Astronomy & Astrophysics*, 424(2), 733-746.

Hairer, E., Nørsett, S. P., & Wanner, G. (1993). *Solving Ordinary Differential Equations I: Nonstiff Problems*. Springer.

## License

MIT