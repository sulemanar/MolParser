#include "molparser.h"
#include "atom.h"
#include "bond.h"
#include <iostream>
#include <fstream>
#include <format> // C++23 feature
#include <ranges> // C++20 feature available in C++23

int main() {
    std::cout << "MolParser Advanced Example" << std::endl;
    
    // Create a temporary SDF file to demonstrate parsing (with bonds)
    std::string test_file = "example_molecule.sdf";
    std::ofstream file(test_file);
    file << "Ethanol\n";
    file << "  SciTools MolParser\n";
    file << "  3D\n";
    file << "\n";
    file << "  9  8  0  0  0  0  0  0  0  0999 V2000\n";
    file << "   -0.5370    0.1380    0.0000 C   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "   -1.3180   -0.6020    0.0000 C   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "    0.2440    0.8780    0.0000 O   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "   -0.8050    1.3440    0.9230 H   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "   -0.8050    1.3440   -0.9230 H   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "   -2.0990   -0.1360    0.0000 H   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "   -1.0500   -1.6410    0.0000 H   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "   -1.8520   -0.8700    0.9230 H   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "   -1.8520   -0.8700   -0.9230 H   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "  1  2  1  0  0  0  0\n";  // Bond: atom 1 to atom 2, single bond
    file << "  1  3  1  0  0  0  0\n";  // Bond: atom 1 to atom 3, single bond
    file << "  3  4  1  0  0  0  0\n";  // Bond: atom 3 to atom 4, single bond
    file << "  3  5  1  0  0  0  0\n";  // Bond: atom 3 to atom 5, single bond
    file << "  2  6  1  0  0  0  0\n";  // Bond: atom 2 to atom 6, single bond
    file << "  2  7  1  0  0  0  0\n";  // Bond: atom 2 to atom 7, single bond
    file << "  2  8  1  0  0  0  0\n";  // Bond: atom 2 to atom 8, single bond
    file << "  2  9  1  0  0  0  0\n";  // Bond: atom 2 to atom 9, single bond
    file << "M  END\n";
    file << "$$$$\n";
    file.close();
    
    // Parse the SDF file
    auto parser = MolParser::create_sdf_parser();
    auto result = parser->parse(test_file);
    
    if (!result.has_value()) {
        std::cerr << std::format("Error parsing file: {}\n", result.error());
        return 1;
    }
    
    auto molecule = std::move(result.value());
    
    std::cout << std::format("Parsed molecule: {}\n", molecule->name);
    std::cout << std::format("Number of atoms: {}\n", molecule->atom_count());
    std::cout << std::format("Number of bonds: {}\n", molecule->bond_count());
    
    for (size_t i = 0; i < molecule->atoms.size(); ++i) {
        const auto& atom = molecule->atoms[i];
        std::cout << std::format("Atom {}: {} (Atomic #: {}) at ({}, {}, {})\n",
                  i+1, atom.get_element(), atom.get_atomic_number(),
                  atom.get_x(), atom.get_y(), atom.get_z());
        std::cout << std::format("  Valence electrons: {}\n", atom.get_valence_electrons());
    }
    
    std::cout << "\nBonds in the molecule:" << std::endl;
    for (size_t i = 0; i < molecule->bonds.size(); ++i) {
        const auto& bond = molecule->bonds[i];
        std::cout << std::format("Bond {}: atoms {}-{} ",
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
        
        std::cout << std::format(" ({}-{})\n",
                  molecule->atoms[bond.get_atom1_index()].get_element(),
                  molecule->atoms[bond.get_atom2_index()].get_element());
    }
    
    // Create a new molecule using the Atom and Bond classes directly
    std::cout << "\nCreating benzene with explicit atoms and bonds:" << std::endl;
    MolParser::Molecule benzene("Benzene");
    
    // Add carbon atoms in a hexagonal arrangement using fluent interface
    benzene.add_atom("C", 6, 0.0, 1.4, 0.0)    // Atom 0
         .add_atom("C", 6, 1.2, 0.7, 0.0)      // Atom 1
         .add_atom("C", 6, 1.2, -0.7, 0.0)     // Atom 2
         .add_atom("C", 6, 0.0, -1.4, 0.0)     // Atom 3
         .add_atom("C", 6, -1.2, -0.7, 0.0)    // Atom 4
         .add_atom("C", 6, -1.2, 0.7, 0.0);    // Atom 5
    
    // Add alternating single and double bonds (aromatic character)
    benzene.add_bond(0, 1, Bond::Type::SINGLE)
         .add_bond(1, 2, Bond::Type::DOUBLE)
         .add_bond(2, 3, Bond::Type::SINGLE)
         .add_bond(3, 4, Bond::Type::DOUBLE)
         .add_bond(4, 5, Bond::Type::SINGLE)
         .add_bond(5, 0, Bond::Type::DOUBLE);
    
    // Add hydrogen atoms
    benzene.add_atom("H", 1, 0.0, 2.5, 0.0)    // H on atom 0
         .add_atom("H", 1, 2.1, 1.2, 0.0)      // H on atom 1
         .add_atom("H", 1, 2.1, -1.2, 0.0)     // H on atom 2
         .add_atom("H", 1, 0.0, -2.5, 0.0)     // H on atom 3
         .add_atom("H", 1, -2.1, -1.2, 0.0)    // H on atom 4
         .add_atom("H", 1, -2.1, 1.2, 0.0);    // H on atom 5
    
    // Add bonds from carbon to hydrogen
    benzene.add_bond(0, 6, Bond::Type::SINGLE)  // C0-H
         .add_bond(1, 7, Bond::Type::SINGLE)    // C1-H
         .add_bond(2, 8, Bond::Type::SINGLE)    // C2-H
         .add_bond(3, 9, Bond::Type::SINGLE)    // C3-H
         .add_bond(4, 10, Bond::Type::SINGLE)   // C4-H
         .add_bond(5, 11, Bond::Type::SINGLE);  // C5-H
    
    std::cout << std::format("Benzene has {} atoms and {} bonds\n", 
              benzene.atom_count(), benzene.bond_count());
    
    std::cout << "\nBenzene bonds:" << std::endl;
    for (size_t i = 0; i < benzene.bonds.size(); ++i) {
        const auto& bond = benzene.bonds[i];
        std::cout << std::format("Bond {}: atoms {}-{} ", 
                  i+1, bond.get_atom1_index(), bond.get_atom2_index());
        
        if (bond.isSingle()) std::cout << "SINGLE";
        else if (bond.isDouble()) std::cout << "DOUBLE";
        else if (bond.isTriple()) std::cout << "TRIPLE";
        else if (bond.isAromatic()) std::cout << "AROMATIC";
        else std::cout << "UNKNOWN";
        
        std::cout << std::format(" ({}-{})\n",
                  benzene.atoms[bond.get_atom1_index()].get_element(),
                  benzene.atoms[bond.get_atom2_index()].get_element());
    }
    
    // Clean up the temporary file
    std::remove(test_file.c_str());
    
    return 0;
}