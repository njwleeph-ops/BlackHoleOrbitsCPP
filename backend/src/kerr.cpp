/**
 * @file kerr.cpp
 * @brief Kerr metric orbit simulation physics
 */

#include <algorithm>
#include <stdexcept>
#include <limits>

#include "kerr.hpp"

// ----------------------------------------------------------------------------
// Kerr-Metric Functions
// ----------------------------------------------------------------------------

double Kerr::delta(double r) const {
    double M = params_.M;
    double a = params_.a;
    
    return r * r - 2.0 * M * r + a * a;
}

double Kerr::sigma(double r, double theta) const {
    double a = params_.a;
    double cos_th = std::cos(theta);

    return r * r + a * a * cos_th * cos_th;
}

double Kerr::R_potential(double r) const {
    double M = params_.M;
    double a = params_.a;
    double e = params_.e;
    double L = params_.L;
    double Q = params_.Q;

    double r2 = r * r;
    double a2 = a * a;
    double Del = delta(r);

    double term1 = e * (r2 + a2) - a * L;
    double term2 = r2 + (L - a * e) * (L - a * e) + Q;

    return term1 * term1 - Del * term2;
}

double Kerr::Theta_potential(double theta) const {
    double a = params_.a;
    double e = params_.e;
    double L = params_.L;
    double Q = params_.Q;

    double cos_th = std::cos(theta);
    double sin_th = std::sin(theta);
    double cos2 = cos_th * cos_th;
    double sin2 = sin_th * sin_th;

    if (sin2 < 1e-10) {
        return Q - cos2 * a * a * (1.0 - e * e);
    }

    return Q - cos2 * (a * a * (1.0 - e * e) + L * L / sin2);
}


// ----------------------------------------------------------------------------
// Special Radii
// ----------------------------------------------------------------------------

double Kerr::horizon_outer() const {
    double M = params_.M;
    double a = params_.a;

    return M + std::sqrt(M * M - a * a);
}

double Kerr::horizon_inner() const {
    double M = params_.M;
    double a = params_.a;

    return M - std::sqrt(M * M - a * a);
}

double Kerr::ergosphere_radius(double theta) const {
    double M = params_.M;
    double a = params_.a;
    double cos_th = std::cos(theta);
    
    return M + std::sqrt(M * M - a * a * cos_th * cos_th);
}

double Kerr::isco_prograde() const {
    double M = params_.M;
    double a = params_.a;
    double a_star = a / M;

    double Z1 = 1.0 + std::cbrt(1.0 - a_star * a_star) *
                          (std::cbrt(1.0 + a_star) + std::cbrt(1.0 - a_star));
    double Z2 = std::sqrt(3.0 * a_star * a_star + Z1 * Z1);

    return M * (3.0 + Z2 - std::sqrt((3.0 - Z1) * (3.0 + Z1 + 2.0 * Z2)));
}

double Kerr::isco_retrograde() const {
    double M = params_.M;
    double a = params_.a;
    double a_star = a / M;

    double Z1 = 1.0 + std::cbrt(1.0 - a_star * a_star) *
                          (std::cbrt(1.0 + a_star) + std::cbrt(1.0 - a_star));
    double Z2 = std::sqrt(3.0 * a_star * a_star + Z1 * Z1);

    return M * (3.0 + Z2 + std::sqrt((3.0 - Z1) * (3.0 + Z1 + 2.0 * Z2)));
}


// ----------------------------------------------------------------------------
// Coordinate Conversion
// ----------------------------------------------------------------------------

void Kerr::to_cartesian(
    double r, double theta, double phi,
    double& x, double& y, double& z) const
{
    double a = params_.a;
    double sin_th = std::sin(theta);
    double cos_th = std::cos(theta);
    double rho = std::sqrt(r * r + a * a);

    x = rho * sin_th * std::cos(phi);
    y = rho * sin_th * std::sin(phi);
    z = r * cos_th;
}


// ----------------------------------------------------------------------------
// Initialization
// ----------------------------------------------------------------------------

void Kerr::initialize(const Params& params) {
    params_ = params;

    // Validate spin
    if (params_.a >= params_.M) {
        throw std::runtime_error("Spin a must be less than M (no naked singularity.)");
    }

    compute_initial_conditions();
    tf_ = compute_final_time();
    initialized_ = true;
}

void Kerr::compute_initial_conditions() {
    double r0 = params_.r0;
    double theta0 = params_.theta0;
    double phi0 = 0.0;

    double Sig = sigma(r0, theta0);
    double R0 = R_potential(r0);
    double Theta0 = Theta_potential(theta0);

    // Initial velocities from potentials
    double dr0 = 0.0;
    if (R0 > 0) {
        dr0 = -std::sqrt(R0) / Sig; // Start inward
    }

    double dtheta0 = 0.0;

    if (Theta0 > 0) {
        dtheta0 = (theta0 < M_PI / 2) ? std::sqrt(Theta0) / Sig
                                    : -std::sqrt(Theta0) / Sig;
    }

    y0_ = {r0, theta0, phi0, dr0, dtheta0, 0.0};
}

