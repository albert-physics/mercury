#include "lrfaxial.h"
#include "bspline123d.h"
#include "bsfit123.h"
#include "compress.h"
#include "json11.hpp"
#include "profileHist.h"

//#include <iostream>
#include <string>

LRFaxial::LRFaxial(double x0, double y0, double rmax, int nint) :
    RadialLRF(x0, y0, rmax), nint(nint)
{
    bsr = new Bspline1d(rmin, rmax, nint);
}

LRFaxial* LRFaxial::clone() const 
{ 
    LRFaxial *copy = new LRFaxial(*this);
    copy->bsr = bsr ? new Bspline1d(*bsr) : nullptr;
    copy->bsfit = bsfit ? bsfit->clone() : nullptr;
    copy->ready = false;
    return copy;
}

void LRFaxial::OnRadialRangeChanged()
{
    delete bsr;
    bsr = new Bspline1d(Rho(rmin), Rho(rmax), nint);
}

void LRFaxial::SetSpline(Bspline1d *spline) 
{
    delete bsr; 
    bsr = spline;
}

LRFaxial::LRFaxial(const Json &json)
{
    nint = json["nint"].number_value();
    if (not ReadRadialJson(json))
        return;
    ReadCompressionAndConstraints(json);

    if (json["response"]["bspline3"].is_object()) {
        bsr = new Bspline1d(json["response"]["bspline3"]);
        nint = bsr->GetNint();
        ready = bsr->IsReady();
        return;
    } else if (nint < 1) {
        json_err = std::string("LRFaxial: nint is invalid or missing in JSON");
        return;
    } else {
        bsr = new Bspline1d(Rho(rmin), Rho(rmax), nint);
    }
}

LRFaxial::LRFaxial(std::string &json_str) : LRFaxial(Json::parse(json_str, json_err)) {}

LRFaxial::~LRFaxial()
{
    delete bsr;
    delete bsfit;
}

std::vector <double> LRFaxial::GetNodes() const
{
    std::vector <double> nodes = bsr->GetNodes();
    if (compress) 
        for (auto &node : nodes)
            node = compress->Rho2R(node);
    return nodes;
}

bool LRFaxial::isReady() const
{
    return ready;
}

double LRFaxial::eval(double x, double y, double /*z*/) const
{
    return ( isReady() ? bsr->Eval(Rho(x, y))
                       : 0 );
}

double LRFaxial::evalraw(double x, double y, double /*z*/) const
{
    return ( isReady() ? bsr->Eval(x)
                       : 0 );
}

double LRFaxial::evalAxial(double r) const
{
    return isReady() ? bsr->Eval(Rho(r)) : 0;
}

double LRFaxial::evalDrvX(double x, double y, double /*z*/) const
{
    return ( isReady() ? bsr->EvalDrv(Rho(x, y))*RhoDrvX(x, y)
                       : 0 );
}

double LRFaxial::evalDrvY(double x, double y, double /*z*/) const
{
    return ( isReady() ? bsr->EvalDrv(Rho(x, y))*RhoDrvY(x, y)
                       : 0 );
}

BSfit1D *LRFaxial::InitFit()
{
    if (!flattop && !non_negative && !non_increasing)
        return new BSfit1D(bsr);

    ConstrainedFit1D *cf = new ConstrainedFit1D(bsr);
    if (non_increasing) cf->ForceNonIncreasing();
    if (non_negative) cf->ForceNonNegative();
    if (flattop) cf->FixDrvLeft(0.);
    return cf;
}

bool LRFaxial::fitData(const std::vector <LRFdata> &data)
{
    std::vector <double> vr, va;
    bool status;

    for (auto d : data) {
        if ( !(inDomain(d.x, d.y) && d.good) )
            continue;
        vr.push_back(Rho(d.x, d.y));
        va.push_back(d.val);
    }

    BSfit1D *F = InitFit();
    if (binned) {
        F->AddData(vr, va);
        status = F->BinnedFit();
    } else {
        status = F->Fit(vr, va);
    }

    if (status) {
        delete bsr;
        bsr = F->MakeSpline();
        ready = true;
    } 

    delete F;
    return status;
}

bool LRFaxial::addData(const std::vector <LRFdata> &data)
{
    if (!bsfit)
        bsfit = InitFit();

    for (auto d : data) {
        if ( !(inDomain(d.x, d.y) && d.good) )
            continue;
        bsfit->AddData(Rho(d.x, d.y), d.val);
    }
    return true;
}

bool LRFaxial::doFit()
{
    if (!bsfit)
        return false;

    if (bsfit->BinnedFit()) {
        delete bsr;
        bsr = bsfit->MakeSpline();
        ready = true;
        return true;        
    } else {
        return false;
    }
}

void LRFaxial::clearData()
{
    if (bsfit)
        bsfit->ClearData();
}

ProfileHist *LRFaxial::GetHist()
{
    if (!bsfit)
        bsfit = InitFit();

    return bsfit->GetHist(); 
}

ProfileHist *LRFaxial::GetFitHist() const
{
    return bsfit ? bsfit->GetHist() : nullptr;
}

/* double LRFaxial::fitRData(int npts, const double *r, const double *data)
{
    std::vector <double> vr;
    std::vector <double> va;

    for (int i=0; i<npts; i++) {
        vr.push_back(Rho(r[i]));
        va.push_back(data[i]);
    }

    bsr = new Bspline1d(0., Rho(rmax), nint);

    BSfit1D F(bsr);
    if (flattop) F.SetConstraintEven();
    if (non_negative) F.SetConstraintNonNegative();
    if (non_increasing) F.SetConstraintNonIncreasing();

    F.Fit(va.size(), &vr[0], &va[0]);
    valid = bsr->IsReady();
    return F.GetResidual();
} */

// TODO: make it safer (convert into reference?)
const Bspline1d *LRFaxial::getSpline() const
{
    return bsr;
}

void LRFaxial::ToJsonObject(Json_object &json) const
{
    json["type"] = std::string(type());
    json["rmax"] = rmax;
    json["rmin"] = rmin;
    json["x0"] = x0;
    json["y0"] = y0;

    std::vector <std::string> cstr;
    if (non_negative) cstr.push_back("non-negative");
    if (non_increasing) cstr.push_back("non-increasing");
    if (flattop) cstr.push_back("flattop");
    if (cstr.size() > 0)
        json["constraints"] = cstr;

    if (bsr) {
        Json_object json1;
        json1["bspline3"] = bsr->GetJsonObject();
        json["response"] = json1;
    } else {
        json["nint"] = nint;
    }
    
    if (compress) 
        json["compression"] = compress->GetJsonObject();
}
