#ifndef _TIME_INTEGRATOR_H_
#define _TIME_INTEGRATOR_H_

#include <vector>
#include <string>
#include "matrix.h"

using namespace std;

enum class TIME_SCHEME {
    FORWARD_EULER,          // Explicit, first-order
    BACKWARD_EULER,         // Implicit, first-order
    CRANK_NICOLSON,         // Implicit, second-order
    GENERALIZED_ALPHA,      // Implicit, second-order with controllable spectral radius
    NEWMARK,                // For structural dynamics
    RUNGE_KUTTA_4           // Explicit, fourth-order
};

class TIME_INTEGRATOR
{
protected:
    TIME_SCHEME scheme;
    double time_step;
    double current_time;
    int current_step;
    double final_time;
    
    // Solution vectors at different time steps
    vector<double> solution_n;      // u^n
    vector<double> solution_n_plus_1;  // u^{n+1}
    
    // Velocity and acceleration (for dynamics)
    vector<double> velocity_n;
    vector<double> acceleration_n;

public:
    TIME_INTEGRATOR(TIME_SCHEME type = TIME_SCHEME::BACKWARD_EULER);
    virtual ~TIME_INTEGRATOR();

    void set_time_step(double dt) { time_step = dt; }
    void set_final_time(double t_final) { final_time = t_final; }
    void set_initial_solution(const vector<double>& u0);
    void set_initial_velocity(const vector<double>& v0);
    void set_initial_acceleration(const vector<double>& a0);

    double get_time_step() const { return time_step; }
    double get_current_time() const { return current_time; }
    int get_current_step() const { return current_step; }

    // Get weights for time integration
    virtual void get_integration_weights(double& theta) const;
    virtual void get_newmark_parameters(double& beta, double& gamma) const;

    // Update solution vectors
    virtual void update_solution(const vector<double>& u_new);
    virtual void update_velocity_acceleration(const vector<double>& u_new);

    // Advance to next time step
    virtual bool advance_time();

    // Check if simulation has finished
    bool is_finished() const { return current_time >= final_time; }

    // Get current and previous solutions
    const vector<double>& get_solution() const { return solution_n_plus_1; }
    const vector<double>& get_previous_solution() const { return solution_n; }
    const vector<double>& get_velocity() const { return velocity_n; }
    const vector<double>& get_acceleration() const { return acceleration_n; }
};

#endif
