#ifndef BOND_H
#define BOND_H

#include "atom.h"
#include <memory>
#include <cstddef>
#include <compare> // for C++20 spaceship operator

/**
 * @brief Represents a chemical bond between two atoms in a molecular structure
 * 
 * The Bond class stores information about a connection between two atoms, including
 * the bond type and stereochemistry.
 */
class Bond {
public:
    // Enum class for bond types
    enum class Type {
        SINGLE,
        DOUBLE,
        TRIPLE,
        AROMATIC,
        UNKNOWN
    };

    // Enum class for bond stereochemistry
    enum class Stereo {
        NONE,
        UP,
        DOWN,
        CIS,
        TRANS
    };

    // Constructor with atom indices and bond type
    Bond(size_t atom1_index, size_t atom2_index, Type bond_type = Type::SINGLE);

    // Constructor with atom indices, bond type, and stereochemistry
    Bond(size_t atom1_index, size_t atom2_index, Type bond_type, Stereo stereochemistry);

    // Getters with inline implementations
    size_t get_atom1_index() const { return atom1_index_; }
    size_t get_atom2_index() const { return atom2_index_; }
    Type get_bond_type() const { return bond_type_; }
    Stereo get_stereochemistry() const { return stereochemistry_; }

    // Setters using fluent interface
    Bond& set_atom1_index(size_t index) { atom1_index_ = index; return *this; }
    Bond& set_atom2_index(size_t index) { atom2_index_ = index; return *this; }
    Bond& set_bond_type(Type type) { bond_type_ = type; return *this; }
    Bond& set_stereochemistry(Stereo stereo) { stereochemistry_ = stereo; return *this; }

    // Convenience methods to check bond type
    bool isSingle() const { return bond_type_ == Type::SINGLE; }
    bool isDouble() const { return bond_type_ == Type::DOUBLE; }
    bool isTriple() const { return bond_type_ == Type::TRIPLE; }
    bool isAromatic() const { return bond_type_ == Type::AROMATIC; }

    // Equality operators
    bool operator==(const Bond& other) const = default; // Use C++20 default implementation

    // C++20 spaceship operator for ordering
    std::strong_ordering operator<=>(const Bond& other) const = default;

private:
    size_t atom1_index_;
    size_t atom2_index_;
    Type bond_type_;
    Stereo stereochemistry_;
};

#endif // BOND_H