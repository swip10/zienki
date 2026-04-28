#ifndef _FLUID_SOLVER_CONSTANTS_H_
#define _FLUID_SOLVER_CONSTANTS_H_

/**
 * @file fluid_solver_constants.h
 * @brief Physical and numerical constants for fluid dynamics solvers
 * 
 * Centralizes all magic numbers and physical parameters with
 * documentation and physical meaning.
 */

namespace FLUID_CONSTANTS {
    
    /** @defgroup NumericalThresholds Numerical tolerances and thresholds */
    /** @{ */
    
    /// Minimum velocity magnitude before considering flow stationary
    /// Used to skip convection term computation when velocity is negligible
    constexpr double VELOCITY_THRESHOLD = 1e-10;
    
    /// Zero tolerance for matrix entries when checking zero conditions
    constexpr double MATRIX_ZERO_TOLERANCE = 1e-14;
    
    /// Minimum element size to avoid division by zero
    constexpr double MIN_ELEMENT_SIZE = 1e-12;
    
    /** @} */
    
    /** @defgroup StabilizationParameters SUPG/PSPG stabilization parameters */
    /** @{ */
    
    /// Default SUPG (Streamline Upwind Petrov-Galerkin) parameter
    /// Reference: Franca & Frey (1992) "Stabilized Finite Element Methods"
    /// Typical range: [0.01, 0.1] depending on problem
    constexpr double SUPG_TAU_DEFAULT = 0.01;
    
    /// Default PSPG (Pressure Stabilizing Petrov-Galerkin) parameter
    /// Used for pressure stabilization in mixed formulations
    constexpr double PSPG_TAU_DEFAULT = 0.01;
    
    /// VMS (Variational Multiscale) stabilization coefficient
    constexpr double VMS_COEFFICIENT = 0.1;
    
    /** @} */
    
    /** @defgroup TimeSteppingConstants Time stepping parameters */
    /** @{ */
    
    /// Suggested CFL number (Courant-Friedrichs-Lewy condition)
    /// dt <= CFL * h / |u| for stability
    /// Standard value: 0.25 for explicit, 1.0 for implicit schemes
    constexpr double CFL_NUMBER = 0.25;
    
    /// Minimum time step to maintain numerical precision
    /// Prevents overly small steps that lead to round-off errors
    constexpr double TIME_STEP_MIN = 1e-8;
    
    /// Maximum relative time step (multiple of CFL limit)
    constexpr double TIME_STEP_MAX_MULTIPLIER = 1.0;
    
    /** @} */
    
    /** @defgroup PhysicalDefaults Default physical properties */
    /** @{ */
    
    /// Water density at 20°C, 1 atm [kg/m³]
    constexpr double DENSITY_WATER = 998.2;
    
    /// Water dynamic viscosity at 20°C [Pa·s]
    constexpr double VISCOSITY_WATER = 1.002e-3;
    
    /// Water kinematic viscosity nu = mu/rho [m²/s]
    constexpr double KINEMATIC_VISCOSITY_WATER = 1.004e-6;
    
    /// Air density at 20°C, 1 atm [kg/m³]
    constexpr double DENSITY_AIR = 1.204;
    
    /// Air dynamic viscosity at 20°C, 1 atm [Pa·s]
    constexpr double VISCOSITY_AIR = 1.81e-5;
    
    /// Air kinematic viscosity [m²/s]
    constexpr double KINEMATIC_VISCOSITY_AIR = 1.504e-5;
    
    /** @} */
    
    /** @defgroup NonlinearSolverParams Newton-Raphson convergence */
    /** @{ */
    
    /// Relative tolerance for nonlinear Newton-Raphson iterations
    /// ||r^k|| / ||r^0|| < RELATIVE_TOL
    constexpr double NEWTON_RELATIVE_TOL = 1e-6;
    
    /// Absolute tolerance for Newton-Raphson iterations
    /// ||r^k|| < ABSOLUTE_TOL
    constexpr double NEWTON_ABSOLUTE_TOL = 1e-9;
    
    /// Maximum number of Newton iterations before declaring non-convergence
    constexpr int NEWTON_MAX_ITERATIONS = 50;
    
    /** @} */
    
}  // namespace FLUID_CONSTANTS

#endif  // _FLUID_SOLVER_CONSTANTS_H_
