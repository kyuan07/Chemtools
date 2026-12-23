#include <emscripten/bind.h>
#include "molar_mass.hpp"
#include "concentration.hpp"
#include "mass.hpp"
#include "ww_to_mol.hpp"
#include "ww_to_volume.hpp"
#include "stock_densities.hpp"
#include <exception>
#include <string>

struct Result { bool ok; double value; std::string error; };

Result safe_molar_mass(std::string f) {
    try { return {true, molar_mass(f), ""}; }
    catch (const std::exception& e) { return {false, 0, e.what()}; }
}

Result safe_concentration(std::string f, std::string m, std::string V) {
    try { return {true, concentration(f, m, V), ""}; }
    catch (const std::exception& e) {return {(false), 0, e.what()}; }
}

Result safe_mass(std::string f, std::string c, std::string V) {
    try { return {true, mass(V, f, c), ""}; }
    catch (const std::exception& e) {return {(false), 0, e.what()}; }
}

Result safe_ww_to_volume(std::string f, double p, double rho, std::string c, std::string V) {
    try { 
        return {
            true, ww_to_volume(f, p, rho, c, V), ""
        }; 
        }
    catch (const std::exception& e) {return {(false), 0, e.what()}; }
}

Result safe_ww_to_mol(std::string f, double p, double rho) {
    try { return {true, ww_to_mol(f, rho, p), ""}; }
    catch (const std::exception& e) {return {(false), 0, e.what()}; }
}

Result safe_get_density(std::string f, double p) {
    try { return {true, get_density(f, p), ""}; }
    catch (const std::exception& e) {return {(false), 0, e.what()}; }
}

EMSCRIPTEN_BINDINGS(chemtools){
    emscripten::value_object<Result>("Result")
    .field("ok", &Result::ok)
    .field("value", &Result::value)
    .field("error", &Result::error);
    
    emscripten::function("molarMass", &safe_molar_mass);
    emscripten::function("concentration", &safe_concentration);
    emscripten::function("mass", &safe_mass);
    emscripten::function("wwToMol", &safe_ww_to_mol);
    emscripten::function("wwToVolume", &safe_ww_to_volume);
    emscripten::function("lookupDensity",&safe_get_density);
} 