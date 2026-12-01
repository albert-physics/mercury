#ifndef RECONSTRUCTOR_MP_H
#define RECONSTRUCTOR_MP_H

#include <vector>
#include <string>
#include <Eigen/Dense>
//#include "TMath.h"
//#include "Math/Functor.h"
//#include "Minuit2/Minuit2Minimizer.h"
#include "lrmodel.h"
#include "reconstructor.h"

class LRModel;

// Runs one single-event reconstructor per thread over a batch of events
class ReconstructorMP
{
public:
    // kept so existing code still compiles; these build a centre-of-gravity reconstructor
    [[deprecated("use RecCoG_MP, which this constructor builds")]]
    ReconstructorMP(LRModel *lrm, int n_threads);
    [[deprecated("use RecCoG_MP, which this constructor builds")]]
    ReconstructorMP(std::string json_str, int n_threads);
    virtual ~ReconstructorMP();

    void ProcessEvents (std::vector <std::vector <double> > &A);
    void ProcessEvents (std::vector <std::vector <double> > &A, std::vector <std::vector <bool> > &Sat);
    void ProcessEvents (std::vector <std::vector <double> > &A, std::vector <std::vector <bool> > &Sat, std::vector <std::vector <double> > &Guess);

// public interface
public:
    std::vector <int> getRecStatus() {return rec_status;}
    std::vector <int> getDof() {return rec_dof;}
    std::vector <double> getRecX() {return rec_x;}
    std::vector <double> getRecY() {return rec_y;}
    std::vector <double> getRecZ() {return rec_z;}
    std::vector <double> getRecE() {return rec_e;}
    std::vector <double> getRecMin() {return rec_min;}
    std::vector <double> getChi2Min() {return rec_chi2min;}
    std::vector <double> getCovXX() {return cov_xx;}
    std::vector <double> getCovYY() {return cov_yy;}
    std::vector <double> getCovXY() {return cov_xy;}

    void setCogAbsCutoff(double val) {for (auto r : recs) r->setCogAbsCutoff(val);}
    void setCogRelCutoff(double val) {for (auto r : recs) r->setCogRelCutoff(val);}
    void setRecAbsCutoff(double val) {for (auto r : recs) r->setRecAbsCutoff(val);}
    void setRecRelCutoff(double val) {for (auto r : recs) r->setRecRelCutoff(val);}
    void setRecCutoffRadius(double val) {for (auto r : recs) r->setRecCutoffRadius(val);}
    void setEnergyCalibration(double val) {for (auto r : recs) r->setEnergyCalibration(val);}

    void Abort() {abort = true;};
    int getProgress();

// reconstruction result
    std::vector <int> rec_status;         // returned status of reconstruction
    std::vector <double> rec_x;			// reconstructed X position
    std::vector <double> rec_y;			// reconstructed Y position
    std::vector <double> rec_z;			// reconstructed Z position
    std::vector <double> rec_e;           // reconstructed energy
    std::vector <double> rec_min;         // minimum found by reconstruction
    std::vector <double> rec_chi2min;     // chi-squared at the result (not divided by the degrees of freedom)
    std::vector <int> rec_dof;			// degrees of freedom
    std::vector <double> cov_xx;		// variance in x
    std::vector <double> cov_yy;		// variance in y
    std::vector <double> cov_xy;		// covariance xy

// reconstructors, one per thread
    std::vector <Reconstructor*> recs;
    std::vector <int> progress; 
// abort flag
    bool abort = false;

protected:
    ReconstructorMP() {}
    // fills every thread with a centre-of-gravity reconstructor
    void AddCoGThreads(LRModel *lrm, int n_threads);
    void AddCoGThreads(std::string json_str, int n_threads);

private:
    // shared loop for both ProcessEvents versions; Guess is nullptr when no starting points are given
    void ProcessAll(std::vector <std::vector <double> > &A, std::vector <std::vector <bool> > &Sat, std::vector <std::vector <double> > *Guess);
};

class RecCoG_MP : public ReconstructorMP
{
public:
    RecCoG_MP(LRModel *lrm, int n_threads);
    RecCoG_MP(std::string json_str, int n_threads);
};

// Batch reconstructors that fit with Minuit; setters apply to every thread's reconstructor
class RecMinuitMP : public ReconstructorMP
{
public:
    void setRMstepX(double val) {for (RecMinuit *r : minimisers) r->setRMstepX(val);}
    void setRMstepY(double val) {for (RecMinuit *r : minimisers) r->setRMstepY(val);}
    void setRMstepZ(double val) {for (RecMinuit *r : minimisers) r->setRMstepZ(val);}
    void setRMstepEnergy(double val) {for (RecMinuit *r : minimisers) r->setRMstepEnergy(val);}
    void setRMmaxFuncCalls(int val) {for (RecMinuit *r : minimisers) r->setRMmaxFuncCalls(val);}
    void setRMmaxIterations(int val) {for (RecMinuit *r : minimisers) r->setRMmaxIterations(val);}
    void setRMtolerance(double val) {for (RecMinuit *r : minimisers) r->setRMtolerance(val);}
    void setMinuitVerbosity(int val) {for (RecMinuit *r : minimisers) r->setMinuitVerbosity(val);}
    void setAutoE(bool val) {for (RecMinuit *r : minimisers) r->setAutoE(val);}
    void setFixedZ(double val) {for (RecMinuit *r : minimisers) r->setFixedZ(val);}
    void setFreeZ() {for (RecMinuit *r : minimisers) r->setFreeZ();}

protected:
    // registers a thread's reconstructor; the base class owns and deletes it
    void AddMinimiser(RecMinuit *reconstructor);

    std::vector <RecMinuit*> minimisers; // the same objects as recs, with their Minuit interface
};

class RecLS_MP : public RecMinuitMP
{
public:
    RecLS_MP(LRModel *lrm, int n_threads, bool weighted = true);
    RecLS_MP(std::string json_str, int n_threads, bool weighted = true);
};

class RecML_MP : public RecMinuitMP
{
public:
    RecML_MP(LRModel *lrm, int n_threads);
    RecML_MP(std::string json_str, int n_threads);
}; 

#endif // RECONSTRUCTOR_MP_H
