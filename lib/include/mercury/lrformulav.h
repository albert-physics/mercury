#ifndef LRFORMULAV_H
#define LRFORMULAV_H

#include "lrfradial.h"
#include "profileHist.h"
#include <cmath>

#include <Eigen/Core>
#include <cstddef>
#include <string>
#include <unsupported/Eigen/NonLinearOptimization>
#include <unsupported/Eigen/NumericalDiff>
#include <vector>
#include <map>

#include "wformula.h"
#include "formulafit.h"

class LRFormulaV : public RadialLRF
{
public:
 LRFormulaV(double x0, double y0, double rmax);
 LRFormulaV(const Json &json);
 LRFormulaV(std::string &json_str);    
//    LRFormula1(const LRFormula1 &obj); // copy constructor
    LRFormulaV();

    virtual LRFormulaV* clone() const;

    virtual bool isValid() const {return vf;}
    virtual bool isReady() const;
    virtual double eval(double x, double y, double z=0.) const;
    double evalAxial(double r) const;
//    double evalDrv(double r) const;
    virtual double evalDrvX(double x, double y, double z=0.) const {return 0.;}
    virtual double evalDrvY(double x, double y, double z=0.) const {return 0.;}

    virtual bool fitData(const std::vector <LRFdata> &data);
    virtual bool addData(const std::vector <LRFdata> &data);
    bool addDataPy(const std::vector <Vec4data> &data);
    virtual bool doFit();
    virtual void clearData() { if (h1) h1->Clear(); }

    virtual std::string type() const { return std::string("FormulaV"); }
    virtual void ToJsonObject(Json_object &json) const;


//  VFormula-related calls
    // setters
    void SetParameter(std::string name, double val) {parameters.Set(name, val);}
    void SetExpression(std::string expr) {expression = expr;}
    // call this to update the virtual machine if parameter names of expression were changed
    std::string InitVF();  

    // getters
    double GetParameter(std::string name) {return parameters.Get(name);}
    std::vector<double> GetParVector() const {return parameters.values;}

// VM-debugging
    std::vector<std::string> GetPrg() {return vf->GetPrg();}
    std::vector<std::string> GetConstMap() {return vf->GetConstMap();}
    std::vector<std::string> GetVarMap() {return vf->GetVarMap();}
    std::vector<std::string> GetOperMap() {return vf->GetOperMap();}
    std::vector<std::string> GetFuncMap() {return vf->GetFuncMap();} 
    std::string GetVersion() {return std::string("1.0");}   

// public getters
    ProfileHist *GetHist() {return h1;}
    

// histogram compared by LRF::GetRatio
    ProfileHist *GetFitHist() const override;

protected:
    void Init();
    // records a fit's outcome; on success takes the fitted parameters
    bool AcceptFit(int status, const Eigen::VectorXd &fitted);

protected:

// prof. histogram used for binned fitting
    ProfileHist1D *h1 = nullptr; 
    int nbins = 20;

// VFormula
    WFormula *vf = nullptr;
    std::string expression = std::string("");   // expression to parse
    FormulaParameters parameters;   // in the order the functors take them
    FitSettings fit_settings;       // defaults 200 evaluations, tolerances 1e-5

public: 
    void SetMaxFEV(int val) {fit_settings.maxfev = val;}
    void SetFtol(double val) {fit_settings.ftol = val;}
    void SetXtol(double val) {fit_settings.xtol = val;}

// safeguards
    double rzerod = 1e-6; // derivatives are assumed to be zero below this radius 
    bool ready = false;
};

#endif // LRFORMULAV_H
