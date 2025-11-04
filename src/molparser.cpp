#include "molparser.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <ranges>  // C++20 feature available in C++23
#include <algorithm> // For std::ranges algorithms

namespace MolParser {

    void Molecule::add_atom(std::string element, double x, double y, double z) {
        // For simplicity assigned a default atomic number based on common elements
        int atomic_number = 0;
        if (element == "H") atomic_number = 1;
        else if (element == "C") atomic_number = 6;
        else if (element == "N") atomic_number = 7;
        else if (element == "O") atomic_number = 8;
        else if (element == "S") atomic_number = 16;
        else if (element == "P") atomic_number = 15;
        else if (element == "F") atomic_number = 9;
        else if (element == "Cl") atomic_number = 17;
        else if (element == "Br") atomic_number = 35;
        else if (element == "I") atomic_number = 53;
        // Add more elements as needed
        
        atoms.emplace_back(std::move(element), atomic_number, x, y, z);
    }
    
    void Molecule::add_atom(std::string element, int atomic_number, double x, double y, double z) {
        atoms.emplace_back(std::move(element), atomic_number, x, y, z);
    }

    std::expected<std::unique_ptr<Molecule>, std::string> SDFParser::parse(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return std::unexpected<std::string>("Could not open file: " + filename);
        }

        std::string name;
        std::getline(file, name); // First line is molecule name
        
        auto molecule = std::make_unique<Molecule>(std::move(name));

        std::string line;
        bool reading_counts = true;
        bool reading_atoms = false;
        bool reading_bonds = false;
        int atom_count = 0;
        int bond_count = 0;
        
