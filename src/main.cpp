#include <iostream>
#include <print>
#include "molar_mass.hpp"
#include "concentration.hpp"
#include "mass.hpp"
#include <stdexcept>
#include "ww_to_mol.hpp"
#include "ww_to_volume.hpp"

int main(){
    while (true){
        std::println("====Chemtools v.0.0.1====");
        std::println("1) Molar Mass");
        std::println("2) Concentration from Mass");
        std::println("3) Mass from Concentration");
        std::println("4) Molarity from Weight Percentage");
        std::println("5) Volume from Weight Percentage and Concentration");
        std::println("0) Quit");
        std::print("> ");
        int choice;
        if (!(std::cin >> choice)){std::println("Not a character");}
        try{
            switch (choice) {
                case 0: return 0;
                case 1: run_molar_mass(); break;
                case 2: run_concentration(); break;
                case 3: run_mass(); break;
                case 4: run_ww_to_mol(); break;
                case 5: run_ww_to_volume(); break;
                default: std::println("Invalid input");
            }
        } catch (const std::invalid_argument&){
            std::println("ERROR: Expected a number");
        } catch (const std::out_of_range& e){
            std::println("ERROR: {}", e.what());
        } catch (const std::exception& e){
            std::println("ERROR: {}", e.what());
        }
    }
}