#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/eigen.h>

#include "lrformulaxy.h"

namespace py = pybind11;
using namespace pybind11::literals; 

void init_formulaxy(py::module_ &m) {
    py::class_<LRFormulaXY, LRF>(m, "LRFormulaXY")
        // Constructors
        .def(py::init<double, double, double, double>(),
            py::arg("xmin"), py::arg("xmax"), py::arg("ymin"), py::arg("ymax"))
//        .def(py::init<const Json &>())
        .def(py::init<std::string &>())

        // Domain & readiness

        // Evaluation

        // Data fitting
        .def("addDataPy", &LRFormulaXY::addDataPy)
        .def_readwrite("qtol", &LRFormulaXY::qtol)
        .def_readwrite("fvec", &LRFormulaXY::fvec)
        .def_readwrite("fjac", &LRFormulaXY::fjac)

        // Spline + JSON
//        .def("getSpline",
//             &LRFormulaXY::getSpline,
//             py::return_value_policy::reference_internal)
//        .def("ToJsonObject", &LRFormulaXY::ToJsonObject)

//  VFormula-related calls
    // setters
        .def("SetParameter", &LRFormulaXY::SetParameter)
        .def("SetExpression", &LRFormulaXY::SetExpression)

        // call this to update the virtual machine if parameter names of expression were changed
        .def("InitVF", &LRFormulaXY::InitVF)

        // getters
        .def("GetParameter", &LRFormulaXY::GetParameter)
        .def("GetParVector", &LRFormulaXY::GetParVector)

        // VM-debugging
        .def("GetPrg", &LRFormulaXY::GetPrg)
        .def("GetConstMap", &LRFormulaXY::GetConstMap)
        .def("GetVarMap", &LRFormulaXY::GetVarMap)
        .def("GetOperMap", &LRFormulaXY::GetOperMap)
        .def("GetFuncMap", &LRFormulaXY::GetFuncMap) 
        .def("GetVersion", &LRFormulaXY::GetVersion)
        
        .def("GetJsonString", &LRFormulaXY::GetJsonString)
//        .def("GetHist",
//             &LRFormulaXY::GetHist,
//             py::return_value_policy::reference_internal)

        // Ratio
//        .def("GetRatio", &LRFormulaXY::GetRatio)
        ;
}
