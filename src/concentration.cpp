#include <iostream>
#include <print>
#include "concentration.hpp"
#include <stdexcept>
#include <string>
#include "molar_mass.hpp"
#include "units_helper.hpp"

double concentration(const std::string& f, const std::string& m, const std::string& V){
    double moles = si_units(m, "g") / molar_mass(f);
    return moles / si_units(V, "L");
}

void run_concentration(){
    std::print("Formula: ");
    std::string f;
    std::string m;
    std::string V;
    std::cin >> f;
    std::print("Mass (Default unit: g): ");
    std::cin >> m;
    m=add_default_unit(m, "g");
    if (std::stod(m)<0) throw std::out_of_range("Mass must not be negative");
    std::print("Volume (Default unit: L): ");
    std::getline(std::cin >> std::ws, V);
    V = add_default_unit(V, "L");
    if (std::stod(V)<=0) throw std::out_of_range("Volume must be nonzero");
    std::println("Concentration of {} of {} in a {} solution: {:.3f}mol/L", m, f, V, concentration(f, m, V));
}