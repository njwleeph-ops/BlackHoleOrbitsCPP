/**
 * @file solver.cpp
 * @brief Physics for Black Orbit Simulator backend
 */

#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <iostream>

#include "solver.hpp"

// ---------------------------------------------------------------------------------
// Effective Potential
// ---------------------------------------------------------------------------------

double BlackHole::compute_effective_potential(double r) const
{
    double M = params_.M;
    double L = params_.L;
    double r2 = r * r;
    double r3 = r2 * r;

    return -M / r + (L*L) / (2.0 * r2) - (M * L*L) / r3;
}

double BlackHole::compute_effective_potential_derivative(double r) const
{
    double M = params_.M;
    double L = params_.L;
    double r2 = r * r;
    double r3 = r2 * r;
    double r4 = r3 * r;

    return M/r2 - (L*L) / r3 + (3.0 * M * L*L) / r4;
}

BlackHole::Potential BlackHole::compute_effective_potential_curve(
    double r_start, double r_end, int n_points) const
{
    Potential pot;
    pot.r.reserve(n_points);
    pot.V_eff.reserve(n_points);

    double dr = (r_end - r_start) / (n_points - 1);

    for (int i = 0; i < n_points; ++i) {
        double r = r_start + i * dr;
        pot.r.push_back(r);
        pot.V_eff.push_back(compute_effective_potential(r));
    }

    return pot;
}


// ---------------------------------------------------------------------------------
// Extrema Computation
// ---------------------------------------------------------------------------------

BlackHole::Extrema BlackHole::compute_extrema() const {
    double M = params_.M;
    double L = params_.L;

    Extrema ext;

    BlackHole::Potential potential = compute_effective_potential_curve(2.01 * M, 100.0, 500);

    double L2 = L*L;
    double disc = L2*L2 / (M*M) - 12.0 * L2;

    if (disc < 0) {
        ext.V_max = *std::max_element(potential.V_eff.begin(), potential.V_eff.end());
        ext.V_min = *std::min_element(potential.V_eff.begin(), potential.V_eff.end());
        std::cout << "Extrema don't exist must find explicitly: V_max = " << ext.V_max
                  << ", V_min = " << ext.V_min << "\n";
        return ext; // No extrema exist find raw points
    }

    double sqrt_disc = std::sqrt(disc);
    double r_inner = (L2 / M - sqrt_disc) / 2.0;
    double r_outer = (L2 / M + sqrt_disc) / 2.0;

    if (r_inner > 2.0 * M) {
        ext.r_max = r_inner;
        ext.V_max = compute_effective_potential(r_inner);
    }

    if (r_outer > 2.0 * M) {
        ext.r_min = r_outer;
        ext.V_min = compute_effective_potential(r_outer);
    }

    return ext;
}


// ---------------------------------------------------------------------------------
// Orbit Classification
// ---------------------------------------------------------------------------------

OrbitType BlackHole::classify_orbit() const {
    double E_total = e_to_E_total(params_.e);
    Extrema ext = compute_extrema();

    if (E_total < ext.V_min) {
        throw std::runtime_error("e too low orbit not possible E_total below V_min");
    }

    if (E_total < 0) {
        return OrbitType::BOUND;
    }

    if (!ext.r_max.has_value() || E_total > ext.V_max) {
        return OrbitType::PLUNGE;
    }

    return OrbitType::UNBOUND;
}


// ---------------------------------------------------------------------------------
// Initialization
// ---------------------------------------------------------------------------------

void BlackHole::initialize(const Params &params) {
    params_ = params;
    compute_initial_conditions();
    tf_ = compute_final_time();
    initialized_ = true;
}

void BlackHole::compute_initial_conditions() {
    double r0 = params_.r0;
    double phi0 = 0.0;
    double dphi0 = params_.L / (r0 * r0);

    double E_total = e_to_E_total(params_.e);
    double V_eff = compute_effective_potential(r0);
    double dr2 = 2.0 * (E_total - V_eff);

    if (dr2 < 0) {
        throw std::runtime_error("Orbit not physically possible");
    }

    double dr0 = -std::sqrt(dr2);
    y0_ = {r0, phi0, dr0, dphi0};
}

double BlackHole::estimate_orbital_period() const {
    Extrema ext = compute_extrema();

    if (!ext.r_min.has_value() || !ext.r_max.has_value()) {
        return 1000.0 * params_.M;
    }

    double E_total = e_to_E_total(params_.e);

    double a = -params_.M / (2.0 * E_total);

    return 2.0 * M_PI * std::sqrt(a * a * a / params_.M);
}

