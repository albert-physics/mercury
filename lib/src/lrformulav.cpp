#include "lrformulav.h"
//#include "Eigen/src/Core/Matrix.h"
#include "json11.hpp"
#include "lrf.h"
#include "profileHist.h"

//#include <iostream>
#include <cstddef>
#include <string>
#include <algorithm>
#include <vector>

#include "functor.h"

#include "wformula.h"

// Universal functor
struct FunctorV : Functor<double> {
    Eigen::VectorXd x;
    Eigen::VectorXd y;
    WFormula *vf;

    FunctorV(const Eigen::VectorXd& x_, const Eigen::VectorXd& y_, WFormula *vf_)
        : Functor<double>(vf_->GetConstCount()-1, x_.size()), x(x_), y(y_), vf(vf_){}

    // Compute residuals: f(p) = model(p) - y
    int operator()(const Eigen::VectorXd& p, Eigen::VectorXd& fvec) const {
        for (size_t i=1; i<vf->GetConstCount(); i++)
            vf->SetConstant(i, p[i-1]);

        fvec = vf->Eval(x.array()) - y.array();
        return 0;
    }
};

// Universal functor with weights
struct FunctorVW : Functor<double> {
    Eigen::VectorXd x;
    Eigen::VectorXd y;
    Eigen::VectorXd w;
    WFormula *vf;

    FunctorVW(const Eigen::VectorXd& x_, const Eigen::VectorXd& y_, const Eigen::VectorXd& w_, WFormula *vf_)
        : Functor<double>(vf_->GetConstCount()-1, x_.size()), x(x_), y(y_), w(w_), vf(vf_){}

    // Compute weighted residuals: f(p) = (model(p) - y) * sqrt(w)
    int operator()(const Eigen::VectorXd& p, Eigen::VectorXd& fvec) const {
        for (size_t i=1; i<vf->GetConstCount(); i++)
            vf->SetConstant(i, p[i-1]);

        fvec = (vf->Eval(x.array()) - y.array()) * sqrt(w.array());
        return 0;
    }
};

LRFormulaV::LRFormulaV(double x0, double y0, double rmax) :
    RadialLRF(x0, y0, rmax)
{
    Init();
    InitVF();
}

LRFormulaV* LRFormulaV::clone() const 
{ 
    LRFormulaV *copy = new LRFormulaV(*this);
    copy->vf = vf ? new WFormula(*vf) : nullptr;
    return copy;
}

void LRFormulaV::Init()
{
    InitDomain();
    thread_safe = false;
}

LRFormulaV::LRFormulaV(const Json &json)
{
    if (not ReadRadialJson(json))
        return;
    Init();

// get WFormula expression and parameters
    parameters.ReadJson(json);
    if (json["expression"].is_string())
        expression = json["expression"].string_value();

    InitVF();
}

LRFormulaV::LRFormulaV(std::string &json_str) : LRFormulaV(Json::parse(json_str, gjson_err)) {}

std::string LRFormulaV::InitVF()
{
    delete vf;
    vf = new WFormula();
//    std::cout << "InitVF\n";
    for (size_t i = 0; i<parameters.names.size(); i++)
        vf->AddConstant(parameters.names[i], parameters.values[i]);

    vf->AddVariable("r");

    int errpos = vf->ParseExpr(expression);
    if (errpos != 1024)
        return("Parsing error at " + std::to_string(errpos));
    if (!vf->Validate())
        return("Validation error: " + vf->GetErrorString());

    ready = true;    
    return std::string("");
}

bool LRFormulaV::isReady() const
{
    return ready;
}

double LRFormulaV::eval(double x, double y, double /*z*/) const
{
    return evalAxial(R(x, y));
}

double LRFormulaV::evalAxial(double r) const
{
    if (!isReady())
        return 0;
//    std::cout << r << std::endl;
//    std::cout << Eigen::ArrayXd::Constant(1, r) << std::endl;
//    std::cout << vf->Eval(Eigen::ArrayXd::Constant(1, r)) << std::endl;
    return vf->Eval(Eigen::ArrayXd::Constant(1, r))[0];
}

// double LRFormulaV::evalDrvX(double x, double y, double /*z*/) const
// {
//     double r = R(x,y);
//     return r < rzerod ? 0 : evalDrv(r)*(x-x0)/r;
// }

// double LRFormulaV::evalDrvY(double x, double y, double /*z*/) const
// {
//     double r = R(x,y);
//     return r < rzerod ? 0 : evalDrv(r)*(y-y0)/r;
// }




bool LRFormulaV::fitData(const std::vector <LRFdata> &data)
{
    std::vector <double> vr, va;

    for (auto d : data) {
        if ( !(inDomain(d.x, d.y) && d.good) )
            continue;
        vr.push_back(R(d.x, d.y));
        va.push_back(d.val);
    }

    // Eigen views of the data (the memory is shared with the vectors above)
    Eigen::Map<Eigen::VectorXd> x(vr.data(), static_cast<Eigen::Index>(vr.size()));
    Eigen::Map<Eigen::VectorXd> y(va.data(), static_cast<Eigen::Index>(va.size()));

    // the current parameters are the starting point
    Eigen::VectorXd p = parameters.AsVector();
    FunctorV functor(x, y, vf);
    return AcceptFit(RunLevenbergMarquardt(functor, p, fit_settings), p);
}

bool LRFormulaV::addData(const std::vector <LRFdata> &data)
{
    if (!h1)
        h1 = new ProfileHist1D(nbins, 0, rmax);

    for (auto d : data) {
        if ( !(inDomain(d.x, d.y) && d.good) )
            continue;
        h1->Fill(R(d.x, d.y), d.val);
    }
    return true;
}

bool LRFormulaV::addDataPy(const std::vector <Vec4data> &data)
{
    if (!h1)
        h1 = new ProfileHist1D(nbins, 0, rmax);

    for (auto d : data) {
        if ( !inDomain(d[0], d[1]) )
            continue;
        h1->Fill(R(d[0], d[1]), d[3]);
    }
    return true;
}

bool LRFormulaV::doFit()
{
    if (!h1 || h1->GetEntriesTotal() == 0. ) {
        error_msg = std::string("FormulaV: No binned data to fit. Call addData() first");
        return false;
    }

    BinnedData1D binned = ExtractBinnedData(h1, nbins);
    Eigen::Index nfilled = binned.x.size();
    Eigen::Map<Eigen::VectorXd> x(binned.x.data(), nfilled);
    Eigen::Map<Eigen::VectorXd> y(binned.mean.data(), nfilled);
    Eigen::Map<Eigen::VectorXd> w(binned.weight.data(), nfilled);

    // the current parameters are the starting point
    Eigen::VectorXd p = parameters.AsVector();
    FunctorVW functor(x, y, w, vf);
    return AcceptFit(RunLevenbergMarquardt(functor, p, fit_settings), p);
}

bool LRFormulaV::AcceptFit(int status, const Eigen::VectorXd &fitted)
{
    fit_status = status;
    if (not FitConverged(status)) {
        error_msg = std::string("FormulaV: LM fit failed with status ") + std::to_string(status);
        return false;
    }
    parameters.SetFromVector(fitted);
    ready = true;
    return true;
}

ProfileHist *LRFormulaV::GetFitHist() const
{
    return h1;
}

void LRFormulaV::ToJsonObject(Json_object &json) const
{
    json["type"] = std::string(type());
    json["rmax"] = rmax;
    json["rmin"] = rmin;
    json["x0"] = x0;
    json["y0"] = y0;

    json["expression"] = expression;
    parameters.WriteJson(json);
}

