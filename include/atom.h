#ifndef ATOM_H
#define ATOM_H

#include <string>
#include <optional>
#include <concepts>

/**
 * @brief Represents an atom in a molecular structure
 * 
 * The Atom class stores properties of an atom including its element symbol,
 * atomic number, 3D coordinates, charge, isotope, and implicit hydrogens count.
 */
class Atom {
public:
    // Constructor with basic properties
    Atom(std::string element, int atomic_number, double x, double y, double z);
    
    // Constructor with charge
    Atom(std::string element, int atomic_number, double x, double y, double z, int charge);
    
    // Constructor with all properties
    Atom(std::string element, int atomic_number, double x, double y, double z, 
         int charge, std::optional<int> isotope, int implicit_hydrogens = 0);

    // Getters with const-correctness
    const std::string& get_element() const { return element_; }
    int get_atomic_number() const { return atomic_number_; }
    double get_x() const { return x_; }
    double get_y() const { return y_; }
    double get_z() const { return z_; }
    double get_x_coord() const { return x_; }  // Alternative name for clarity
    double get_y_coord() const { return y_; }
    double get_z_coord() const { return z_; }
    int get_charge() const { return charge_; }
    std::optional<int> get_isotope() const { return isotope_; }
    int get_implicit_hydrogens() const { return implicit_hydrogens_; }

    // Setters using PImpl idiom and fluent interface
    Atom& set_element(std::string element) { element_ = std::move(element); return *this; }
    Atom& set_atomic_number(int atomic_number);
    Atom& set_coordinates(double x, double y, double z) { x_ = x; y_ = y; z_ = z; return *this; }
    Atom& set_x(double x) { x_ = x; return *this; }
    Atom& set_y(double y) { y_ = y; return *this; }
    Atom& set_z(double z) { z_ = z; return *this; }
    Atom& set_charge(int charge) { charge_ = charge; return *this; }
    Atom& set_isotope(std::optional<int> isotope) { isotope_ = isotope; return *this; }
    Atom& set_implicit_hydrogens(int implicit_hydrogens) { implicit_hydrogens_ = implicit_hydrogens; return *this; }

    // Method to calculate valence electrons based on atomic number
    int get_valence_electrons() const;

    // Get coordinates as a tuple-like structure
    std::tuple<double, double, double> get_coordinates() const { return {x_, y_, z_}; }
    void get_coordinates(double& x, double& y, double& z) const { x = x_; y = y_; z = z_; }

private:
    std::string element_;
    int atomic_number_;
    double x_, y_, z_;
    int charge_;
    std::optional<int> isotope_;
    int implicit_hydrogens_;
};

#endif // ATOM_H