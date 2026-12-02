#ifndef LRFRADIAL_H
#define LRFRADIAL_H

#include <cmath>
#include "lrf.h"

class Compress1d;

// Base for LRFs that depend on the distance r from a centre (x0, y0), defined for rmin <= r <= rmax
class RadialLRF : public LRF
{
public:
    RadialLRF() {}
    RadialLRF(double x0, double y0, double rmax);
    RadialLRF(const RadialLRF &other);
    RadialLRF &operator=(const RadialLRF &other) = delete;
    virtual ~RadialLRF();

    virtual bool inDomain(double x, double y, double z=0.) const override;
    virtual double getRmax() const override { return rmax; }

    // geometry setters; each subclass rebuilds what depends on the range in OnRadialRangeChanged()
    void SetOrigin(double x0, double y0);
    void SetRmin(double rmin);
    void SetRmax(double rmax);
    void SetCompression(Compress1d *compress);  // takes ownership; nullptr removes compression
    void SetFlatTop(bool val) {flattop = val;}
    void SetNonIncreasing(bool val) {non_increasing = val;}

    double R(double x, double y) const {return sqrt((x-x0)*(x-x0)+(y-y0)*(y-y0));}
    double R2(double x, double y) const {return (x-x0)*(x-x0)+(y-y0)*(y-y0);}
    // radius after the optional compression, and its derivatives
    double Rho(double r) const;
    double Rho(double x, double y) const;
    double RhoDrvX(double x, double y) const;
    double RhoDrvY(double x, double y) const;

    double GetRmin() const {return rmin;}
    double GetOriginX() const {return x0;}
    double GetOriginY() const {return y0;}

protected:
    // updates rmin2, rmax2 and the bounding box from the centre and radius range
    void InitDomain();
    // called after the radius range or compression changed
    virtual void OnRadialRangeChanged() {}
    // reads x0, y0, rmin, rmax; returns false and sets json_err if they are unusable
    bool ReadRadialJson(const Json &json);
    // reads the optional "compression" object and the "constraints" list
    void ReadCompressionAndConstraints(const Json &json);

    double x0 = 0., y0 = 0.;    // centre
    double rmin = 0.;           // domain
    double rmax = 0.;           // domain
    double rmin2 = 0.;          // domain, squared
    double rmax2 = 0.;          // domain, squared
    Compress1d *compress = nullptr; // optional radius compression
    bool flattop = false;       // zero derivative at the centre
    bool non_increasing = false;
};

#endif // LRFRADIAL_H
