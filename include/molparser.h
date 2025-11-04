#ifndef MOLPARSER_H
#define MOLPARSER_H

#include <string>
#include <vector>
#include <memory>
#include <span>     // C++20 feature, available in C++23
#include <expected> // C++23 error handling feature
#include "atom.h"
#include "bond.h"

namespace MolParser {

    // Class to represent a molecule
    class Molecule {
    public:
        std::string name;
        std::vector<Atom> atoms;
        std::vector<Bond> bonds;
        
        Molecule(std::string mol_name) : name(std::move(mol_name)) {}
        
        // Methods with improved efficiency and C++23 features
        Molecule& add_atom(Atom atom) & { atoms.push_back(std::move(atom)); return *this; }  // Fluent interface
        Molecule&& add_atom(Atom atom) && { atoms.push_back(std::move(atom)); return std::move(*this); }  // For chaining
        
        void add_atom(std::string element, double x, double y, double z);  // Keep for backwards compatibility
        void add_atom(std::string element, int atomic_number, double x, double y, double z);
        size_t atom_count() const { return atoms.size(); }
        
        Molecule& add_bond(Bond bond) & { bonds.push_back(std::move(bond)); return *this; }  // Fluent interface
        Molecule&& add_bond(Bond bond) && { bonds.push_back(std::move(bond)); return std::move(*this); }  // For chaining
        
        void add_bond(size_t atom1_index, size_t atom2_index, Bond::Type type = Bond::Type::SINGLE);
        size_t bond_count() const { return bonds.size(); }
    };

    // Parser interface with C++23 error handling
    class Parser {
    public:
        virtual ~Parser() = default;
        virtual std::expected<std::unique_ptr<Molecule>, std::string> parse(const std::string& filename) = 0;
    };

    // SDF file parser implementation
    class SDFParser : public Parser {
    public:
        std::expected<std::unique_ptr<Molecule>, std::string> parse(const std::string& filename) override;
    };

    // Helper function to create a parser
    std::unique_ptr<Parser> create_sdf_parser();

} // namespace MolParser

#endif // MOLPARSER_H