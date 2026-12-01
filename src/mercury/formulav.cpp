#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "lrformulav.h"

namespace py = pybind11;
using namespace pybind11::literals; 

void init_formulav(py::module_ &m) {
    py::class_<LRFormulaV, LRF>(m, "LRFormulaV")
        // Constructors
        .def(py::init<double, double, double>(),
            py::arg("x0"), py::arg("y0"), py::arg("rmax"))
//        .def(py::init<const Json &>())
        .def(py::init<std::string &>())

        // Domain & readiness

        // Evaluation
        .def("evalAxial", &LRFormulaV::evalAxial)

        // Spline + JSON
//        .def("getSpline",
//             &LRFormulaV::getSpline,
//             py::return_value_policy::reference_internal)
//        .def("ToJsonObject", &LRFormulaV::ToJsonObject)

        // Setters
        .def("SetOrigin", &LRFormulaV::SetOrigin)
        .def("SetRmin", &LRFormulaV::SetRmin)
        .def("SetRmax", &LRFormulaV::SetRmax)
//        .def("SetParameters", &LRFormulaV::SetParameters)

        // Geometry
        .def("R", &LRFormulaV::R)
        .def("R2", &LRFormulaV::R2)

        // Getters
        .def("GetRmin", &LRFormulaV::GetRmin)
        .def("GetOriginX", &LRFormulaV::GetOriginX)
        .def("GetOriginY", &LRFormulaV::GetOriginY)
//        .def("GetParameters", &LRFormulaV::GetParameters)

//  VFormula-related calls
    // setters
        .def("SetParameter", &LRFormulaV::SetParameter)
        .def("SetExpression", &LRFormulaV::SetExpression)

        // call this to update the virtual machine if parameter names of expression were changed
        .def("InitVF", &LRFormulaV::InitVF)

        // getters
        .def("GetParameter", &LRFormulaV::GetParameter)
        .def("GetParVector", &LRFormulaV::GetParVector)

        // VM-debugging
        .def("GetPrg", &LRFormulaV::GetPrg)
        .def("GetConstMap", &LRFormulaV::GetConstMap)
        .def("GetVarMap", &LRFormulaV::GetVarMap)
        .def("GetOperMap", &LRFormulaV::GetOperMap)
        .def("GetFuncMap", &LRFormulaV::GetFuncMap) 
        .def("GetVersion", &LRFormulaV::GetVersion)
        
        .def("GetJsonString", &LRFormulaV::GetJsonString)
//        .def("GetHist",
//             &LRFormulaV::GetHist,
//             py::return_value_policy::reference_internal)

        // Ratio
//        .def("GetRatio", &LRFormulaV::GetRatio)
        ;
}
