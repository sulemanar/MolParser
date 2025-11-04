#include "atom.h"
#include <stdexcept>
#include <algorithm>
#include <cmath>

// Constructor with basic properties
Atom::Atom(std::string element, int atomic_number, double x, double y, double z)
    : element_(std::move(element)), atomic_number_(atomic_number), x_(x), y_(y), z_(z),
      charge_(0), isotope_(std::nullopt), implicit_hydrogens_(0) {
    if (atomic_number <= 0) {
        throw std::invalid_argument("Atomic number must be positive");
    }
}

// Constructor with charge
Atom::Atom(std::string element, int atomic_number, double x, double y, double z, int charge)
    : element_(std::move(element)), atomic_number_(atomic_number), x_(x), y_(y), z_(z),
      charge_(charge), isotope_(std::nullopt), implicit_hydrogens_(0) {
    if (atomic_number <= 0) {
        throw std::invalid_argument("Atomic number must be positive");
    }
}

// Constructor with all properties
Atom::Atom(std::string element, int atomic_number, double x, double y, double z, 
           int charge, std::optional<int> isotope, int implicit_hydrogens)
    : element_(std::move(element)), atomic_number_(atomic_number), x_(x), y_(y), z_(z),
      charge_(charge), isotope_(isotope), implicit_hydrogens_(implicit_hydrogens) {
    if (atomic_number <= 0) {
        throw std::invalid_argument("Atomic number must be positive");
    }
}

// Setters (using fluent interface)
Atom& Atom::set_atomic_number(int atomic_number) {
    if (atomic_number <= 0) {
        throw std::invalid_argument("Atomic number must be positive");
    }
    atomic_number_ = atomic_number;
    return *this;
}

// Method to calculate valence electrons based on atomic number
int Atom::get_valence_electrons() const {
    // For main group elements (groups 1-2 and 13-18), the number of valence electrons
    // is generally equal to the group number (with group 18 having 8, except He with 2)
    
    // Hydrogen and Helium (group 1 and 18 respectively)
    if (atomic_number_ == 1) return 1;  // H
    if (atomic_number_ == 2) return 2;  // He
    
    // Period 2 elements (Li to Ne)
    if (atomic_number_ >= 3 && atomic_number_ <= 10) {
        if (atomic_number_ <= 4) return atomic_number_ - 2;  // Li(1), Be(2)
        if (atomic_number_ <= 7) return atomic_number_ - 10 + 14;  // B(3), C(4), N(5), O(6)
        if (atomic_number_ == 8) return 6;  // O
        if (atomic_number_ == 9) return 7;  // F
        if (atomic_number_ == 10) return 8; // Ne
    }
    
    // Period 3 elements (Na to Ar)
    if (atomic_number_ >= 11 && atomic_number_ <= 18) {
        if (atomic_number_ <= 12) return atomic_number_ - 10;  // Na(1), Mg(2)
        if (atomic_number_ <= 18) return atomic_number_ - 18 + 18; // Al(3) to Ar(8)
    }
    
    // Period 4 main group elements (K, Ca, Ga to Kr)
    if (atomic_number_ >= 19 && atomic_number_ <= 36) {
        if (atomic_number_ == 19 || atomic_number_ == 20) return atomic_number_ - 18;  // K(1), Ca(2)
        if (atomic_number_ >= 31 && atomic_number_ <= 36) return atomic_number_ - 36 + 18;  // Ga(3) to Kr(8)
    }
    
    // For elements with atomic numbers beyond 36, use a more general approach
    // This is a simplified periodic table approach
    switch (atomic_number_) {
        case 1: return 1;   // H
        case 2: return 2;   // He
        case 3: case 11: case 19: case 37: case 55: case 87: return 1; // Group 1: Li, Na, K, Rb, Cs, Fr
        case 4: case 12: case 20: case 38: case 56: case 88: return 2; // Group 2: Be, Mg, Ca, Sr, Ba, Ra
        case 5: case 13: case 31: case 49: case 81: return 3;          // Group 13: B, Al, Ga, In, Tl
        case 6: case 14: case 32: case 50: case 82: return 4;          // Group 14: C, Si, Ge, Sn, Pb
        case 7: case 15: case 33: case 51: case 83: return 5;          // Group 15: N, P, As, Sb, Bi
        case 8: case 16: case 34: case 52: case 84: return 6;          // Group 16: O, S, Se, Te, Po
        case 9: case 17: case 35: case 53: case 85: return 7;          // Group 17: F, Cl, Br, I, At
        case 10: case 18: case 36: case 54: case 86: case 118: return 8; // Group 18: Ne, Ar, Kr, Xe, Rn, Og
        default:
            // For transition metals and other elements, use a general rule
            // This is approximate and for more complex cases more sophisticated electron configuration rules would be needed
            return 2; // A common assumption for many transition metals
    }
}