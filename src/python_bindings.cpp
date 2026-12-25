#include <nanobind/nanobind.h>
#include <nanobind/stl/string.h>
#include <nanobind/stl/optional.h>
#include "molar_mass.hpp"
#include "concentration.hpp"
#include "mass.hpp"
#include "ww_to_mol.hpp"
#include "ww_to_volume.hpp" 
#include "stock_densities.hpp"

namespace  nb = nanobind;
using namespace nb::literals;

NB_MODULE(_core, m){
    m.def("molar_mass", &molar_mass, "formula"_a, "Calculate Molar Mass");
    m.def("mass_to_concentration", &concentration, "formula"_a, "mass"_a, "volume"_a,
    "Calculate concentration From Mass");
    m.def("concentration_to_mass", &mass, "formula"_a, "concentration"_a, "volume"_a,
    "Calculate Mass From concentration");
    m.def("ww_to_mol", &ww_to_mol, "formula"_a, "percentage"_a, "density"_a,
    "Calculate Molarity From w/w Percentage");
    m.def("ww_to_volume", &ww_to_volume, "formula"_a, "percentage"_a, "density"_a, "concentration"_a, "volume"_a,
    "Calculate Volume of a w/w Percentage Needed for a Solution");
    m.def("get_density", &get_density, "formula"_a, "percentage"_a, "Lookup Density of a Grade in the Database");
    m.def("_set_density_path", &set_density_path, "path"_a);
}