        while (std::getline(file, line)) {
            if (line.length() >= 7 && line.substr(0, 7) == "$$$$") {
                break; // End of molecule record
            }
            
            // Parse the counts line to get atom and bond counts
            if (reading_counts && line.length() >= 6 && line[5] == 'V') {
                // Counts line format: "aaabbccddeeefffhhhiiijjjkkklllmmmnnnooo..."
                // Where aaa is atom count, bbb is bond count
                if (line.length() >= 9) {
                    try {
                        atom_count = std::stoi(line.substr(0, 3));
                        bond_count = std::stoi(line.substr(3, 3));
                    } catch (const std::exception&) {
                        // If parsing fails, continue without atom/bond counts
                    }
                }
                reading_counts = false;
                reading_atoms = true;
                continue;
            }
            
            if (reading_atoms && line.length() >= 34) {
                // Parse atom line: x, y, z, element
                double x = std::stod(line.substr(0, 10));
                double y = std::stod(line.substr(10, 10));
                double z = std::stod(line.substr(20, 10));
                std::string element = line.substr(31, 3);
                
                // Trim whitespace from element
                element.erase(0, element.find_first_not_of(" \t"));
                element.erase(element.find_last_not_of(" \t") + 1);
                
                // For simplicity, assign atomic number based on element symbol
                int atomic_number = 0;
                if (element == "H") atomic_number = 1;
                else if (element == "C") atomic_number = 6;
                else if (element == "N") atomic_number = 7;
                else if (element == "O") atomic_number = 8;
                else if (element == "S") atomic_number = 16;
                else if (element == "P") atomic_number = 15;
                else if (element == "F") atomic_number = 9;
                else if (element == "Cl") atomic_number = 17;
                else if (element == "Br") atomic_number = 35;
                else if (element == "I") atomic_number = 53;
                else atomic_number = 6; // Default to carbon if unknown
                
                Atom atom(std::move(element), atomic_number, x, y, z);
                molecule->add_atom(std::move(atom));
            }
            
            // Check for end of atoms (start of bonds or end of atom block)
            if (reading_atoms && atom_count > 0 && molecule->atoms.size() >= static_cast<size_t>(atom_count)) {
                reading_atoms = false;
                reading_bonds = true;
            }
            
            // Parse bond lines (start after M  END or after all atoms are read)
            if (line.length() >= 12 && line.substr(0, 3) == "M  " && line.substr(3, 3) == "END") {
                reading_atoms = false;
                reading_bonds = true;
                continue;
            }
            
            if (reading_bonds && line.length() >= 12 && 
                line.substr(0, 6) == "M  SDB" && 
                line.substr(6, 3) == "OND") {
                // Handle SDBOND format (if present)
                // Skip for now
            } else if (reading_bonds && line.length() >= 12 && 
                      line.substr(0, 6) == "M  ") {
                // Process bond lines in M  format
                if (line.substr(3, 3) == "BST") {
                    // Bond stereo data - skip for now
                } else if (line.substr(3, 3) == "END") {
                    // End of bond block
                    reading_bonds = false;
                } else if (line.substr(3, 3) == "BON") {
                    // Bond data
                    if (line.length() >= 12) {
                        try {
                            int atom1 = std::stoi(line.substr(6, 3)) - 1; // Convert to 0-based index
                            int atom2 = std::stoi(line.substr(9, 3)) - 1; // Convert to 0-based index
                            int bond_type = std::stoi(line.substr(12, 3));
                            
                            Bond::Type bondType = Bond::Type::SINGLE;
                            switch (bond_type) {
                                case 1: bondType = Bond::Type::SINGLE; break;
                                case 2: bondType = Bond::Type::DOUBLE; break;
                                case 3: bondType = Bond::Type::TRIPLE; break;
                                case 4: bondType = Bond::Type::AROMATIC; break;
                                default: bondType = Bond::Type::UNKNOWN; break;
                            }
                            
                            if (atom1 >= 0 && atom2 >= 0 && 
                                static_cast<size_t>(atom1) < molecule->atoms.size() && 
                                static_cast<size_t>(atom2) < molecule->atoms.size()) {
                                molecule->add_bond(atom1, atom2, bondType);
                            }
                        } catch (const std::exception&) {
                            // Ignore malformed bond lines
                        }
                    }
                }
            } else if (reading_bonds && line.length() >= 7 && line[0] != 'M' && 
                      std::isdigit(line[0]) && std::isdigit(line[1]) && std::isdigit(line[2])) {
                // Handle old format bond line: (a1)(a2)(type)(stereo)
                // Example: "  1  2  1  0" - atoms 1 and 2, single bond, no stereo
                if (line.length() >= 9) {
                    try {
                        int atom1 = std::stoi(line.substr(0, 3)) - 1; // Convert to 0-based index
                        int atom2 = std::stoi(line.substr(3, 3)) - 1; // Convert to 0-based index
                        int bond_type = std::stoi(line.substr(6, 3));
                        
                        Bond::Type bondType = Bond::Type::SINGLE;
                        switch (bond_type) {
                            case 1: bondType = Bond::Type::SINGLE; break;
                            case 2: bondType = Bond::Type::DOUBLE; break;
                            case 3: bondType = Bond::Type::TRIPLE; break;
                            case 4: bondType = Bond::Type::AROMATIC; break;
                            default: bondType = Bond::Type::UNKNOWN; break;
                        }
                        
                        if (atom1 >= 0 && atom2 >= 0 && 
                            static_cast<size_t>(atom1) < molecule->atoms.size() && 
                            static_cast<size_t>(atom2) < molecule->atoms.size()) {
                            molecule->add_bond(atom1, atom2, bondType);
                        }
                    } catch (const std::exception&) {
                        // Ignore malformed bond lines
                    }
                }
            }
        }
        
        return molecule;
    }

    void Molecule::add_bond(size_t atom1_index, size_t atom2_index, Bond::Type type) {
        bonds.emplace_back(atom1_index, atom2_index, type);
    }

    std::unique_ptr<Parser> create_sdf_parser() {
        return std::make_unique<SDFParser>();
    }

} // namespace MolParser