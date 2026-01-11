/**
 * @file main.cpp
 * @brief REST API for Black Hole Orbit Simulator backend
 */

#include <string>
#include <iostream>
#include <cmath>

#include <cpp-httplib/httplib.h>
#include <nlohmann/json.hpp>

#include "nonlinear.hpp"
#include "solver.hpp"
#include "kerr.hpp"

using json = nlohmann::json;


// -----------------------------------------------------------------------------
// Helpers
// -----------------------------------------------------------------------------

BlackHole make_solver(const json& body) {
    BlackHole solver;

    BlackHole::Params params;
    params.M = body.value("M", 1.0);
    params.L = body.value("L", 4.6);
    params.e = body.value("e", 0.98);
    params.r0 = body.value("r0", 45.0);

    solver.initialize(params);
    return solver;
}

Kerr make_kerr_solver(const json& body) {
    Kerr solver;

    Kerr::Params params;

    params.M = body.value("M", 1.0);
    params.a = body.value("a", 0.9);
    params.e = body.value("e", 0.95);
    params.L = body.value("L", 2.5);
    params.Q = body.value("Q", 2.0);
    params.r0 = body.value("r0", 8.0);
    params.theta0 = body.value("theta0", 1.2);

    solver.initialize(params);

    return solver;
}

std::string orbit_type_to_string(OrbitType type) {
    switch (type) {
    case OrbitType::BOUND:
        return "bound";
    case OrbitType::UNBOUND:
        return "unbound";
    case OrbitType::PLUNGE:
        return "plunge";
    default:
        return "unknown";
    }
}

json trajectory_to_json(const BlackHole::Trajectory &traj) {
    json points = json::array();

    for (size_t i = 0; i < traj.y.size(); ++i) {
        double r = traj.y[i][0];
        double phi = traj.y[i][1];
        double dr = traj.y[i][2];
        double dphi = traj.y[i][3];

        points.push_back({
            {"x", r * std::cos(phi)},
            {"y", r * std::sin(phi)},
            {"r", r},
            {"phi", phi},
            {"dr", dr},
            {"dphi", dphi},
            {"tau", traj.t[i]}
        });
    }

    return points;
}

json potential_to_json(const BlackHole::Potential &pot) {
    json result;
    result["r"] = pot.r;
    result["V_eff"] = pot.V_eff;
    return result;
}

json extrema_to_json(const BlackHole::Extrema &ext) {
    json result;
    result["r_min"] = ext.r_min.has_value() ? json(ext.r_min.value()) : json(nullptr);
    result["V_min"] = ext.V_min;
    result["r_max"] = ext.r_max.has_value() ? json(ext.r_max.value()) : json(nullptr);
    result["V_max"] = ext.V_max;
    return result;
}

json precession_to_json(const BlackHole::PrecessionResult &prec) {
    json result;
    result["measured_per_orbit_rad"] = prec.measured_per_orbit_rad;
    result["measured_per_orbit_deg"] = prec.measured_per_orbit_deg;
    result["theoretical_per_orbit_rad"] = prec.theoretical_per_orbit_rad;
    result["theoretical_per_orbit_deg"] = prec.theoretical_per_orbit_deg;
    result["n_orbits"] = prec.n_orbits;
    result["a_mean"] = prec.a_mean;
    result["e_mean"] = prec.e_mean;

    json perihelia_arr = json::array();
    for (const auto &peri : prec.perihelia)
    {
        perihelia_arr.push_back({
            {"index", peri.index},
            {"tau", peri.tau},
            {"r", peri.r},
            {"phi", peri.phi}
        });
    }

    result["perihelia"] = perihelia_arr;

    return result;
}

json keplerian_to_json(const BlackHole::KeplerianResult &kep) {
    json result;
    result["precession_per_orbit"] = kep.precession_per_orbit;

    json points = json::array();
    for (size_t i = 0; i < kep.r.size(); ++i)
    {
        points.push_back({
            {"x", kep.x[i]},
            {"y", kep.y[i]},
            {"r", kep.r[i]},
            {"phi", kep.phi[i]}
        });
    }

    result["points"] = points;

    return result;
}

