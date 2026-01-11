/**
 * @file solver.hpp
 * @brief Schwarzschild metric simulation along with OrbitType for external use
 * in Kerr calculations
 *
 * References:
 *      [1] Hartle, J.B., "Gravity: An Introduction to Einstein's General
 *          Relativity", Chapter 9
 *      [2] Misner, Thorne, Wheeler, "Gravitation", §25.5
 */

#pragma once

#include "dop853.hpp"
#include <array>
#include <vector>
#include <optional>
#include <expected>
#include <string>
#include <cmath>

// -----------------------------------------------------------------------------
// Orbit Classification
// -----------------------------------------------------------------------------

enum class OrbitType {
    BOUND,
    UNBOUND,
    PLUNGE
};

// -----------------------------------------------------------------------------
// Schwarzschild Solver
// -----------------------------------------------------------------------------

class BlackHole {
public:

    // -------------------------------------------------------------------------
    // Structs and State
    // -------------------------------------------------------------------------
    using state_type = std::array<double, 4>;  // [r, phi, dr/dτ, dφ/dτ]

    /// Input parameters
    struct Params {
        double M = 1.0;
        double L = 4.6;
        double e = 0.98;
        double r0 = 45.0;
    };

    /// Trajectory data
    struct Trajectory {
        std::vector<double> t;
        std::vector<state_type> y;
        bool success;
    };

    /// Potential curve data 
    struct Potential {
        std::vector<double> r;
        std::vector<double> V_eff;
    };

    /// Extrema for effective potential
    struct Extrema {
        std::optional<double> r_min;
        double V_min;
        std::optional<double> r_max;
        double V_max;
    };

    /// Single perihleion data
    struct Perihelion {
        size_t index;
        double tau;
        double r;
        double phi;
    };

    /// Osculating elements for bounded orbits for keplerian calculation
    struct OsculatingElements {
        double a;
        double e_orbital;
    };

    /// Precession data for bounded orbits
    struct PrecessionResult {
        double measured_per_orbit_rad;
        double measured_per_orbit_deg;
        double theoretical_per_orbit_rad;
        double theoretical_per_orbit_deg;
        int n_orbits;
        double a_mean;
        double e_mean;
        std::vector<Perihelion> perihelia;
    };

    /// Keplerian orbit with GR precession 
    struct KeplerianResult {
        std::vector<double> r;
        std::vector<double> phi;
        std::vector<double> x;
        std::vector<double> y;
        double precession_per_orbit;
        double a;
        double ecc;
    };

    /// Main simulation result
    struct SimulationResult {
        Trajectory trajectory;
        OrbitType orbit_type;
        OsculatingElements elements;
        std::optional<PrecessionResult> precession;
        std::optional<KeplerianResult> keplerian;
    };

    // -----------------------------------------------------------------------------
    // Constructor and Initialization
    // -----------------------------------------------------------------------------
    BlackHole() = default;

    /// Initializer
    void initialize(const Params& params);

    /// Orbit classification
    OrbitType classify_orbit() const;

    // -----------------------------------------------------------------------------
    // Effective Potential
    // -----------------------------------------------------------------------------
    
    /**
     * @brief Compute effective potential curve from set of radial points
     * 
     * @param r_start Starting radial sample point
     * @param r_end Ending radial sample point
     * @param n_points Number of samples
     */
    Potential compute_effective_potential_curve(double r_start, double r_end, int n_points) const;
    
    /// Extrema for effective potential
    Extrema compute_extrema() const;

    // -----------------------------------------------------------------------------
    // Trajectory Calculations
    // -----------------------------------------------------------------------------
    
    /// GR trajectory integration
    std::expected<Trajectory, std::string> run() const;

    /**
     * @brief Keplieran trajectory calculation with GR precession
     * 
     * @param n_orbits Number of orbits 
     * @param points_per_orbit Number of points per orbit to compute
     */
    KeplerianResult keplerian_with_gr_precession(
        int n_orbits = 10,int points_per_orbit = 200
    ) const;

    /// Main run function 
    SimulationResult simulate();

    // -----------------------------------------------------------------------------
    // Keplerian Calculations
    // -----------------------------------------------------------------------------
    
    /// Periehlia finder
    std::vector<Perihelion> find_perihelia(const Trajectory& traj) const;

    /// Computes a (semi-major axis) and e_orbital (eccentricity)
    OsculatingElements compute_osculating_elements(const Trajectory& traj) const;

    /// Computes precession of given bounded orbit
    std::optional<PrecessionResult> compute_precession(const Trajectory& traj) const;

    /// Einstein's weak-field approximation found in Hartle
    double theoretical_precession_per_orbit(double a, double ecc) const;
    
    // -----------------------------------------------------------------------------
    // Getters
    // -----------------------------------------------------------------------------

    const Params& params() const { return params_; }

    bool is_initialized() const { return initialized_; }

    double horizon_radius() const { return 2.0 * params_.M; }

    // -----------------------------------------------------------------------------
    // Energy Conversions
    // -----------------------------------------------------------------------------

    static double e_to_E_total(double e) { return (e * e - 1.0) / 2.0; }
    
    static double E_total_to_e(double E_total) { return std::sqrt(2.0 * E_total + 1.0); }

private:
    // -----------------------------------------------------------------------------
    // Internal Methods
    // -----------------------------------------------------------------------------

    /// Computes initial state vector y0_
    void compute_initial_conditions();

    /// Computes tf_
    double compute_final_time() const;

    /// Estimates orbital periods for tf_ computation for bounded orbits
    double estimate_orbital_period() const;

    /// Compute effective potential at one radial point
    double compute_effective_potential(double r) const;

    /// Computes dV_eff/dr at one radial point
    double compute_effective_potential_derivative(double r) const;

    /// Geodesic equations for Schwarzschild metric
    void equations(double t, const state_type& y, state_type& dydt) const;

    // -----------------------------------------------------------------------------
    // Member Variables
    // -----------------------------------------------------------------------------

    Params params_;

    state_type y0_;

    double tf_;

    bool initialized_ = false;
};