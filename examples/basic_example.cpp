#include "molparser.h"
#include "atom.h"
#include "bond.h"
#include <iostream>
#include <format> // C++23 feature

int main() {
    std::cout << "MolParser Basic Example" << std::endl;
    
    // Create a simple molecule using the new Atom class
    MolParser::Molecule water("Water");
    water.add_atom("O", 8, 0.0, 0.0, 0.0);  // Oxygen
    water.add_atom("H", 1, 0.757, 0.586, 0.0);  // Hydrogen 1
    water.add_atom("H", 1, -0.757, 0.586, 0.0);  // Hydrogen 2
    
    std::cout << std::format("Molecule name: {}\n", water.name);
    std::cout << std::format("Number of atoms: {}\n", water.atom_count());
    
    for (size_t i = 0; i < water.atoms.size(); ++i) {
        const auto& atom = water.atoms[i];
        std::cout << std::format("Atom {}: {} (Atomic #: {}) at ({}, {}, {})\n", 
                  i+1, atom.get_element(), atom.get_atomic_number(), 
                  atom.get_x(), atom.get_y(), atom.get_z());
        std::cout << std::format("  Valence electrons: {}\n", atom.get_valence_electrons());
    }
    
    // Add bonds between atoms using fluent interface
    water.add_bond(0, 1, Bond::Type::SINGLE)  // O-H bond
         .add_bond(0, 2, Bond::Type::SINGLE);  // O-H bond
    
    std::cout << std::format("\nNumber of bonds: {}\n", water.bond_count());
    
    for (size_t i = 0; i < water.bonds.size(); ++i) {
        const auto& bond = water.bonds[i];
        std::cout << std::format("Bond {}: atoms {} and {} with type ", 
                  i+1, bond.get_atom1_index(), bond.get_atom2_index());
        
        switch (bond.get_bond_type()) {
            case Bond::Type::SINGLE:
                std::cout << "SINGLE";
                break;
            case Bond::Type::DOUBLE:
                std::cout << "DOUBLE";
                break;
            case Bond::Type::TRIPLE:
                std::cout << "TRIPLE";
                break;
            case Bond::Type::AROMATIC:
                std::cout << "AROMATIC";
                break;
            case Bond::Type::UNKNOWN:
                std::cout << "UNKNOWN";
                break;
        }
        std::cout << std::endl;
    }
    
    // Create an atom using the Atom class directly
    Atom carbon("C", 6, 1.0, 2.0, 3.0, 0, std::nullopt, 0);
    std::cout << "\nCreated an atom directly:" << std::endl;
    std::cout << std::format("Element: {}\n", carbon.get_element());
    std::cout << std::format("Atomic number: {}\n", carbon.get_atomic_number());
    std::cout << std::format("Coordinates: ({}, {}, {})\n", carbon.get_x(), carbon.get_y(), carbon.get_z());
    std::cout << std::format("Valence electrons: {}\n", carbon.get_valence_electrons());
    
    // Create a bond using the Bond class directly
    Bond co_double_bond(0, 1, Bond::Type::DOUBLE, Bond::Stereo::NONE);
    std::cout << "\nCreated a bond directly:" << std::endl;
    std::cout << std::format("Between atoms: {} and {}\n", 
              co_double_bond.get_atom1_index(), co_double_bond.get_atom2_index());
    std::cout << "Bond type: ";
    if (co_double_bond.isDouble()) {
        std::cout << "DOUBLE";
    } else if (co_double_bond.isSingle()) {
        std::cout << "SINGLE";
    } else if (co_double_bond.isTriple()) {
        std::cout << "TRIPLE";
    } else if (co_double_bond.isAromatic()) {
        std::cout << "AROMATIC";
    } else {
        std::cout << "UNKNOWN";
    }
    std::cout << std::endl;
    
    // Create and use a parser
    auto parser = MolParser::create_sdf_parser();
    std::cout << "\nCreated SDF parser successfully" << std::endl;
    
    return 0;
}