json phase_portrait_to_json(const nonlinear::PhasePortraitData& data) {
    json result;
    result["r"] = data.r;
    result["V_eff"] = data.V_eff;

    json trajectories = json::array();
    for (const auto& traj : data.trajectories) {
        trajectories.push_back({
            {"e", traj.e},
            {"r", traj.r},
            {"dr", traj.dr}
        });
    }

    result["trajectories"] = trajectories;

    return result;
}

json bifurcation_to_json(const nonlinear::BifurcationData& data) {
    json result;
    
    json stable = json::array();
    
    for (const auto& pt : data.stable) {
        stable.push_back({{"L", pt.L}, {"r", pt.r}, {"E", pt.E}});
    }

    json unstable = json::array();
    
    for (const auto& pt : data.unstable) {
        unstable.push_back({{"L", pt.L}, {"r", pt.r}, {"E", pt.E}});
    }

    result["stable"] = stable;
    result["unstable"] = unstable;
    result["L_isco"] = data.L_isco;
    result["r_isco"] = data.r_isco;

    return result;
}

std::string outcome_to_string(nonlinear::BasinOutcome outcome) {
    switch (outcome) {
        case nonlinear::BasinOutcome::BOUND:
            return "bound";
        case nonlinear::BasinOutcome::UNBOUND:
            return "unbound";
        case nonlinear::BasinOutcome::PLUNGE:
            return "plunge";
        case nonlinear::BasinOutcome::FORBIDDEN:
            return "forbidden";
        default:
            return "unknown";
    }
}

json basin_3d_to_json(const nonlinear::StabilityBasin3D& data) {
    json result;

    // Grid info
    result["n_r0"] = data.n_r0;
    result["n_L"] = data.n_L;
    result["n_e"] = data.n_e;
    result["r0_grid"] = data.r0_grid;
    result["L_grid"] = data.L_grid;
    result["e_grid"] = data.e_grid;

    // Classification grid for isosurface rendering
    result["classification"] = data.classification;

    // Separated point arrays for scatter3d fallback
    json bound = json::array();

    for (const auto &pt : data.bound) {
        bound.push_back({{"r0", pt.r0}, {"L", pt.L}, {"e", pt.e}});
    }

    json unbound = json::array();

    for (const auto &pt : data.unbound) {
        unbound.push_back({{"r0", pt.r0}, {"L", pt.L}, {"e", pt.e}});
    }

    json plunge = json::array();

    for (const auto &pt : data.plunge) {
        plunge.push_back({{"r0", pt.r0}, {"L", pt.L}, {"e", pt.e}});
    }

    json forbidden = json::array();

    for (const auto &pt : data.forbidden) {
        forbidden.push_back({{"r0", pt.r0}, {"L", pt.L}, {"e", pt.e}});
    }

    result["bound"] = bound;
    result["unbound"] = unbound;
    result["plunge"] = plunge;
    result["forbidden"] = forbidden;

    // Stats
    result["stats"] = {
        {"bound_count", data.stats.bound_count},
        {"unbound_count", data.stats.unbound_count},
        {"plunge_count", data.stats.plunge_count},
        {"forbidden_count", data.stats.forbidden_count},
        {"bound_fraction", data.stats.bound_fraction},
        {"unbound_fraction", data.stats.unbound_fraction},
        {"plunge_fraction", data.stats.plunge_fraction},
        {"forbidden_fraction", data.stats.forbidden_fraction}};

    // Ranges
    result["r0_min"] = data.r0_min;
    result["r0_max"] = data.r0_max;
    result["L_min"] = data.L_min;
    result["L_max"] = data.L_max;
    result["e_min"] = data.e_min;
    result["e_max"] = data.e_max;

    return result;
}

json kerr_trajectory_to_json(const Kerr::Trajectory &traj) {
    json points = json::array();

    for (size_t i = 0; i < traj.y.size(); ++i) {
        points.push_back({
            {"x", traj.x[i]},
            {"y", traj.y_coord[i]},
            {"z", traj.z[i]},
            {"r", traj.y[i][0]},
            {"theta", traj.y[i][1]},
            {"phi", traj.y[i][2]},
            {"dr", traj.y[i][3]},
            {"dtheta", traj.y[i][4]},
            {"dphi", traj.y[i][5]},
            {"tau", traj.t[i]}
        });
    }

    return points;
}


