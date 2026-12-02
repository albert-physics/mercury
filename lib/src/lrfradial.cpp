#include "lrfradial.h"
#include "compress.h"
#include "json11.hpp"

#include <algorithm>
#include <string>

RadialLRF::RadialLRF(double x0, double y0, double rmax) :
    x0(x0), y0(y0), rmax(rmax)
{
    InitDomain();
}

RadialLRF::RadialLRF(const RadialLRF &other) : LRF(other)
{
    x0 = other.x0;
    y0 = other.y0;
    rmin = other.rmin;
    rmax = other.rmax;
    rmin2 = other.rmin2;
    rmax2 = other.rmax2;
    compress = other.compress ? other.compress->clone() : nullptr;
    flattop = other.flattop;
    non_increasing = other.non_increasing;
}

RadialLRF::~RadialLRF()
{
    delete compress;
}

void RadialLRF::InitDomain()
{
    rmin2 = rmin*rmin;
    rmax2 = rmax*rmax;
    xmin = x0-rmax;
    xmax = x0+rmax;
    ymin = y0-rmax;
    ymax = y0+rmax;
}

bool RadialLRF::inDomain(double x, double y, double /*z*/) const
{
    double r2 = R2(x, y);
    return (r2 <= rmax2) and (r2 >= rmin2);
}

void RadialLRF::SetOrigin(double x0, double y0)
{
    this->x0 = x0;
    this->y0 = y0;
    InitDomain();
}

void RadialLRF::SetRmin(double rmin)
{
    this->rmin = std::max(rmin, 0.);
    InitDomain();
    OnRadialRangeChanged();
}

void RadialLRF::SetRmax(double rmax)
{
    this->rmax = rmax;
    InitDomain();
    OnRadialRangeChanged();
}

void RadialLRF::SetCompression(Compress1d *compress)
{
    delete this->compress;
    this->compress = compress;
    OnRadialRangeChanged();
}

double RadialLRF::Rho(double r) const
{
    return ( compress ? compress->Rho(r)
                      : r );
}

double RadialLRF::Rho(double x, double y) const
{
    return Rho(R(x, y));
}

double RadialLRF::RhoDrvX(double x, double y) const
{
    double drdx = (x-x0)/R(x, y);
    return ( compress ? compress->RhoDrv(R(x, y))*drdx
                      : drdx );
}

double RadialLRF::RhoDrvY(double x, double y) const
{
    double drdy = (y-y0)/R(x, y);
    return ( compress ? compress->RhoDrv(R(x, y))*drdy
                      : drdy );
}

bool RadialLRF::ReadRadialJson(const Json &json)
{
    if (not json["rmax"].is_number()) {
        json_err = std::string("rmax missing or not a number");
        return false;
    }

    // a missing x0, y0 or rmin defaults to 0, for compatibility with older models
    x0   = json["x0"].number_value();
    y0   = json["y0"].number_value();
    rmin = json["rmin"].number_value();
    rmax = json["rmax"].number_value();
    if (rmax <= rmin) {
        json_err = std::string("rmax <= rmin");
        return false;
    }

    InitDomain();
    return true;
}

void RadialLRF::ReadCompressionAndConstraints(const Json &json)
{
    if (json["compression"].is_object())
        compress = Compress1d::Factory(json["compression"]);
    if (json["constraints"].is_array()) {
        for (const Json &item : json["constraints"].array_items()) {
            std::string name = item.string_value();
            if (name == "non-negative") non_negative = true;
            if (name == "non-increasing") non_increasing = true;
            if (name == "flattop") flattop = true;
        }
    }
}
