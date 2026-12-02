#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "lrfaxial.h"

namespace py = pybind11;

void init_axial(py::module_ &m) {

    py::class_<LRFaxial, RadialLRF>(m, "LRFaxial")
        // Constructors
        .def(py::init<double, double, double, int>(),
            py::arg("x0"), py::arg("y0"), py::arg("rmax"), py::arg("nint"))
//        .def(py::init<const Json &>())
        .def(py::init<std::string &>())

        // Parameters
        .def("getNint", &LRFaxial::getNint)
        .def("GetNodes", &LRFaxial::GetNodes)

        // Evaluation
        .def("evalraw", &LRFaxial::evalraw,
             py::arg("x"), py::arg("y"), py::arg("z") = 0.0)
        .def("evalAxial", &LRFaxial::evalAxial)

        // Spline + JSON
//        .def("getSpline",
//             &LRFaxial::getSpline,
//             py::return_value_policy::reference_internal)
//        .def("ToJsonObject", &LRFaxial::ToJsonObject)

        // Setters
//        .def("SetCompression", &LRFaxial::SetCompression)
//        .def("SetSpline", &LRFaxial::SetSpline)
        .def("SetFlatTop", &LRFaxial::SetFlatTop)
        .def("SetNonIncreasing", &LRFaxial::SetNonIncreasing)

        .def("Rho", (double (LRFaxial::*) (double) const ) &LRFaxial::Rho)
        .def("Rho_xy", (double (LRFaxial::*) (double, double) const) &LRFaxial::Rho)
        .def("RhoDrvX", &LRFaxial::RhoDrvX)
        .def("RhoDrvY", &LRFaxial::RhoDrvY)

        // Getters
//        .def("GetHist",
//             &LRFaxial::GetHist,
//             py::return_value_policy::reference_internal)

        // Ratio
//        .def("GetRatio", &LRFaxial::GetRatio)
        ;
}
