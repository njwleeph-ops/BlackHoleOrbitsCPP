#pragma once

/**
 * @file nonlinear.hpp
 * @brief Nonlinear Dynamics Analysis for Black Hole Orbits
 *
 * - Phase portraits in (r, dr/dτ) space
 * - Bifurcation diagram (circular orbit stability vs L)
 * - Monte Carlo stability basin mapping
 *
 * References:
 *   [1] Hartle, "Gravity", Chapter 9 (effective potential analysis)
 *   [2] Chandrasekhar, "Mathematical Theory of Black Holes", Chapter 3
 *   [3] Strogatz, "Nonlinear Dynamics and Chaos", Chapters 3, 6, and 8
 */

#include <vector>
#include <random>
#include <tuple>

namespace nonlinear {
    // -----------------------------------------------------------------------------
    // Data Structures
    // -----------------------------------------------------------------------------

    /// Phase Trajectory for single energy level
    struct PhaseTrajectory {
        double e;       // Energy per unit rest mass
        std::vector<double> r;
        std::vector<double> phi;
        std::vector<double> dr;
        std::vector<double> dphi;
    };

    /// Phase portrait data
    struct PhasePortraitData {
        std::vector<double> r;
        std::vector<double> V_eff;
        std::vector<PhaseTrajectory> trajectories;
    };

    /// Single circular orbit
    struct CircularOrbit {
        double L;
        double r;
        double E;
        bool stable;
    };

    /// Bifurcation diagram data
    struct BifurcationData {
        std::vector<CircularOrbit> stable;
        std::vector<CircularOrbit> unstable;
        double L_isco;
        double r_isco;
    };

    /// Point classification for stability basin
    enum class BasinOutcome {
        BOUND,
        UNBOUND,
        PLUNGE,
        FORBIDDEN
    };

    /// Single sample point in 3D basin
    struct BasinPoint3D {
        double r0;
        double L;
        double e;
        BasinOutcome outcome;
    };

    /// Basin stats
    struct BasinStats {
        int bound_count;
        int unbound_count;
        int plunge_count;
        int forbidden_count;
        double bound_fraction;
        double unbound_fraction;
        double plunge_fraction;
        double forbidden_fraction;
    };

    /// Stability basin data (3D)
    struct StabilityBasin3D {
        int n_r0, n_L, n_e;     // Grid dimensions

        // Grid coordinates
        std::vector<double> r0_grid;
        std::vector<double> L_grid;
        std::vector<double> e_grid;

        // Classifications
        std::vector<int> classification;

        // For frontend ease
        std::vector<BasinPoint3D> bound;
        std::vector<BasinPoint3D> unbound;
        std::vector<BasinPoint3D> plunge;
        std::vector<BasinPoint3D> forbidden;

        BasinStats stats;

        // Ranges
        double r0_min, r0_max;
        double L_min, L_max;
        double e_min, e_max;
    };


    // -----------------------------------------------------------------------------
    // Analysis Functions
    // -----------------------------------------------------------------------------

    /**
     * @brief Generate phase portrait data
     * 
     * @param M Black Hole mass
     * @param L Angular momentum per unit rest mass
     * @param e_values Energy per unit rest mass values to plot
     * @param r_points Number of points for potential curve
     */
    PhasePortraitData phase_portrait_data(
        double M = 1.0,
        double L = 4.6,
        const std::vector<double>& e_values = {0.96, 0.97, 0.98, 0.99, 1.0, 1.02, 1.05, 1.1},
        int r_points = 500
    );

    /**
     * @brief Generate bifucration diagram data
     * 
     * @param M Black Hole mass
     * @param L_min Minimum angular momentum per unit rest mass
     * @param L_max Maximum angular momentum per unit rest mass
     * @param n_points Number of L values to sample
     */
    BifurcationData bifurcation_diagram_data (
        double M = 1.0,
        double L_min = 3.5,
        double L_max = 7.0,
        int n_points = 200
    );

    /**
     * @brief 3D Stability basin mapping
     * 
     * @param M Black Hole mass
     * @param n_r0 r0 grid dimension
     * @param n_L L grid dimension
     * @param n_e e grid dimension
     * @param r0_range r0 range values
     * @param L_range L range values
     * @param e_range e range values
     */
    StabilityBasin3D stability_basin_3d(
        double M = 1.0,
        int n_r0 = 40,
        int n_L = 40,
        int n_e = 40,
        std::pair<double, double> r0_range = {6.0, 50.0},
        std::pair<double, double> L_range = {3.5, 7.0},
        std::pair<double, double> e_range = {0.92, 1.2}
    );

    /**
     * @brief Classify a single point in parameter space
     * 
     * @param r0 Initial radial position
     * @param L Angular momentum per unit rest mass
     * @param e Energy per unit rest mass
     * @param M Black Hole mass
     */
    BasinOutcome classify_point(
        double r0, double L, double e, double M
    );

    



}