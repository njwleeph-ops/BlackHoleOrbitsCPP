#pragma once

/**
 * DOP853 - 8th order Dormand-Prince integrator (using DOPRI5 for simplicity)
 */

#include <array>
#include <vector>
#include <cmath>
#include <functional>
#include <algorithm>
#include <expected>
#include <string>

namespace ode
{

    template <size_t N>
    class DOP853
    {
    public:
        using state_type = std::array<double, N>;
        using rhs_func = std::function<void(double, const state_type &, state_type &)>;

        struct Options
        {
            double atol = 1e-12;
            double rtol = 1e-10;
            double h_init = 0.0;
            double h_max = 0.0;
            size_t max_steps = 100000;
        };

        struct Result
        {
            std::vector<double> t;
            std::vector<state_type> y;
            bool success;
            size_t n_steps;
        };

        DOP853(rhs_func f, Options opts = Options{})
            : f_(std::move(f)), opts_(opts) {}

        std::expected<Result, std::string> integrate(const state_type &y0, double t0, double tf)
        {
            Result result;
            result.success = false;
            result.n_steps = 0;

            state_type y = y0;
            double t = t0;
            double h = initial_step_size(y0, t0, tf);
            double direction = (tf > t0) ? 1.0 : -1.0;

            result.t.push_back(t);
            result.y.push_back(y);

            while (direction * (tf - t) > 1e-14 * std::abs(tf))
            {
                if (result.n_steps >= opts_.max_steps)
                {
                    return std::unexpected("Max steps exceeded");
                }

                if (direction * (t + h - tf) > 0)
                {
                    h = tf - t;
                }

                auto [y_new, err, y_err] = step(y, t, h);
                double err_norm = error_norm(y, y_new, y_err);

                if (err_norm <= 1.0)
                {
                    t += h;
                    y = y_new;
                    result.t.push_back(t);
                    result.y.push_back(y);
                }

                double fac = 0.9 * std::pow(err_norm + 1e-10, -1.0 / 5.0);
                fac = std::clamp(fac, 0.1, 5.0);
                h *= fac;

                if (opts_.h_max > 0)
                {
                    h = std::min(std::abs(h), opts_.h_max) * direction;
                }

                result.n_steps++;
            }

            result.success = true;
            return result;
        }

    private:
        rhs_func f_;
        Options opts_;

        static constexpr double c2 = 1.0 / 5.0;
        static constexpr double c3 = 3.0 / 10.0;
        static constexpr double c4 = 4.0 / 5.0;
        static constexpr double c5 = 8.0 / 9.0;
        static constexpr double c6 = 1.0;
        static constexpr double c7 = 1.0;

        static constexpr double a21 = 1.0 / 5.0;
        static constexpr double a31 = 3.0 / 40.0, a32 = 9.0 / 40.0;
        static constexpr double a41 = 44.0 / 45.0, a42 = -56.0 / 15.0, a43 = 32.0 / 9.0;
        static constexpr double a51 = 19372.0 / 6561.0, a52 = -25360.0 / 2187.0, a53 = 64448.0 / 6561.0, a54 = -212.0 / 729.0;
        static constexpr double a61 = 9017.0 / 3168.0, a62 = -355.0 / 33.0, a63 = 46732.0 / 5247.0, a64 = 49.0 / 176.0, a65 = -5103.0 / 18656.0;
        static constexpr double a71 = 35.0 / 384.0, a73 = 500.0 / 1113.0, a74 = 125.0 / 192.0, a75 = -2187.0 / 6784.0, a76 = 11.0 / 84.0;

        static constexpr double e1 = 71.0 / 57600.0, e3 = -71.0 / 16695.0, e4 = 71.0 / 1920.0;
        static constexpr double e5 = -17253.0 / 339200.0, e6 = 22.0 / 525.0, e7 = -1.0 / 40.0;

        double initial_step_size(const state_type &y0, double t0, double tf)
        {
            if (opts_.h_init > 0)
            {
                return opts_.h_init;
            }

            state_type f0;
            f_(t0, y0, f0);

            double d0 = 0.0, d1 = 0.0;
            for (size_t i = 0; i < N; ++i)
            {
                double sc = opts_.atol + opts_.rtol * std::abs(y0[i]);
                d0 += (y0[i] / sc) * (y0[i] / sc);
                d1 += (f0[i] / sc) * (f0[i] / sc);
            }
            d0 = std::sqrt(d0 / N);
            d1 = std::sqrt(d1 / N);

            double h0 = (d0 < 1e-5 || d1 < 1e-5) ? 1e-6 : 0.01 * d0 / d1;
            h0 = std::min(h0, std::abs(tf - t0));

            return h0;
        }

        std::tuple<state_type, double, state_type> step(const state_type &y, double t, double h)
        {
            state_type k1, k2, k3, k4, k5, k6, k7;
            state_type y_tmp, y_new, y_err;

            f_(t, y, k1);

            for (size_t i = 0; i < N; ++i)
            {
                y_tmp[i] = y[i] + h * a21 * k1[i];
            }
            f_(t + c2 * h, y_tmp, k2);

            for (size_t i = 0; i < N; ++i)
            {
                y_tmp[i] = y[i] + h * (a31 * k1[i] + a32 * k2[i]);
            }
            f_(t + c3 * h, y_tmp, k3);

            for (size_t i = 0; i < N; ++i)
            {
                y_tmp[i] = y[i] + h * (a41 * k1[i] + a42 * k2[i] + a43 * k3[i]);
            }
            f_(t + c4 * h, y_tmp, k4);

            for (size_t i = 0; i < N; ++i)
            {
                y_tmp[i] = y[i] + h * (a51 * k1[i] + a52 * k2[i] + a53 * k3[i] + a54 * k4[i]);
            }
            f_(t + c5 * h, y_tmp, k5);

            for (size_t i = 0; i < N; ++i)
            {
                y_tmp[i] = y[i] + h * (a61 * k1[i] + a62 * k2[i] + a63 * k3[i] + a64 * k4[i] + a65 * k5[i]);
            }
            f_(t + c6 * h, y_tmp, k6);

            for (size_t i = 0; i < N; ++i)
            {
                y_new[i] = y[i] + h * (a71 * k1[i] + a73 * k3[i] + a74 * k4[i] + a75 * k5[i] + a76 * k6[i]);
            }
            f_(t + c7 * h, y_new, k7);

            for (size_t i = 0; i < N; ++i)
            {
                y_err[i] = h * (e1 * k1[i] + e3 * k3[i] + e4 * k4[i] + e5 * k5[i] + e6 * k6[i] + e7 * k7[i]);
            }

            double err = 0.0;
            for (size_t i = 0; i < N; ++i)
            {
                double sc = opts_.atol + opts_.rtol * std::max(std::abs(y[i]), std::abs(y_new[i]));
                err += (y_err[i] / sc) * (y_err[i] / sc);
            }
            err = std::sqrt(err / N);

            return {y_new, err, y_err};
        }

        double error_norm(const state_type &y, const state_type &y_new, const state_type &y_err)
        {
            double err = 0.0;
            for (size_t i = 0; i < N; ++i)
            {
                double sc = opts_.atol + opts_.rtol * std::max(std::abs(y[i]), std::abs(y_new[i]));
                err += (y_err[i] / sc) * (y_err[i] / sc);
            }
            return std::sqrt(err / N);
        }
    };

} 