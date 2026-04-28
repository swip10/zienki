#include "time_integrator.h"
#include <iostream>
#include <cmath>

TIME_INTEGRATOR::TIME_INTEGRATOR(TIME_SCHEME type)
    : scheme(type), time_step(0.01), current_time(0.0), current_step(0), final_time(1.0)
{
}

TIME_INTEGRATOR::~TIME_INTEGRATOR()
{
}

void TIME_INTEGRATOR::set_initial_solution(const vector<double>& u0)
{
    solution_n = u0;
    solution_n_plus_1 = u0;
}

void TIME_INTEGRATOR::set_initial_velocity(const vector<double>& v0)
{
    velocity_n = v0;
}

void TIME_INTEGRATOR::set_initial_acceleration(const vector<double>& a0)
{
    acceleration_n = a0;
}

void TIME_INTEGRATOR::get_integration_weights(double& theta) const
{
    switch (scheme) {
        case TIME_SCHEME::FORWARD_EULER:
            theta = 0.0;  // Explicit
            break;
        case TIME_SCHEME::BACKWARD_EULER:
            theta = 1.0;  // Full implicit
            break;
        case TIME_SCHEME::CRANK_NICOLSON:
            theta = 0.5;  // Half implicit
            break;
        default:
            theta = 1.0;
    }
}

void TIME_INTEGRATOR::get_newmark_parameters(double& beta, double& gamma) const
{
    switch (scheme) {
        case TIME_SCHEME::NEWMARK:
            // Average constant acceleration (unconditionally stable)
            beta = 0.25;
            gamma = 0.5;
            break;
        case TIME_SCHEME::GENERALIZED_ALPHA:
            // Generalized-alpha with spectral radius rho = 0.8
            double rho = 0.8;
            gamma = 0.5 - 0.1 * (1.0 - rho);
            beta = 0.25 * pow(gamma + 0.5, 2);
            break;
    }
}

void TIME_INTEGRATOR::update_solution(const vector<double>& u_new)
{
    solution_n = solution_n_plus_1;
    solution_n_plus_1 = u_new;
}

void TIME_INTEGRATOR::update_velocity_acceleration(const vector<double>& u_new)
{
    int n = u_new.size();
    
    if (velocity_n.size() != n) {
        velocity_n.resize(n);
        acceleration_n.resize(n);
    }

    // Compute new velocity and acceleration using finite differences
    // For Newmark scheme with parameters beta and gamma
    double beta, gamma;
    if (scheme == TIME_SCHEME::NEWMARK || scheme == TIME_SCHEME::GENERALIZED_ALPHA) {
        get_newmark_parameters(beta, gamma);

        // a^{n+1} = (u^{n+1} - u^n) / (gamma * dt^2) - velocity_n/gamma/dt - (1-2*beta)/(2*beta) * a^n
        for (int i = 0; i < n; i++) {
            acceleration_n[i] = (u_new[i] - solution_n_plus_1[i]) / (gamma * time_step * time_step)
                              - velocity_n[i] / (gamma * time_step)
                              - (1.0 - 2.0 * beta) / (2.0 * beta) * acceleration_n[i];

            // v^{n+1} = v^n + (1-gamma)*dt*a^n + gamma*dt*a^{n+1}
            velocity_n[i] = velocity_n[i] + (1.0 - gamma) * time_step * acceleration_n[i]
                          + gamma * time_step * acceleration_n[i];
        }
    } else {
        // Simple Euler for velocity
        for (int i = 0; i < n; i++) {
            velocity_n[i] = (u_new[i] - solution_n_plus_1[i]) / time_step;
        }
    }
}

bool TIME_INTEGRATOR::advance_time()
{
    current_time += time_step;
    current_step++;
    
    cout << "Time step " << current_step << ", t = " << current_time << endl;
    
    return current_time < final_time;
}