double Kerr::compute_final_time() const {
    double r0 = params_.r0;
    double M = params_.M;
    double T_est = 2.0 * M_PI * std::sqrt(r0 * r0 * r0 / M);

    return 20.0 * T_est;
}


// ----------------------------------------------------------------------------
// Geodesic Equations
// ----------------------------------------------------------------------------

void Kerr::equations(double t, const state_type& y, state_type& dydt) const {
    double r = y[0];
    double theta = y[1];
    double phi = y[2];
    double p_r = y[3];  // dr/dτ
    double p_th = y[4]; // dθ/dτ

    double M = params_.M;
    double a = params_.a;
    double e = params_.e;
    double L = params_.L;
    double Q = params_.Q;

    double r_h = horizon_outer();

    if (r <= r_h * 1.001) {
        dydt = {0, 0, 0, 0, 0, 0};
        return;
    }

    double r2 = r * r;
    double a2 = a * a;
    double Del = delta(r);
    double Sig = sigma(r, theta);
    double Sig2 = Sig * Sig;

    double sin_th = std::sin(theta);
    double cos_th = std::cos(theta);
    double sin2 = sin_th * sin_th;
    double cos2 = cos_th * cos_th;
    double sin4 = sin2 * sin2;

    // Protect against coordinate singularity at poles
    if (sin2 < 1e-10)
    {
        sin2 = 1e-10;
        sin4 = 1e-20;
    }

    // Common terms
    double P = e * (r2 + a2) - a * L;
    double Lmae = L - a * e;
    double Lmae2 = Lmae * Lmae;

    double dR_dr = 4.0 * e * r * P - 2.0 * (r - M) * (r2 + Lmae2 + Q) - 2.0 * r * Del;

    double dTh_dth = 2.0 * sin_th * cos_th * a2 * (1.0 - e * e) + 2.0 * L * L * cos_th * (1.0 + cos2) / (sin2 * sin_th);

    double dSig_dr = 2.0 * r;
    double dSig_dth = -2.0 * a2 * sin_th * cos_th;

    // Velocity equations
    double dr_dtau = p_r;
    double dth_dtau = p_th;

    double dphi_dtau = (L / sin2 - a * e + a * P / Del) / Sig;

    double p2_sum = p_r * p_r + p_th * p_th;

    double dp_r_dtau = dR_dr / (2.0 * Sig2) - p2_sum * dSig_dr / Sig;
    double dp_th_dtau = dTh_dth / (2.0 * Sig2) - p2_sum * dSig_dth / Sig;

    dydt = {dr_dtau, dth_dtau, dphi_dtau, dp_r_dtau, dp_th_dtau, 0.0};
}


// ----------------------------------------------------------------------------
// Integration
// ----------------------------------------------------------------------------

std::expected<Kerr::Trajectory, std::string> Kerr::run() const {
    if (!initialized_) {
        return std::unexpected("Call initialized first");
    }

    ode::DOP853<6>::Options opts;
    opts.atol = 1e-12;
    opts.rtol = 1e-10;

    ode::DOP853<6> integrator(
        [this](double t, const state_type& y, state_type& dydt) {
            this->equations(t, y, dydt);
        },
        opts
    );

    auto result = integrator.integrate(y0_, 0.0, tf_);

    if (!result) {
        return std::unexpected(result.error());
    }

    Trajectory traj;
    traj.t = std::move(result->t);
    traj.y = std::move(result->y);
    traj.success = true;

    // Convert to Cartesian
    traj.x.reserve(traj.y.size());
    traj.y_coord.reserve(traj.y.size());
    traj.z.reserve(traj.y.size());

    for (const auto &state : traj.y) {
        double x;
        double y;
        double z;
        to_cartesian(state[0], state[1], state[2], x, y, z);
        traj.x.push_back(x);
        traj.y_coord.push_back(y);
        traj.z.push_back(z);
    }

    return traj;
}

Kerr::SimulationResult Kerr::simulate() {
    if (!initialized_) {
        throw std::runtime_error("Call initialize() first");
    }

    SimulationResult result;

    auto traj_result = run();
    
    if (!traj_result) {
        throw std::runtime_error(traj_result.error());
    }

    result.trajectory = std::move(traj_result.value());

    // Find r and theta ranges
    result.r_min = std::numeric_limits<double>::max();
    result.r_max = std::numeric_limits<double>::lowest();
    result.theta_min = std::numeric_limits<double>::max();
    result.theta_max = std::numeric_limits<double>::lowest();

    for (const auto &state : result.trajectory.y) {
        double r = state[0];
        double theta = state[1];

        if (r < result.r_min) {
            result.r_min = r;
        }

        if (r > result.r_max) {
            result.r_max = r;
        }

        if (theta < result.theta_min) {
            result.theta_min = theta;
        }

        if (theta > result.theta_max) {
            result.theta_max = theta;
        }
    }

    // Simple orbit classification
    double r_h = horizon_outer();
    
    if (result.r_min <= r_h * 1.1) {
        result.orbit_type = 2; // plunge
    } else if (result.r_max > 100.0 * params_.M) {
        result.orbit_type = 1; // unbound
    } else {
        result.orbit_type = 0; // bound
    }

    return result;
}
