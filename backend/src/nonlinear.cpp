/**
 * Nonlinear Dynamics Analysis for Black Hole Orbits
 *
 * - Phase portraits in (r, dr/dτ) space
 * - Bifurcation diagram (circular orbit stability vs L)
 * - 3D parameter space visualization
 */

#include <cmath>
#include <algorithm>
#include <limits>
#include <iostream>

#include "nonlinear.hpp"
#include "solver.hpp"

namespace nonlinear {

    // -----------------------------------------------------------------------------
    // Point Classification
    // -----------------------------------------------------------------------------

    double compute_effective_potential_local(double M, double L, double r) {
        double r2 = r*r;
        double r3 = r2 * r;

        return -M / r + (L*L) / (2.0 * r2) - (M * L*L) / r3;
    }

    // -----------------------------------------------------------------------------
    // Point Classification
    // -----------------------------------------------------------------------------

    BasinOutcome classify_point(double r0, double L, double e, double M) {
        double E_total = (e*e - 1.0) / 2.0;
        double V_eff = compute_effective_potential_local(M, L, r0);

        if (E_total < V_eff) {
            return BasinOutcome::FORBIDDEN;
        }

        double V_max = std::numeric_limits<double>::lowest();

        double L2 = L*L;
        double disc = L2*L2 / (M*M) - 12.0 * L2;

        if (disc < 0) {
            std::vector<double> r_holder;
            double dr = (100.0 * M - 2.01 * M) / (199);
            for (int i = 0; i < 200; ++i) {
                double r = 2.01 * M + i * dr;
                double V = compute_effective_potential_local(M, L, r);
                V_max = std::max(V_max, V);
            }
        } else {
            double sqrt_disc = std::sqrt(disc);
            double r_max = (L2 / M - sqrt_disc) / 2.0;
            V_max = compute_effective_potential_local(M, L, r_max);
        }

        if (E_total < 0) {
            return BasinOutcome::BOUND;
        } else if (E_total > 0 && E_total < V_max) {
            return BasinOutcome::UNBOUND;
        } else if (E_total > V_max) {
            return BasinOutcome::PLUNGE;
        } else {
            return BasinOutcome::FORBIDDEN;
        }
    }

    // -----------------------------------------------------------------------------
    // Phase Portrait
    // -----------------------------------------------------------------------------

    PhasePortraitData phase_portrait_data(
        double M,
        double L,
        const std::vector<double>& e_values,
        int r_points)
    {
        PhasePortraitData data;

        double r_min = 2.01 * M;
        double r_max = 100.0 * M;
        double dr = (r_max - r_min) / (r_points - 1);

        for (int i = 0; i < r_points; ++i) {
            double r = r_min + i * dr;
            double V = compute_effective_potential_local(M, L, r);

            data.r.push_back(r);
            data.V_eff.push_back(V);
        }

        // Generate phase trajectories for each energy level
        for (double e : e_values) {
            PhaseTrajectory traj;
            traj.e = e;

            double E_total = (e*e - 1.0) / 2.0;

            // For each r, compute dr/dtau = +-sqrt(2(E_total - V_eff))
            for (int i = 0; i < r_points; ++i) {
                double r = data.r[i];
                double V = data.V_eff[i];
                double kinetic = 2.0 * (E_total - V);

                if (kinetic >= 0) {
                    double dr_mag = std::sqrt(kinetic);

                    traj.r.push_back(r);
                    traj.dr.push_back(dr_mag);
                    traj.r.push_back(r);
                    traj.dr.push_back(-dr_mag);
                }
            }

            data.trajectories.push_back(std::move(traj));
        }
    
        return data;
    }

    // -----------------------------------------------------------------------------
    // Bifurcation Diagram
    // -----------------------------------------------------------------------------

