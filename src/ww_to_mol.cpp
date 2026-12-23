#include "molar_mass.hpp"
#include "mass.hpp"
#include <stdexcept>
#include <string>
#include <iostream>
#include <print>
#include "units_helper.hpp"
#include <cctype>
#include "ww_to_mol.hpp"
#include <map>
#include <cmath>
#include <cstdlib>
#include <vector>
#include "stock_densities.hpp"
#include <format>

double ww_to_mol(const std::string& f, double rho, const double& percentage){
    return (percentage * rho * 10)/molar_mass(f);
}

void run_ww_to_mol(){
    std::print("Formula: ");
    std::string f;
    std::cin >> f;
    std::print("Percentage (without percent symbol): ");
    double percentage;
    std::cin >> percentage;
    if (percentage<= 0 || percentage > 100) throw std::runtime_error(std::format("Percentage must be between 0 and 100"));
    double rho = ask_density(f, percentage);
    std::println("Molarity of {}% {} with density {}g/cm3: {:.3f}M", percentage, f, rho, ww_to_mol(f, rho, percentage));
}