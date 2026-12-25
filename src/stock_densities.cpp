#include <nlohmann/json.hpp>
#include <fstream>
#include <map>
#include <vector>
#include <format>
#include <stdexcept> 
#include <string>
#include "stock_densities.hpp"
#include <cmath>
#include <iostream>
#include <print>
#include <optional>

struct Grade{ double percent; double density; };
using Table = std::map<std::string, std::vector<Grade>>;

Table load(const std::string& path){ //no comments because fuck you future me i hate you kys
    std::ifstream file(path);
    if (!file) throw std::runtime_error(std::format("Can't open file {}", path));
    nlohmann::json data = nlohmann::json::parse(file);
    Table table;
    for (auto& [formula, grades] : data.items()){
        for (auto& g: grades){
            table[formula].push_back({g["percent"], g["density"]});
        }
    }
    return table;
}

static std::string density_path = "data/stock_densities.json";

void set_density_path(const std::string& set_path){
    density_path = set_path;
}

const Table& densities(){
    static Table densities_data = load(density_path);
    return densities_data;
}

std::optional<double> lookup_density(const std::string& f, double percentage){
    auto it = densities().find(f);
    if (it == densities().end()) return std::nullopt;
    for (const Grade& g : it->second){
        if (std::abs(percentage-g.percent)<0.01) return g.density;
    }
    return std::nullopt;
}

double get_density(const std::string& f, double percentage){
    if (auto rho = lookup_density(f, percentage)){
        std::println("Given grade of substance was found in the database - using database density {}g/cm3", *rho);
        return *rho;
    }
    throw std::runtime_error("Grade not in database");
}

double ask_density(const std::string& f, double percentage) {
    try {
        return get_density(f, percentage);
    } catch (const std::runtime_error&) {
        std::print("Given grade of substance was not found in database. Density: ");
        double rho;
        std::cin >> rho;
        return rho;
    }
}