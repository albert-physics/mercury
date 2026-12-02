#ifndef LRFORMULA1_H
#define LRFORMULA1_H

#include "lrfradial.h"
#include "formulafit.h"
#include "profileHist.h"
#include <cmath>

#include <Eigen/Core>
#include <unsupported/Eigen/NonLinearOptimization>
#include <unsupported/Eigen/NumericalDiff>
#include <vector>

enum Func {
    Gauss = 0,
    Sech,
    Sech2,
    Cauchy
}; 

class LRFormula1 : public RadialLRF
{
public:
 LRFormula1(double x0, double y0, double rmax);
 LRFormula1(const Json &json);
 LRFormula1(std::string &json_str);    
//    LRFormula1(const LRFormula1 &obj); // copy constructor
    LRFormula1();

    virtual LRFormula1* clone() const;

    virtual bool isValid () const {return valid;}
    virtual bool isReady () const;
    virtual double eval(double x, double y, double z=0.) const;
    double evalAxial(double r) const;
    double evalDrv(double r) const;
    virtual double evalDrvX(double x, double y, double z=0.) const;
    virtual double evalDrvY(double x, double y, double z=0.) const;

    virtual bool fitData(const std::vector <LRFdata> &data);
    virtual bool addData(const std::vector <LRFdata> &data);
    virtual bool doFit();
    virtual void clearData() { if (h1) h1->Clear(); }

    virtual std::string type() const { return std::string("Formula1"); }
    virtual void ToJsonObject(Json_object &json) const;

    void SetParameters(double a_, double c_, double s_) {a = a_; c = c_; s = s_;}

// public getters
    ProfileHist *GetHist() {return h1;}
    std::vector<double> GetParameters() const {return {a, c, s};}

// histogram compared by LRF::GetRatio
    ProfileHist *GetFitHist() const override;

    void SetMaxFEV(int val) {fit_settings.maxfev = val;}
    void SetFtol(double val) {fit_settings.ftol = val;}
    void SetXtol(double val) {fit_settings.xtol = val;}

protected:
    void Init();
    // records a fit's outcome; on success takes the fitted a, s, c
    bool AcceptFit(int status, const Eigen::VectorXd &fitted);

protected:

// prof. histogram used for binned fitting
    ProfileHist1D *h1 = nullptr; 
    int nbins = 20;
    FitSettings fit_settings {200, 1e-10, 1e-10};  // tighter than the other formula LRFs

// formula type and parameters
    Func ftype = Gauss;
    double c = 0.;   // additive constant
    double s = 1.;   // width
    double a = 0.;   // amplitude
    // as this is an axial response, mean is always 0

// safeguards
    double rzerod = 1e-6; // derivatives are assumed to be zero below this radius 
    bool valid = false;
    bool ready = false;
};

#endif // LRFORMULA1_H
