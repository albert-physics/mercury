#ifndef FORMULAFIT_H
#define FORMULAFIT_H

// Pieces shared by the formula LRFs (Formula1, FormulaV, FormulaXY): fit settings,
// named parameters, binned data and the Levenberg-Marquardt fit itself

#include <string>
#include <vector>
#include <Eigen/Core>
#include <unsupported/Eigen/NonLinearOptimization>
#include <unsupported/Eigen/NumericalDiff>
#include "lrfio.h"

class ProfileHist1D;

// stopping conditions of the Levenberg-Marquardt fit
struct FitSettings
{
    int maxfev = 200;     // maximum number of function evaluations
    double ftol = 1e-5;   // relative tolerance on the sum of squares
    double xtol = 1e-5;   // relative tolerance on the parameters
};

// names and values of a formula's parameters, kept in the same order
struct FormulaParameters
{
    std::vector <std::string> names;
    std::vector <double> values;

    void Set(const std::string &name, double value);  // adds the parameter if it is new
    double Get(const std::string &name) const;         // NaN if there is no such parameter
    Eigen::VectorXd AsVector() const;
    void SetFromVector(const Eigen::VectorXd &vector);
    void ReadJson(const Json &json);                   // "parnames" and "parvals"
    void WriteJson(Json_object &json) const;
};

// bin centres, means and entries of a 1D profile histogram, leaving out empty bins
struct BinnedData1D
{
    std::vector <double> x;
    std::vector <double> mean;
    std::vector <double> weight;
};
BinnedData1D ExtractBinnedData(ProfileHist1D *hist, int nbins);

// Eigen returns 1 to 4 when the fit has converged by one of its criteria
inline bool FitConverged(int status) { return status >= 1 and status <= 4; }

// fits the functor's parameters starting from (and returning in) parameters; returns Eigen's status
template <class FitFunctor>
int RunLevenbergMarquardt(FitFunctor &functor, Eigen::VectorXd &parameters, const FitSettings &settings,
                          Eigen::VectorXd *residuals = nullptr, Eigen::MatrixXd *jacobian = nullptr)
{
    Eigen::NumericalDiff <FitFunctor> numerical_diff(functor);
    Eigen::LevenbergMarquardt <Eigen::NumericalDiff <FitFunctor>> lm(numerical_diff);
    lm.parameters.maxfev = settings.maxfev;
    lm.parameters.ftol = settings.ftol;
    lm.parameters.xtol = settings.xtol;

    int status = lm.minimize(parameters);
    if (residuals)
        *residuals = lm.fvec;
    if (jacobian)
        *jacobian = lm.fjac;
    return status;
}

#endif // FORMULAFIT_H
