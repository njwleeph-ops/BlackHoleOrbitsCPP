/**
 * @file kerr.hpp
 * @brief Full 3D Kerr geodesic solver
 * 
 * References:
 *   [1] Carter, B., "Global Structure of the Kerr Family" (1968)
 *   [2] Bardeen, Press, Teukolsky, "Rotating Black Holes" (1972)
 *   [3] Chandrasekhar, "Mathematical Theory of Black Holes", Chapter 7
 *   [4] Misner, Thorne, Wheeler, "Gravitation", Chapter 33
 */

#pragma once

#include <array>
#include <vector>
#include <expected>
#include <string>
#include <cmath>

#include "dop853.hpp"

class Kerr {
public:
    // ----------------------------------------------------------------------------
    // Kerr-Specific Types
    // ----------------------------------------------------------------------------

    /// 6D state vector: [r, θ, φ, dr/dτ, dθ/dτ, dφ/dτ]
    using state_type = std::array<double, 6>;

    /// 3D trajectory data
    struct Trajectory {
        std::vector<double> t;        // Proper time
        std::vector<state_type> y;
        std::vector<double> x;
        std::vector<double> y_coord;
        std::vector<double> z;

        bool success;
    };

    /// Simulation params
    struct Params {
        double M = 1.0;
        double a = 0.5;         // Spin parameter, must be within [0, M]
        double e = 0.95;        
        double L = 3.0;
        double Q = 1.0;         // Carter constant, must be positive
        double r0 = 10.0;
        double theta0 = M_PI / 2;
    };

    /// Simulation output
    struct SimulationResult {
        Trajectory trajectory;
        int orbit_type;
        double r_min;
        double r_max;
        double theta_min;
        double theta_max;
    };

    Kerr() = default;

    // ------------------------------------------------------------------------
    // Core Interface
    // ------------------------------------------------------------------------

    /**
     * @brief Initialize solver
     * 
     * @param params Physical parameters
     * @throws std::runtime_error if a >= M (naked singularity)
     * @throws std::runtime_error if r0 <= r_horizon
     * @throws std::runtime_error if initial conditions violate constraints
     */
    void initialize(const Params& params);

    /// Run geodesic integration
    std::expected<Trajectory, std::string> run() const;

    /**
     * @brief Full simulation with analysis
     * 
     * @return Sim results
     * @throws std::runtime_error if not initialized
     */
    SimulationResult simulate();

    // ------------------------------------------------------------------------
    // Kerr Metric Functions
    // ------------------------------------------------------------------------

    /// Metric function Σ = r² + a²cos²θ
    double sigma(double r, double theta) const;

    /// Metric function Δ = r² - 2Mr + a²
    double delta(double r) const;

    /// Event horizon radius r_+ = M + √(M² - a²)
    double horizon_outer() const;

    /// Event horizon radius r_- = M - √(M² - a²)
    double horizon_inner() const;

    /// Ergosphere radius r_ergo(θ) = M + √(M² - a²cos²θ)
    double ergosphere_radius(double theta) const;

    /// ISCO radius (equatorial, prograde)
    double isco_prograde() const;

    /// ISCO radius (equatorial, retrograde)
    double isco_retrograde() const;

    // ------------------------------------------------------------------------
    // Geodesic Potentials
    // ------------------------------------------------------------------------

    /**
     * @brief Radial potential R(r)
     *
     * R(r) = [E(r² + a²) - aL]² - Δ[r² + (L - aE)² + Q]
     *
     * Motion requires R(r) ≥ 0.
     * 
     * @param r Radial position 
     * @returns Potential at r
     */
    double R_potential(double r) const;

    /**
     * @brief Angular potential Θ(θ)
     *
     * Θ(θ) = Q - cos²θ[a²(1 - E²) + L²/sin²θ]
     *
     * Motion requires Θ(θ) ≥ 0.
     * 
     * @param theta Theta position
     * @returns Potential at θ
     */
    double Theta_potential(double theta) const;

    // ------------------------------------------------------------------------
    // Getters
    // ------------------------------------------------------------------------

    const Params& params() const { return params_; }
    bool is_initialized() const { return initialized_; }

private:
    // ------------------------------------------------------------------------
    // Internal Methods
    // ------------------------------------------------------------------------

    /// Compute initial state vector from params
    void compute_initial_conditions();

    /// Estimate integration time
    double compute_final_time() const;

    /// Full Kerr geodesic equations
    void equations(double t, const state_type& y, state_type& dydt) const;

    /// Convert Boyer-Lindquist to Cartesian coords
    void to_cartesian(
        double r, double theta, double phi,
        double& x, double& y, double& z
    ) const;

    // ------------------------------------------------------------------------
    // Member Data
    // ------------------------------------------------------------------------

    Params params_;
    state_type y0_;
    double tf_;
    bool initialized_ = false;
};