    BifurcationData bifurcation_diagram_data(
        double M,
        double L_min,
        double L_max,
        int n_points) 
    {
        BifurcationData data;

        // ISCO values
        double L_isco = 2.0 * std::sqrt(3.0) * M;
        double r_isco = 6.0 * M;

        data.L_isco = L_isco;
        data.r_isco = r_isco;

         double dL = (L_max - L_min) / (n_points - 1);

         for (int i = 0; i < n_points; ++i) {
            double L = L_min + i * dL;

            double L2 = L*L;
            double disc = L2 * L2 / (M*M) - 12.0 * L2;

            if (disc < 0) {
                continue;
            }

            double sqrt_disc = std::sqrt(disc);
            double r_unstable = (L2 / M - sqrt_disc) / 2.0;
            double r_stable = (L2 / M + sqrt_disc) / 2.0;

            if (r_unstable > 2.0 * M) {
                double E_unstable = compute_effective_potential_local(M, L, r_unstable);
                data.unstable.push_back({L, r_unstable, E_unstable, false});
            }

            if (r_stable > 2.0 * M) {
                double E_stable = compute_effective_potential_local(M, L, r_stable);
                data.stable.push_back({L, r_stable, E_stable, true});
            }
        }

        return data;
    }

    // -----------------------------------------------------------------------------
    // 3D Stability Basin 
    // -----------------------------------------------------------------------------

    StabilityBasin3D stability_basin_3d(
        double M,
        int n_r0,
        int n_L,
        int n_e,
        std::pair<double, double> r0_range,
        std::pair<double, double> L_range,
        std::pair<double, double> e_range) 
    {
        StabilityBasin3D data;
        data.n_r0 = n_r0;
        data.n_L = n_L;
        data.n_e = n_e;
        data.r0_min = r0_range.first;
        data.r0_max = r0_range.second;
        data.L_min = L_range.first;
        data.L_max = L_range.second;
        data.e_min = e_range.first;
        data.e_max = e_range.second;

        // Initialize stats
        data.stats = {0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0};

        // Build grid coordinates
        double dr0 = (r0_range.second - r0_range.first) / (n_r0 - 1);
        double dL = (L_range.second - L_range.first) / (n_L - 1);
        double de = (e_range.second - e_range.first) / (n_e - 1);

        data.r0_grid.reserve(n_r0);
        data.L_grid.reserve(n_L);
        data.e_grid.reserve(n_e);

        for (int i = 0; i < n_r0; ++i) {
            data.r0_grid.push_back(r0_range.first + i * dr0);
        }

        for (int i = 0; i < n_L; ++i) {
            data.L_grid.push_back(L_range.first + i * dL);
        }

        for (int i = 0; i < n_e; ++i) {
            data.e_grid.push_back(e_range.first + i * de);
        }

        // Allocate classification array
        int total_points = n_r0 * n_L * n_e;
        data.classification.resize(total_points);

        int est_per_type = total_points / 4;
        data.bound.reserve(est_per_type);
        data.unbound.reserve(est_per_type);
        data.plunge.reserve(est_per_type);
        data.forbidden.reserve(est_per_type);

        // Grid sampling
        for (int i = 0; i < n_r0; ++i) {
            double r0 = data.r0_grid[i];

            for (int j = 0; j < n_L; ++j) {
                double L = data.L_grid[j];

                for (int k = 0; k < n_e; ++k) {
                    double e = data.e_grid[k];

                    BasinOutcome outcome = classify_point(r0, L, e, M);

                    int idx = i * (n_L * n_e) + j * n_e + k;
                    data.classification[idx] = static_cast<int>(outcome);

                    // Store in separated arrays for scatter plot fallback
                    BasinPoint3D pt = {r0, L, e, outcome};

                    switch (outcome) {
                        case BasinOutcome::BOUND:
                            data.bound.push_back(pt);
                            data.stats.bound_count++;
                            break;
                        case BasinOutcome::UNBOUND:
                            data.unbound.push_back(pt);
                            data.stats.unbound_count++;
                            break;
                        case BasinOutcome::PLUNGE:
                            data.plunge.push_back(pt);
                            data.stats.plunge_count++;
                            break;
                        case BasinOutcome::FORBIDDEN:
                            data.forbidden.push_back(pt);
                            data.stats.forbidden_count++;
                            break;
                    }
                }
            }
        }

        // Compute fractions
        double total = static_cast<double>(total_points);
        data.stats.bound_fraction = data.stats.bound_count / total;
        data.stats.unbound_fraction = data.stats.unbound_count / total;
        data.stats.plunge_fraction = data.stats.plunge_count / total;
        data.stats.forbidden_fraction = data.stats.forbidden_count / total;

        return data;
    }
}