double BlackHole::compute_final_time() const {
    OrbitType type = classify_orbit();

    switch (type) {
    case OrbitType::BOUND:
        return 10.0 * estimate_orbital_period();
    case OrbitType::UNBOUND:
        return 1500.0 * params_.M;
    case OrbitType::PLUNGE:
        return 500.0 * params_.M;
    default:
        return 1000.0 * params_.M;
    }
}


// ---------------------------------------------------------------------------------
// Geodesic Equations
// ---------------------------------------------------------------------------------

void BlackHole::equations(double t, const state_type &y, state_type &dydt) const {
    double r = y[0];
    double phi = y[1];
    double dr = y[2];
    double dphi = y[3];

    double M = params_.M;
    double L = params_.L;
    double rs = 2.0 * M;

    if (r <= rs * 1.01) {
        dydt = {0.0, 0.0, 0.0, 0.0};
        return;
    }

    double r2 = r * r;
    double r3 = r2 * r;
    double r4 = r3 * r;
    double L2 = L*L;

    double ddr = -M / r2 + L2 / r3 - 3.0 * M * L2 / r4;
    double ddphi = -2.0 * dr * dphi / r;

    dydt = {dr, dphi, ddr, ddphi};
}


// ---------------------------------------------------------------------------------
// Run Integration
// ---------------------------------------------------------------------------------

std::expected<BlackHole::Trajectory, std::string> BlackHole::run() const {
    if (!initialized_) {
        return std::unexpected("Call initialized() first");
    }

    ode::DOP853<4>::Options opts;
    opts.atol = 1e-12;
    opts.rtol = 1e-10;

    ode::DOP853<4> integrator(
        [this](double t, const state_type &y, state_type &dydt) {
            this->equations(t, y, dydt);
        },
        opts);

    auto result = integrator.integrate(y0_, 0.0, tf_);

    return Trajectory{
        std::move(result->t),
        std::move(result->y),
        true,
    };
}

// ---------------------------------------------------------------------------------
// Perihelion Detection
// ---------------------------------------------------------------------------------

std::vector<BlackHole::Perihelion> BlackHole::find_perihelia(const Trajectory &traj) const {
    std::vector<Perihelion> perihelia;

    if (traj.y.size() < 3) {
        return perihelia;
    }

    for (size_t i = 1; i < traj.y.size() - 1; ++i) {
        double r_prev = traj.y[i - 1][0];
        double r_curr = traj.y[i][0];
        double r_next = traj.y[i + 1][0];

        if (r_curr < r_prev && r_curr < r_next) {
            perihelia.push_back({i,
                                 traj.t[i],
                                 r_curr,
                                 traj.y[i][1]});
        }
    }

    return perihelia;
}


// ---------------------------------------------------------------------------------
// Osculating Elements
// ---------------------------------------------------------------------------------

BlackHole::OsculatingElements BlackHole::compute_osculating_elements(const Trajectory &traj) const {
    double r_min = std::numeric_limits<double>::max();
    double r_max = std::numeric_limits<double>::min();

    for (const auto &state : traj.y) {
        double r = state[0];

        if (r < r_min) {
            r_min = r;
        }

        if (r > r_max) {
            r_max = r;
        }
    }

    double E_total = e_to_E_total(params_.e);
    double a = -params_.M / (2.0 * E_total);

    double disc = 1 - (params_.L*params_.L / a);

    if (disc < 0) {
        throw std::runtime_error("L too big or e too big");
    }

    double e_orbital = std::sqrt(disc);

    return {a, e_orbital};
}


// ---------------------------------------------------------------------------------
// Theoretical Precession (Einstein's weak-field)
// ---------------------------------------------------------------------------------

double BlackHole::theoretical_precession_per_orbit(double a, double ecc) const {
    double denom = a * (1.0 - ecc * ecc);

    if (denom <= 0) {
        return 0.0;
    }

    return 6.0 * M_PI * params_.M / denom;
}


// ---------------------------------------------------------------------------------
// Precession Calculation
// ---------------------------------------------------------------------------------