// -----------------------------------------------------------------------------
// Handlers
// -----------------------------------------------------------------------------

/// GET /api/health
void handle_health(const httplib::Request& req, httplib::Response& res) {
    res.set_content(json({{"status", "ok"}}).dump(), "application/json");
}

/// POST /api/kerr
void handle_kerr_orbit(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);
        auto solver = make_kerr_solver(body);

        auto result = solver.simulate();

        json response;
        response["is_3d"] = true;
        response["metric"] = "kerr";
        response["points"] = kerr_trajectory_to_json(result.trajectory);
        response["success"] = result.trajectory.success;

        // Orbit classification
        std::string orbit_type_str;
        switch (result.orbit_type) {
            case 0:
                orbit_type_str = "bound";
                break;
            case 1:
                orbit_type_str = "unbound";
                break;
            case 2:
                orbit_type_str = "plunge";
                break;
            default:
                orbit_type_str = "unknown";
        }

        response["orbit_type"] = orbit_type_str;

        // Ranges
        response["r_min"] = result.r_min;
        response["r_max"] = result.r_max;
        response["theta_min"] = result.theta_min;
        response["theta_max"] = result.theta_max;

        // Kerr-specific info
        response["horizon"] = solver.horizon_outer();
        response["ergosphere_equator"] = solver.ergosphere_radius(3.14159 / 2.0);
        response["ergosphere_pole"] = solver.ergosphere_radius(0.0);
        response["isco_prograde"] = solver.isco_prograde();
        response["isco_retrograde"] = solver.isco_retrograde();

        // Echo params
        response["params"] = {
            {"M", solver.params().M},
            {"a", solver.params().a},
            {"e", solver.params().e},
            {"L", solver.params().L},
            {"Q", solver.params().Q},
            {"r0", solver.params().r0},
            {"theta0", solver.params().theta0}
        };

        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}

/// POST /api/orbit
void handle_orbit(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);
        auto solver = make_solver(body);

        auto result = solver.simulate();

        json response;

        response["points"] = trajectory_to_json(result.trajectory);
        response["orbit_type"] = orbit_type_to_string(result.orbit_type);
        response["success"] = result.trajectory.success;

        response["elements"] = {
            {"a", result.elements.a},
            {"ecc", result.elements.e_orbital}
        };

        if (result.precession.has_value()) {
            response["precession"] = precession_to_json(result.precession.value());
            response["perihelia"] = {
                {"count", result.precession->perihelia.size()}
            };
        }

        if (result.keplerian.has_value()) {
            response["keplerian"] = keplerian_to_json(result.keplerian.value());
        }

        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}

/// POST /api/potential
void handle_potential(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);
        auto solver = make_solver(body);
        double M = body.value("M", 1.0);
        double r_min = body.value("r_min", 2.001 * M);
        double r_max = body.value("r_max", 100.0 * M);
        int n_points = body.value("n_points", 500);

        auto potential = solver.compute_effective_potential_curve(r_min, r_max, n_points);

        auto extrema = solver.compute_extrema();

        json response = potential_to_json(potential);
        json extrema_json = extrema_to_json(extrema);
        double E_total = BlackHole::e_to_E_total(solver.params().e);
        response["E_total"] = E_total;
        response.merge_patch(extrema_json);

        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}

/// POST /api/extrema
void handle_extrema(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);
        auto solver = make_solver(body);

        auto extrema = solver.compute_extrema();

        json response = extrema_to_json(extrema);
        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}

/// POST /api/classify
void handle_classify(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);
        auto solver = make_solver(body);

        auto orbit_type = solver.classify_orbit();

        json response;
        response["orbit_type"] = orbit_type_to_string(orbit_type);
        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}

/// POST /api/keplerian
void handle_keplerian(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);
        auto solver = make_solver(body);
        int n_orbits = body.value("nOrbits", 5);

        auto kepler = solver.keplerian_with_gr_precession(n_orbits);

        json response = keplerian_to_json(kepler);
        response["a"] = kepler.a;
        response["ecc"] = kepler.ecc;
        response["M"] = body.value("M", 1.0);
        response["n_orbits"] = n_orbits;

        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}

