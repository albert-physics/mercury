#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "lrf.h"
#include "lrfradial.h"
#include "axial.h"
#include "formula1.h"
#include "formulav.h"
#include "formulaxy.h"
#include "lrm.h"
#include "rec.h"

namespace py = pybind11;
using namespace pybind11::literals; 

//void init_LRFaxial(py::module_ &m) {
PYBIND11_MODULE(_mercury, m) {

    // methods every LRF type has, inherited by the LRF classes bound below
    py::class_<LRF>(m, "LRF")
        .def("clone",
            [](const LRF &self) {
                return self.clone();
            },
            py::return_value_policy::take_ownership)
        .def("inDomain", (bool (LRF::*) (double, double, double) const) &LRF::inDomain,
             py::arg("x"), py::arg("y"), py::arg("z") = 0.0)
        .def("isReady", &LRF::isReady)
        .def("getRmax", &LRF::getRmax)
        .def("eval", (double (LRF::*) (double, double, double) const) &LRF::eval,
             py::arg("x"), py::arg("y"), py::arg("z") = 0.0)
        .def("evalDrvX", (double (LRF::*) (double, double, double) const) &LRF::evalDrvX,
             py::arg("x"), py::arg("y"), py::arg("z") = 0.0)
        .def("evalDrvY", (double (LRF::*) (double, double, double) const) &LRF::evalDrvY,
             py::arg("x"), py::arg("y"), py::arg("z") = 0.0)
        .def("fitData", &LRF::fitData, "data"_a)
        .def("addData", &LRF::addData, "data"_a)
        .def("doFit", &LRF::doFit)
        .def("clearData", &LRF::clearData)
        .def("type", &LRF::type)
        ;

    // geometry shared by the radial LRFs (Axial, Formula1, FormulaV)
    py::class_<RadialLRF, LRF>(m, "RadialLRF")
        .def("SetOrigin", &RadialLRF::SetOrigin)
        .def("SetRmin", &RadialLRF::SetRmin)
        .def("SetRmax", &RadialLRF::SetRmax)
        .def("R", &RadialLRF::R, "x"_a, "y"_a)
        .def("R2", &RadialLRF::R2, "x"_a, "y"_a)
        .def("GetRmin", &RadialLRF::GetRmin)
        .def("GetOriginX", &RadialLRF::GetOriginX)
        .def("GetOriginY", &RadialLRF::GetOriginY)
        ;

    init_axial(m);
    auto m_formula = m.def_submodule("formula", "formula");
    init_formula1(m_formula);
    init_formulav(m_formula);
    init_formulaxy(m_formula);

    auto m_lrm = m.def_submodule("lrm", "lrm");
    init_lrm(m_lrm);

    auto m_rec = m.def_submodule("rec", "rec");
    init_rec(m_rec);

}