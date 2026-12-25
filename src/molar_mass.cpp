#include <exception>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <print>
#include <cctype>
#include <stack>
#include <format>
#include "molar_mass.hpp"

namespace{
    const std::map<std::string, double> mass={
        {"H", 1.008},    {"He", 4.0026},  {"Li", 6.94},    {"Be", 9.0122},
        {"B", 10.81},    {"C", 12.011},   {"N", 14.007},   {"O", 15.999},
        {"F", 18.998},   {"Ne", 20.180},  {"Na", 22.990},  {"Mg", 24.305},
        {"Al", 26.982},  {"Si", 28.085},  {"P", 30.974},   {"S", 32.06},
        {"Cl", 35.45},   {"Ar", 39.948},  {"K", 39.098},   {"Ca", 40.078},
        {"Sc", 44.956},  {"Ti", 47.867},  {"V", 50.942},   {"Cr", 51.996},
        {"Mn", 54.938},  {"Fe", 55.845},  {"Co", 58.933},  {"Ni", 58.693},
        {"Cu", 63.546},  {"Zn", 65.38},   {"Ga", 69.723},  {"Ge", 72.630},
        {"As", 74.922},  {"Se", 78.971},  {"Br", 79.904},  {"Kr", 83.798},
        {"Rb", 85.468},  {"Sr", 87.62},   {"Y", 88.906},   {"Zr", 91.224},
        {"Nb", 92.906},  {"Mo", 95.95},   {"Tc", 98},      {"Ru", 101.07},
        {"Rh", 102.91},  {"Pd", 106.42},  {"Ag", 107.87},  {"Cd", 112.41},
        {"In", 114.82},  {"Sn", 118.71},  {"Sb", 121.76},  {"Te", 127.60},
        {"I", 126.90},   {"Xe", 131.29},  {"Cs", 132.91},  {"Ba", 137.33},
        {"La", 138.91},  {"Ce", 140.12},  {"Pr", 140.91},  {"Nd", 144.24},
        {"Pm", 145},     {"Sm", 150.36},  {"Eu", 151.96},  {"Gd", 157.25},
        {"Tb", 158.93},  {"Dy", 162.50},  {"Ho", 164.93},  {"Er", 167.26},
        {"Tm", 168.93},  {"Yb", 173.05},  {"Lu", 174.97},  {"Hf", 178.49},
        {"Ta", 180.95},  {"W", 183.84},   {"Re", 186.21},  {"Os", 190.23},
        {"Ir", 192.22},  {"Pt", 195.08},  {"Au", 196.97},  {"Hg", 200.59},
        {"Tl", 204.38},  {"Pb", 207.2},   {"Bi", 208.98},  {"Po", 209},
        {"At", 210},     {"Rn", 222},     {"Fr", 223},     {"Ra", 226},
        {"Ac", 227},     {"Th", 232.04},  {"Pa", 231.04},  {"U", 238.03},
        {"Np", 237},     {"Pu", 244},     {"Am", 243},     {"Cm", 247},
        {"Bk", 247},     {"Cf", 251},     {"Es", 252},     {"Fm", 257},
        {"Md", 258},     {"No", 259},     {"Lr", 266},     {"Rf", 267},
        {"Db", 268},     {"Sg", 269},     {"Bh", 270},     {"Hs", 269},
        {"Mt", 278},     {"Ds", 281},     {"Rg", 282},     {"Cn", 285},
        {"Nh", 286},     {"Fl", 289},     {"Mc", 290},     {"Lv", 293},
        {"Ts", 294},     {"Og", 294}
    };
}

double molar_mass(const std::string& m) {
    std:: string s;
    int count = 0;
    size_t pos = 1;
    int parpos;
    bool gpend = false;
    std::stack<double> totals;
    double gmass=0;


    auto flush = [&]() {
        //nothing to do
        if (s.empty() && gpend == false) return;
        if (!s.empty() && !mass.contains(s)) throw std::runtime_error(std::format("{} is not a valid element", s)); //parentheses closed
        if (gpend==true){
        //adds the mass of the top layer saved into gmass by the ) branch
        if (count ==0) {totals.top() += gmass;} 
        else {totals.top() += gmass * count;}
        }
        else if (!s.empty() && gpend == false){
        if (!s.empty() && count ==0) {totals.top() += mass.at(s);} 
        else totals.top() += mass.at(s) * count;
        }
        count = 0;
        s.clear();
        gpend = false;
    };
 

    size_t dot = m.find_first_of("*.");
    if (dot != std::string::npos){
        std::string head = m.substr(0, dot);
        std::string tail = m.substr(dot + 1); //kill yourself
        size_t start = 0;      
        if (head.empty()) {throw std::runtime_error(std::format("Formula begins with a hydrate *{}", tail));}
        double total = molar_mass(head);

        while (true){
            size_t sep = tail.find_first_of("*.", start);
            std::string part = tail.substr(start, sep - start);
            
            size_t i = 0;
            int stringmultiplier = 0;

            while (i < part.size() && std::isdigit(static_cast<unsigned char>(part[i]))){
            stringmultiplier = 10 * stringmultiplier + part[i] - '0';
            i++;
            }
            
            if (i == part.size()) {throw std::runtime_error(std::format("Hydrate *{} is empty or only contains coefficient", part));}
            if (stringmultiplier == 0 && part.contains('0')) throw std::runtime_error(std::format("Hydrate not have coefficient zero"));
            if (stringmultiplier == 0) stringmultiplier = 1; 
            total += stringmultiplier * molar_mass(part.substr(i));

            if (sep == std::string::npos) break;
            start = sep + 1;
        }   

       return total;
    }

    totals.push(0);
    for (char c : m){
        unsigned char n = static_cast<unsigned char>(c);

        if (std::isupper(n)){
        //last element and reset
        flush();
        s = c;
        } else if (std::islower(n)) {
        if (s.empty() || count!=0){
            throw std::runtime_error(std::format("Unexpected character {} at position {}", c, pos));
        }
            s += c;
        } else if (std::isdigit(n)) {
            //no closed bracket and no letter before
            if (s.empty() && !gpend) {
                throw std::runtime_error(std::format("Number {} has no preceding element at position {} in {}", c, pos, m));
            }
            count = count*10 + (c-'0');
        } else if (c == '(' || c=='['){
            flush();
            //new layer
            totals.push(0);
            parpos = pos;
        } else if (c == ')' || c == ']'){
            if (totals.size()==1) {
                throw std::runtime_error(std::format("Closing parenthesis found at position {} with no opening parenthesis", pos));
            }
            flush();
            //saves the top layer
            gmass = totals.top();
            if (gmass == 0) {throw std::runtime_error(std::format("Empty parentheses at position {}", pos));}
            //removes the top layer
            totals.pop();
            //sets flag
            gpend=true;
        } else {
            throw std::runtime_error(std::format("Unexpected character {} at position {}", c, pos));
        }
        pos++;
    }
    // add the total of the final element
    flush();
    if (totals.size() != 1) throw std::runtime_error(std::format("Unclosed parenthesis found at position {}", parpos));
    return totals.top();
}

void run_molar_mass() {
    std::print("Formula (give hydrates with * or .): ");
    std::string f;
    std::cin >> f;
    try{
    std::println("Mass of {}: {:.3f}", f, molar_mass(f));
    } catch (const std::exception& e) {
        std::println("ERROR: {}", e.what());
    }
}