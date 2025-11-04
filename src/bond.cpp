#include "bond.h"

// Constructor with atom indices and bond type
Bond::Bond(size_t atom1_index, size_t atom2_index, Type bond_type)
    : atom1_index_(atom1_index), atom2_index_(atom2_index), 
      bond_type_(bond_type), stereochemistry_(Stereo::NONE) {
}

// Constructor with atom indices, bond type, and stereochemistry
Bond::Bond(size_t atom1_index, size_t atom2_index, Type bond_type, Stereo stereochemistry)
    : atom1_index_(atom1_index), atom2_index_(atom2_index), 
      bond_type_(bond_type), stereochemistry_(stereochemistry) {
}