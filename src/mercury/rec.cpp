#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "reconstructor.h"
#include "reconstructor_mp.h"

namespace py = pybind11;
using namespace pybind11::literals; 

void init_rec(py::module& m){
// single-event reconstructors: shared methods are bound once on the base classes
    py::class_<Reconstructor>(m, "Reconstructor")
        .def("Version", &Reconstructor::getVersion)

        .def("ProcessEvent", (bool (Reconstructor::*) (std::vector <double> &)) &Reconstructor::ProcessEvent)
        .def("ProcessEvent", (bool (Reconstructor::*) (std::vector <double> &, std::vector <bool> &)) &Reconstructor::ProcessEvent)
        .def("ProcessEvent", (bool (Reconstructor::*) (std::vector <double> &, std::vector <bool> &, std::vector <double> &)) &Reconstructor::ProcessEvent)
        .def("getRecStatus", &Reconstructor::getRecStatus)
        .def("getRecX", &Reconstructor::getRecX)
        .def("getRecY", &Reconstructor::getRecY)

        .def("setCogAbsCutoff", &Reconstructor::setCogAbsCutoff)
        .def("setCogRelCutoff", &Reconstructor::setCogRelCutoff)

        .def("getSumSignal", &Reconstructor::getSumSignal)
        ;

    py::class_<RecMinuit, Reconstructor>(m, "RecMinuit")
        .def("setRMstepX", &RecMinuit::setRMstepX)
        .def("setRMstepY", &RecMinuit::setRMstepY)
        .def("setRMstepZ", &RecMinuit::setRMstepZ)
        .def("setRMstepEnergy", &RecMinuit::setRMstepEnergy)
        .def("setRMmaxFuncCalls", &RecMinuit::setRMmaxFuncCalls)
        .def("setRMmaxIterations", &RecMinuit::setRMmaxIterations)
        .def("setRMtolerance", &RecMinuit::setRMtolerance)
        .def("setMinuitVerbosity", &RecMinuit::setMinuitVerbosity)
        .def("setAutoE", &RecMinuit::setAutoE)
        .def("setFixedZ", &RecMinuit::setFixedZ)
        .def("setFreeZ", &RecMinuit::setFreeZ)

        .def("getGuessX", &RecMinuit::getGuessX)
        .def("getGuessY", &RecMinuit::getGuessY)
        .def("getGuessE", &RecMinuit::getGuessE)
        .def("getDof", &RecMinuit::getDof)
        .def("getRecZ", &RecMinuit::getRecZ)
        .def("getRecE", &RecMinuit::getRecE)
        .def("getRecMin", &RecMinuit::getRecMin)
        .def("getChi2Min", &RecMinuit::getChi2Min)
        .def("getCovXX", &RecMinuit::getCovXX)
        .def("getCovYY", &RecMinuit::getCovYY)
        .def("getCovXY", &RecMinuit::getCovXY)
        .def("setRecAbsCutoff", &RecMinuit::setRecAbsCutoff)
        .def("setRecRelCutoff", &RecMinuit::setRecRelCutoff)
        .def("setRecCutoffRadius", &RecMinuit::setRecCutoffRadius)
        .def("setEnergyCalibration", &RecMinuit::setEnergyCalibration)
        .def("getSumLRF", &RecMinuit::getSumLRF)
        .def("getSumActiveSignal", &RecMinuit::getSumActiveSignal)
        .def("getSumActiveLRF", &RecMinuit::getSumActiveLRF)
        ;

    py::class_<RecCoG, Reconstructor>(m, "RecCoG")
        .def(py::init<std::string &>())
        ;

    py::class_<RecLS, RecMinuit>(m, "RecLS")
        .def(py::init<std::string &, bool>())
        ;

    py::class_<RecML, RecMinuit>(m, "RecML")
        .def(py::init<std::string &>())
        ;

// batch reconstructors, one single-event reconstructor per thread
    py::class_<ReconstructorMP>(m, "ReconstructorMP")
        .def("ProcessEvents", (void (ReconstructorMP::*) (std::vector <std::vector <double> > &)) &ReconstructorMP::ProcessEvents)
        .def("ProcessEvents", (void (ReconstructorMP::*) (std::vector <std::vector <double> > &, std::vector <std::vector <bool> > &)) &ReconstructorMP::ProcessEvents)
        .def("ProcessEvents", (void (ReconstructorMP::*) (std::vector <std::vector <double> > &, std::vector <std::vector <bool> > &, std::vector <std::vector <double> > &)) &ReconstructorMP::ProcessEvents)

        .def("getRecStatus", &ReconstructorMP::getRecStatus)
        .def("getRecX", &ReconstructorMP::getRecX)
        .def("getRecY", &ReconstructorMP::getRecY)

        .def("setCogAbsCutoff", &ReconstructorMP::setCogAbsCutoff)
        .def("setCogRelCutoff", &ReconstructorMP::setCogRelCutoff)
        ;

    py::class_<RecMinuitMP, ReconstructorMP>(m, "RecMinuitMP")
        .def("setRMstepX", &RecMinuitMP::setRMstepX)
        .def("setRMstepY", &RecMinuitMP::setRMstepY)
        .def("setRMstepZ", &RecMinuitMP::setRMstepZ)
        .def("setRMstepEnergy", &RecMinuitMP::setRMstepEnergy)
        .def("setRMmaxFuncCalls", &RecMinuitMP::setRMmaxFuncCalls)
        .def("setRMmaxIterations", &RecMinuitMP::setRMmaxIterations)
        .def("setRMtolerance", &RecMinuitMP::setRMtolerance)
        .def("setMinuitVerbosity", &RecMinuitMP::setMinuitVerbosity)
        .def("setAutoE", &RecMinuitMP::setAutoE)
        .def("setFixedZ", &RecMinuitMP::setFixedZ)
        .def("setFreeZ", &RecMinuitMP::setFreeZ)
        .def("getDof", &RecMinuitMP::getDof)
        .def("getRecZ", &RecMinuitMP::getRecZ)
        .def("getRecE", &RecMinuitMP::getRecE)
        .def("getRecMin", &RecMinuitMP::getRecMin)
        .def("getChi2Min", &RecMinuitMP::getChi2Min)
        .def("getCovXX", &RecMinuitMP::getCovXX)
        .def("getCovYY", &RecMinuitMP::getCovYY)
        .def("getCovXY", &RecMinuitMP::getCovXY)
        .def("setRecAbsCutoff", &RecMinuitMP::setRecAbsCutoff)
        .def("setRecRelCutoff", &RecMinuitMP::setRecRelCutoff)
        .def("setRecCutoffRadius", &RecMinuitMP::setRecCutoffRadius)
        .def("setEnergyCalibration", &RecMinuitMP::setEnergyCalibration)
        ;

    py::class_<RecCoG_MP, ReconstructorMP>(m, "RecCoG_MP")
        .def(py::init<std::string &, int>())
        ;

    py::class_<RecLS_MP, RecMinuitMP>(m, "RecLS_MP")
        .def(py::init<std::string &, int, bool>())
        ;

    py::class_<RecML_MP, RecMinuitMP>(m, "RecML_MP")
        .def(py::init<std::string &, int>())
        ;
}
