#ifndef LRFAXIAL3D_H
#define LRFAXIAL3D_H

#include "lrfradial.h"

class Bspline2d;
class BSfit2D;

// Radial LRF with z dependence: a 2D B-spline in (compressed) radius and (compressed) z
class LRFaxial3d : public RadialLRF
{
public:
    LRFaxial3d(double rmax, int nint, double zmin, double zmax, int nintz);
    LRFaxial3d(const Json &json);
    LRFaxial3d(std::string &json_str);    
    ~LRFaxial3d();

    virtual LRFaxial3d* clone() const;

    virtual bool inDomain(double x, double y, double z) const;
    virtual bool isValid () const {return bs2r;}
    virtual bool isReady () const;
    int getNint() const {return nint;}
    int getNintZ() const {return nintz;}
    virtual double eval(double x, double y, double z) const;
    virtual double evalraw(double x, double y, double z) const;
    virtual double evalDrvX(double x, double y, double z) const;
    virtual double evalDrvY(double x, double y, double z) const;

    virtual bool fitData(const std::vector <LRFdata> &data);
    virtual bool addData(const std::vector <LRFdata> &data);
    virtual bool doFit();
    virtual void clearData();

    const Bspline2d *getSpline() const;
    virtual std::string type() const { return std::string("Axial3D"); }
    virtual void ToJsonObject(Json_object &json) const;

    void SetCompZ(Compress1d *compress);  // takes ownership; nullptr removes z compression
    double RhoZ(double z) const; // compression transform of Z
    void SetForcedZSlope(int val) {z_slope = val;}

    ProfileHist *GetHist();

// histogram compared by LRF::GetRatio
    ProfileHist *GetFitHist() const override;

protected:
    // a new radius range or compression needs a new (empty) spline
    void OnRadialRangeChanged() override;
    BSfit2D *InitFit();    

private:
    int nint = 0;       // radial intervals
    int nintz = 0;      // z intervals
    int z_slope = 0;
    Bspline2d *bs2r = nullptr; 	// 2D spline
    BSfit2D *bs2fit = nullptr;     // object used in fitting
    Compress1d *compress_z = nullptr; // optional Z compression
    bool ready = false;
};

#endif // LRFAXIAL3D_H
