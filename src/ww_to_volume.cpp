#include "ww_to_mol.hpp"
#include <stdexcept>
#include <string>
#include <iostream>
#include <print>
#include "stock_densities.hpp"
#include "units_helper.hpp"
#include <format>

double ww_to_volume(const std::string f, const double& percentage, double rho, const std::string& c, const std::string& V){
    double target_concentration = si_units(c, "M");
    double start_concentration = ww_to_mol(f, rho, percentage);
    return si_units(V, "L") * target_concentration / start_concentration * 1000;
}

void run_ww_to_volume(){
    std::print("Formula: ");
    std::string f;
    std::cin >> f;

    std::print("Percentage (without percent symbol): ");
    double percentage;
    std::cin >> percentage;
    if (percentage <= 0 || percentage > 100) throw std::runtime_error(std::format("Percentage must be between 0 and 100"));
    double rho = ask_density(f, percentage);

    std::print("Target concentration (Default unit: M): ");
    std::string c;
    std::getline(std::cin >> std::ws, c);
    c = add_default_unit(c, "M");
    if (si_units(c, "M") <= 0) throw std::runtime_error(std::format("Target concentration must be nonzero"));
    if (si_units(c, "M") > ww_to_mol(f, rho, percentage)) throw std::runtime_error(std::format("Target concentration higher than the stock concentration ({:.3f}M)", ww_to_mol(f, rho, percentage)));
    
    std::print("Target volume (Default unit: L): ");
    std::string V;
    std::getline(std::cin >> std::ws, V);
    if (std::stod(V)<=0) throw std::out_of_range("Volume must be nonzero");
    V = add_default_unit(V, "L");

    std::println("Volume of {}% {} needed to make {} of a {} solution: {:.2f}mL", percentage, f, V, c, ww_to_volume(f, percentage, rho, c, V));
}