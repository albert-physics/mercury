#ifndef LRFAXIAL_H
#define LRFAXIAL_H

#include "lrfradial.h"

class Bspline1d;
class BSfit1D;
class Compress1d;

// Radial LRF whose dependence on (compressed) radius is a 1D B-spline
class LRFaxial : public RadialLRF
{
public:
    LRFaxial(double x0, double y0, double rmax, int nint);
    LRFaxial(const Json &json);
    LRFaxial(std::string &json_str);    
//    LRFaxial(const LRFaxial &obj); // copy constructor
    ~LRFaxial();

    virtual LRFaxial* clone() const;

    virtual bool isValid () const {return bsr;}
    virtual bool isReady () const;
    int getNint() const { return nint; }
    std::vector <double> GetNodes() const;
    virtual double eval(double x, double y, double z=0.) const;
    virtual double evalraw(double x, double y, double z=0.) const;
    double evalAxial(double r) const;
    virtual double evalDrvX(double x, double y, double z=0.) const;
    virtual double evalDrvY(double x, double y, double z=0.) const;
//    double fitRData(int npts, const double *r, const double *data);

    virtual bool fitData(const std::vector <LRFdata> &data);
    virtual bool addData(const std::vector <LRFdata> &data);
    virtual bool doFit();
    virtual void clearData();

    const Bspline1d *getSpline() const;
    virtual std::string type() const { return std::string("Axial"); }
    virtual void ToJsonObject(Json_object &json) const;

// temporary hack to import old LRFs
    void SetSpline(Bspline1d *spline);

    ProfileHist *GetHist();

// histogram compared by LRF::GetRatio
    ProfileHist *GetFitHist() const override;

protected:
    // a new radius range or compression needs a new (empty) spline
    void OnRadialRangeChanged() override;
    BSfit1D *InitFit();

protected:
    int nint;		// intervals
    Bspline1d *bsr = nullptr; 	// spline describing radial dependence

    BSfit1D *bsfit = nullptr;     // object used in fitting

// safeguards
    bool ready = false;
};

#endif // LRFAXIAL_H