std::optional<BlackHole::PrecessionResult> BlackHole::compute_precession(const Trajectory &traj) const {
    auto perihelia = find_perihelia(traj);

    if (perihelia.size() < 2) {
        return std::nullopt;
    }

    int n_orbits = static_cast<int>(perihelia.size()) - 1;

    double phi_first = perihelia.front().phi;
    double phi_last = perihelia.back().phi;
    double total_phi_advance = phi_last - phi_first;
    double newtonian_advance = 2.0 * M_PI * n_orbits;
    double total_precession = total_phi_advance - newtonian_advance;
    double measured_per_orbit = total_precession / n_orbits;

    auto elements = compute_osculating_elements(traj);
    double theoretical = theoretical_precession_per_orbit(elements.a, elements.e_orbital);

    return PrecessionResult{
        measured_per_orbit,
        measured_per_orbit * 180.0 / M_PI,
        theoretical,
        theoretical * 180.0 / M_PI,
        n_orbits,
        elements.a,
        elements.e_orbital,
        std::move(perihelia)
    };
}

// ---------------------------------------------------------------------------------
// Keplerian Propagation with GR precession correction
// ---------------------------------------------------------------------------------

BlackHole::KeplerianResult BlackHole::keplerian_with_gr_precession(
    int n_orbits, int points_per_orbit) const
{
    double E_total = e_to_E_total(params_.e);
    double a = -params_.M / (2.0 * E_total);

    double disc = 1 - (params_.L*params_.L / a);

    if (disc < 0) {
        throw std::runtime_error("L too big or e too big");
    }

    double ecc = std::sqrt(disc);

    KeplerianResult result;

    double delta_omega = theoretical_precession_per_orbit(a, ecc);
    result.precession_per_orbit = delta_omega;

    double T = 2.0 * M_PI * std::sqrt(a * a * a / params_.M);
    double p = a * (1.0 - ecc * ecc);

    int total_points = n_orbits * points_per_orbit;
    result.r.reserve(total_points);
    result.phi.reserve(total_points);
    result.x.reserve(total_points);
    result.y.reserve(total_points);

    double cos_nu0_holder = (p / params_.r0 - 1.0) / ecc;
    double cos_nu0 = std::clamp(cos_nu0_holder, -1.0, 1.0);

    double nu0 = std::acos(cos_nu0);

    double E0 = 2.0 * std::atan2(
                   std::sqrt(1.0 - ecc) * std::sin(nu0 / 2.0),
                   std::sqrt(1.0 + ecc) * std::cos(nu0 / 2.0));

    double M0 = E0 - ecc * std::sin(E0);
    double omega0 = -nu0;

    double n = 2.0 * M_PI / T;
    double omega_dot = delta_omega / T;

    for (int i = 0; i < total_points; ++i) {
        double t = static_cast<double>(i) / points_per_orbit * T;

        // Mean anomaly
        double M_anom = M0 + n * t;

        // Solve Kepler's equation: M = E - ecc*ecc*sin(E)
        double E = M_anom;
        for (int iter = 0; iter < 20; ++iter) {
            double f = E - ecc * std::sin(E) - M_anom;
            double fp = 1.0 - ecc * std::cos(E);
            double dE = f / fp;
            E -= dE;

            if (std::abs(dE) < 1e-12) {
                break;
            }
        }

        // True anomaly
        double cos_E = std::cos(E);
        double sin_E = std::sin(E);
        double cos_nu = (cos_E - ecc) / (1.0 - ecc * cos_E);
        double sin_nu = std::sqrt(1.0 - ecc * ecc) * sin_E / (1.0 - ecc * cos_E);
        double nu = std::atan2(sin_nu, cos_nu);

        double r = p / (1.0 + ecc * std::cos(nu));
        double omega = omega0 + omega_dot * t;
        double phi = omega + nu;

        result.r.push_back(r);
        result.phi.push_back(phi);
        result.x.push_back(r * std::cos(phi));
        result.y.push_back(r * std::sin(phi));
    }

    result.a = a;
    result.ecc = ecc;

    return result;
}
 

// ---------------------------------------------------------------------------------
// Full Simulation (Main entry)
// ---------------------------------------------------------------------------------

BlackHole::SimulationResult BlackHole::simulate() {
    if (!initialized_) {
        throw std::runtime_error("Call initialize() first");
    }

    SimulationResult result;

    auto traj_result = run();

    if (!traj_result) {
        throw std::runtime_error(traj_result.error());
    }

    result.trajectory = std::move(traj_result.value());
    result.orbit_type = classify_orbit();
    result.elements = compute_osculating_elements(result.trajectory);

    // Precession only for bound orbits
    if (result.orbit_type == OrbitType::BOUND) {
        result.precession = compute_precession(result.trajectory);

        if (result.elements.a > 0 && result.elements.e_orbital < 1.0) {
            int n_orbits = result.precession.has_value() ? result.precession->n_orbits : 5;
            result.keplerian = keplerian_with_gr_precession(n_orbits);
        }
    }

    return result;
}