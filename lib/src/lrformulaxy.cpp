#include "lrformulaxy.h"
#include "json11.hpp"
#include "profileHist.h"

#include "functor.h"
#include "wformula.h"

#include <algorithm>

// Universal functor
// 3 - number of fixed constants in vf
// ToDo: calculate it automatically (probably add this to WFormula)
struct FunctorXY : Functor<double> {
    Eigen::VectorXd x;
    Eigen::VectorXd y;
    Eigen::VectorXd a;
    WFormula *vf;

    FunctorXY(const Eigen::VectorXd& x_, const Eigen::VectorXd& y_, const Eigen::VectorXd& a_, WFormula *vf_)
        : Functor<double>(vf_->GetConstCount()-3, x_.size()), x(x_), y(y_), a(a_), vf(vf_){}

    // Compute residuals: f(p) = model(p) - a
    int operator()(const Eigen::VectorXd& p, Eigen::VectorXd& fvec) const {
        for (size_t i=3; i<vf->GetConstCount(); i++)
            vf->SetConstant(i, p[i-3]);

        fvec = vf->Eval(x.array(), y.array()) - a.array();
        return 0;
    }
};

// Universal functor with weights
struct FunctorXYW : Functor<double> {
    Eigen::VectorXd x;
    Eigen::VectorXd y;
    Eigen::VectorXd a;
    Eigen::VectorXd w;
    WFormula *vf;

    FunctorXYW(const Eigen::VectorXd& x_, const Eigen::VectorXd& y_, const Eigen::VectorXd& a_,
        const Eigen::VectorXd& w_, WFormula *vf_)
        : Functor<double>(vf_->GetConstCount()-1, x_.size()), x(x_), y(y_), a(a_), w(w_), vf(vf_){}

    // Compute weighted residuals: f(p) = (model(p) - a) * sqrt(w)
    int operator()(const Eigen::VectorXd& p, Eigen::VectorXd& fvec) const {
        for (size_t i=3; i<vf->GetConstCount(); i++)
            vf->SetConstant(i, p[i-3]);

        fvec = (vf->Eval(x.array(), y.array()) - a.array()) * sqrt(w.array());
        return 0;
    }
};

LRFormulaXY::LRFormulaXY(double xmin, double xmax, double ymin, double ymax)
{
    this->xmin = xmin; this->xmax = xmax;
    this->ymin = ymin; this->ymax = ymax;
    Init();
    InitVF();
}

LRFormulaXY* LRFormulaXY::clone() const 
{ 
    LRFormulaXY *copy = new LRFormulaXY(*this);
    copy->vf = vf ? new WFormula(*vf) : nullptr;
    return copy;
}

void LRFormulaXY::Init()
{
    double rmax2 = std::max({xmax*xmax+ymax*ymax, xmin*xmin+ymax*ymax, 
                             xmin*xmin+ymin*ymin, xmax*xmax+ymin*ymin});
    rmax = sqrt(rmax2);
    thread_safe = false;
}

LRFormulaXY::LRFormulaXY(const Json &json)
{
    if (!json["xmin"].is_number() || !json["xmax"].is_number() ||
        !json["ymin"].is_number() || !json["ymax"].is_number())
        return;
    xmin = json["xmin"].number_value();
    xmax = json["xmax"].number_value();
    ymin = json["ymin"].number_value();
    ymax = json["ymax"].number_value();
    if (xmax <= xmin || ymax<=ymin)
        return;
    Init();

// x0 or y0 key not present in JSON object defaults to 0
    x0 = json["x0"].number_value();
    y0 = json["y0"].number_value();
    
// get WFormula expression and parameters

    parameters.ReadJson(json);

    if (json["expression"].is_string())
        expression = json["expression"].string_value();

    InitVF();
}

std::string LRFormulaXY::InitVF()
{
    delete vf;
    vf = new WFormula();
    vf -> AddConstant("x0", x0);
    vf -> AddConstant("y0", y0);
//    std::cout << "InitVF\n";
    for (size_t i = 0; i<parameters.names.size(); i++)
        vf->AddConstant(parameters.names[i], parameters.values[i]);

    vf->AddVariable("x");
    vf->AddVariable("y");

    int errpos = vf->ParseExpr(expression);
    if (errpos != 1024)
        return("Parsing error at " + std::to_string(errpos));
    if (!vf->Validate())
        return("Validation error: " + vf->GetErrorString());

    ready = true;    
    return std::string("");
}

LRFormulaXY::LRFormulaXY(std::string &json_str) : LRFormulaXY(Json::parse(json_str, json_err)) {}

LRFormulaXY::~LRFormulaXY()
{
    delete vf;
}

bool LRFormulaXY::isReady() const
{
    return ready;
}