/// POST /api/phase
void handle_phase(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);

        double M = body.value("M", 1.0);
        double L = body.value("L", 4.6);
        std::vector<double> e_values = body.value(
            "e_values",
            std::vector<double>{0.96, 0.97, 0.98, 0.99, 1.0, 1.01, 1.05, 1.1, 1.12}
        );
        int r_points = body.value("r_points", 500);

        auto data = nonlinear::phase_portrait_data(M, L, e_values, r_points);

        json response = phase_portrait_to_json(data);
        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}

/// POST /api/bifurcation
void handle_bifurcation(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);

        double M = body.value("M", 1.0);
        double L_min = body.value("L_min", 3.5);
        double L_max = body.value("L_max", 7.0);
        int n_points = body.value("n_points", 200);

        auto data = nonlinear::bifurcation_diagram_data(M, L_min, L_max, n_points);

        json response = bifurcation_to_json(data);
        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}

/// POST /api/basin3d
void handle_basin_3d(const httplib::Request& req, httplib::Response& res) {
    try {
        auto body = json::parse(req.body);

        double M = body.value("M", 1.0);
        int n_r0 = body.value("n_r0", 40);
        int n_L = body.value("n_L", 40);
        int n_e = body.value("n_e", 40);
        double r0_min = body.value("r0_min", 2.01 * M);
        double r0_max = body.value("r0_max", 100.0);
        double L_min = body.value("L_min", 3.47);
        double L_max = body.value("L_max", 10.0);
        double e_min = body.value("e_min", 0.92);
        double e_max = body.value("e_max", 1.15);

        auto data = nonlinear::stability_basin_3d(
            M, n_r0, n_L, n_e,
            {r0_min, r0_max},
            {L_min, L_max},
            {e_min, e_max});

        json response = basin_3d_to_json(data);
        res.set_content(response.dump(), "application/json");
    } catch (const std::exception& e) {
        res.status = 400;
        res.set_content(json({{"error", e.what()}}).dump(), "application/json");
    }
}


// -----------------------------------------------------------------------------
// Main
// -----------------------------------------------------------------------------

int main(int argc, char* argv[]) {
    httplib::Server svr;

    // CORS middleware
    svr.set_pre_routing_handler([](const httplib::Request &req, httplib::Response &res)
                                {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");

        if (req.method == "OPTIONS") {
            res.status = 204;
            return httplib::Server::HandlerResponse::Handled;
        }

        return httplib::Server::HandlerResponse::Unhandled; });

    svr.Get("/health", handle_health);
    svr.Post("/api/health", handle_health);
    svr.Post("/api/kerr", handle_kerr_orbit);
    svr.Post("/api/orbit", handle_orbit);
    svr.Post("/api/simulate", handle_orbit);
    svr.Post("/api/potential", handle_potential);
    svr.Post("/api/extrema", handle_extrema);
    svr.Post("/api/classify", handle_classify);
    svr.Post("/api/keplerian", handle_keplerian);
    svr.Post("/api/phase", handle_phase);
    svr.Post("/api/bifurcation", handle_bifurcation);
    svr.Post("/api/basin3d", handle_basin_3d);

    int port = 8080;
    if (argc > 1) {
        port = std::atoi(argv[1]);
    }

    std::cout << "Black Hole Orbit Simulator (C++)\n";
    std::cout << "================================\n";
    std::cout << "Endpoints:\n";
    std::cout << "  POST /api/orbit            - Full simulation with precession\n";
    std::cout << "  POST /api/kerr             - Full simulation with rotating black hole\n";
    std::cout << "  POST /api/potential        - Effective potential curve\n";
    std::cout << "  POST /api/extrema          - Potential extrema\n";
    std::cout << "  POST /api/classify         - Orbit classification\n";
    std::cout << "  POST /api/keplerian        - Keplerian with GR correction\n";
    std::cout << "  POST /api/phase            - Phase portrait data\n";
    std::cout << "  POST /api/bifurcation      - Bifurcation diagram data\n";
    std::cout << "  POST /api/basin3d          - 3D parameter space\n";
    std::cout << "\nListening on port " << port << "...\n";

    svr.listen("0.0.0.0", port);

    return 0;
}