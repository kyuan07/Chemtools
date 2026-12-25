#include "molar_mass.hpp"
#include "mass.hpp"
#include <istream>
#include <stdexcept>
#include <string>
#include <iostream>
#include <print>
#include "units_helper.hpp"
#include <cctype>

double mass(const std::string& f, const std::string& c, const std::string& V){
    std::string conc = c;
    double n = si_units(conc, "M") * si_units(V, "L");
    return n * molar_mass(f);
}

void run_mass(){
    std::print("Formula: ");
    std::string f;
    std::string c;
    std::string V;
    std::cin >> f;
    std::print("Concentration (Default unit: M): ");
    std::getline(std::cin >> std::ws, c);
    c = add_default_unit(c, "M");
    if (std::stod(c)<=0) throw std::out_of_range("Concentration must be nonzero");
    std::print("Volume (Default unit: L): ");
    std::getline(std::cin >> std::ws, V);
    V = add_default_unit(V, "L");
    if (std::stod(V)<=0) throw std::out_of_range("Volume must be nonzero");
    std::println("Mass of {} needed for {} of a {} solution: {:.3f}g", f, V, c, mass(f, c, V));
}