bool LRFormulaXY::inDomain(double x, double y, double /*z*/) const
{
    return x>=xmin && x<=xmax && y>=ymin && y<=ymax;
}

double LRFormulaXY::getRmax() const
{
    return rmax;
}

double LRFormulaXY::eval(double x, double y, double /*z*/) const
{
    if (!isReady())
        return 0;
//    std::cout << r << std::endl;
//    std::cout << Eigen::ArrayXd::Constant(1, r) << std::endl;
//    std::cout << vf->Eval(Eigen::ArrayXd::Constant(1, r)) << std::endl;

    return vf->Eval(Eigen::ArrayXd::Constant(1, x), Eigen::ArrayXd::Constant(1, y))[0];
}



bool LRFormulaXY::fitData(const std::vector <LRFdata> &data)
{
    std::vector <double> vx, vy, va;

    for (auto d : data) {
        if ( !(inDomain(d.x, d.y) &&  d.good) )
            continue;
        vx.push_back(d.x);
        vy.push_back(d.y);
        va.push_back(d.val);
    }

    // Eigen views of the data (the memory is shared with the vectors above)
    Eigen::Map<Eigen::VectorXd> x(vx.data(), static_cast<Eigen::Index>(vx.size()));
    Eigen::Map<Eigen::VectorXd> y(vy.data(), static_cast<Eigen::Index>(vy.size()));
    Eigen::Map<Eigen::VectorXd> a(va.data(), static_cast<Eigen::Index>(va.size()));

    // the current parameters are the starting point
    Eigen::VectorXd p = parameters.AsVector();
    FunctorXY functor(x, y, a, vf);
    return AcceptFit(RunLevenbergMarquardt(functor, p, fit_settings), p);
}

bool LRFormulaXY::addData(const std::vector <LRFdata> &data)
{
    if (!h1)
        h1 = new ProfileHist2D(nbinsx, xmin, xmax, nbinsy, ymin, ymax);

    for (auto d : data) {
        if ( !(inDomain(d.x, d.y) && d.good) )
            continue;
        h1->Fill(d.x, d.y, d.val);
    }
    return true;
}

bool LRFormulaXY::addDataPy(const std::vector <Vec4data> &data){
    if (!h1)
        h1 = new ProfileHist2D(nbinsx, xmin, xmax, nbinsy, ymin, ymax);

    for (auto d : data) {
        if ( !inDomain(d[0], d[1]) )
            continue;
        h1->Fill(d[0], d[1], d[3]);
    }
    return true;
}

bool LRFormulaXY::doFit()
{
    if (!h1 || h1->GetEntriesTotal() == 0. ) {
        error_msg = std::string("FormulaXY: No binned data to fit. Call addData() first");
        return false;
    }

    std::vector<double> vx, vy, va, vw;
    // extract the accumulated binned data from the profile histogram, leaving out empty bins
    for (int ix=0; ix<nbinsx; ix++)
        for (int iy=0; iy<nbinsy; iy++) {
        double w = h1->GetBinEntries(ix, iy);
        if (w > 0.5) {
            vx.push_back(h1->GetBinCenterX(ix));
            vy.push_back(h1->GetBinCenterY(iy));
            va.push_back(h1->GetBinMean(ix, iy));
            vw.push_back(w);
        }
    }

    int nbins = vw.size();
    Eigen::Map<Eigen::VectorXd> x(vx.data(), nbins);
    Eigen::Map<Eigen::VectorXd> y(vy.data(), nbins);
    Eigen::Map<Eigen::VectorXd> a(va.data(), nbins);
    Eigen::Map<Eigen::VectorXd> w(vw.data(), nbins);

    // the current parameters are the starting point
    Eigen::VectorXd p = parameters.AsVector();
    FunctorXYW functor(x, y, a, w, vf);
    qtol = fit_settings.xtol;
    return AcceptFit(RunLevenbergMarquardt(functor, p, fit_settings, &fvec, &fjac), p);
}

bool LRFormulaXY::AcceptFit(int status, const Eigen::VectorXd &fitted)
{
    fit_status = status;
    if (not FitConverged(status)) {
        error_msg = std::string("FormulaXY: LM fit failed with status ") + std::to_string(status);
        return false;
    }
    parameters.SetFromVector(fitted);
    ready = true;
    return true;
}

void LRFormulaXY::ToJsonObject(Json_object &json) const
{
    json["type"] = std::string(type());
    json["xmin"] = xmin;
    json["xmax"] = xmax;
    json["ymin"] = ymin;
    json["ymax"] = ymax;
    json["x0"] = x0;
    json["y0"] = y0;

    json["expression"] = expression;
    parameters.WriteJson(json);
}

ProfileHist *LRFormulaXY::GetFitHist() const
{
    return h1;
}

