#include <gtest/gtest.h>
#include "molparser.h"
#include "atom.h"
#include "bond.h"
#include <memory>
#include <fstream>
#include <sstream>

// Test the Molecule class
TEST(MoleculeTest, Constructor) {
    MolParser::Molecule mol("TestMol");
    EXPECT_EQ(mol.name, "TestMol");
    EXPECT_EQ(mol.atom_count(), 0);
    EXPECT_EQ(mol.bond_count(), 0);
}

TEST(MoleculeTest, AddAtom) {
    MolParser::Molecule mol("TestMol");
    mol.add_atom("C", 6, 1.0, 2.0, 3.0);
    
    EXPECT_EQ(mol.atom_count(), 1);
    EXPECT_EQ(mol.atoms[0].get_element(), "C");
    EXPECT_EQ(mol.atoms[0].get_atomic_number(), 6);
    EXPECT_DOUBLE_EQ(mol.atoms[0].get_x(), 1.0);
    EXPECT_DOUBLE_EQ(mol.atoms[0].get_y(), 2.0);
    EXPECT_DOUBLE_EQ(mol.atoms[0].get_z(), 3.0);
}

TEST(MoleculeTest, AddAtomFromObject) {
    MolParser::Molecule mol("TestMol");
    Atom atom("O", 8, 4.0, 5.0, 6.0);
    mol.add_atom(std::move(atom));
    
    EXPECT_EQ(mol.atom_count(), 1);
    EXPECT_EQ(mol.atoms[0].get_element(), "O");
    EXPECT_EQ(mol.atoms[0].get_atomic_number(), 8);
    EXPECT_DOUBLE_EQ(mol.atoms[0].get_x(), 4.0);
    EXPECT_DOUBLE_EQ(mol.atoms[0].get_y(), 5.0);
    EXPECT_DOUBLE_EQ(mol.atoms[0].get_z(), 6.0);
}

// Test the Atom class
TEST(AtomTest, BasicConstructor) {
    Atom atom("C", 6, 1.0, 2.0, 3.0);
    
    EXPECT_EQ(atom.get_element(), "C");
    EXPECT_EQ(atom.get_atomic_number(), 6);
    EXPECT_DOUBLE_EQ(atom.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(atom.get_y(), 2.0);
    EXPECT_DOUBLE_EQ(atom.get_z(), 3.0);
    EXPECT_EQ(atom.get_charge(), 0);
    EXPECT_FALSE(atom.get_isotope().has_value());
    EXPECT_EQ(atom.get_implicit_hydrogens(), 0);
}

TEST(AtomTest, ConstructorWithCharge) {
    Atom atom("N", 7, 1.0, 2.0, 3.0, -1);
    
    EXPECT_EQ(atom.get_element(), "N");
    EXPECT_EQ(atom.get_atomic_number(), 7);
    EXPECT_DOUBLE_EQ(atom.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(atom.get_y(), 2.0);
    EXPECT_DOUBLE_EQ(atom.get_z(), 3.0);
    EXPECT_EQ(atom.get_charge(), -1);
    EXPECT_FALSE(atom.get_isotope().has_value());
    EXPECT_EQ(atom.get_implicit_hydrogens(), 0);
}

// Test the Bond class
TEST(BondTest, BasicConstructor) {
    Bond bond(0, 1, Bond::Type::SINGLE);
    
    EXPECT_EQ(bond.get_atom1_index(), 0);
    EXPECT_EQ(bond.get_atom2_index(), 1);
    EXPECT_EQ(bond.get_bond_type(), Bond::Type::SINGLE);
    EXPECT_EQ(bond.get_stereochemistry(), Bond::Stereo::NONE);
}

TEST(BondTest, ConstructorWithStereochemistry) {
    Bond bond(2, 3, Bond::Type::DOUBLE, Bond::Stereo::UP);
    
    EXPECT_EQ(bond.get_atom1_index(), 2);
    EXPECT_EQ(bond.get_atom2_index(), 3);
    EXPECT_EQ(bond.get_bond_type(), Bond::Type::DOUBLE);
    EXPECT_EQ(bond.get_stereochemistry(), Bond::Stereo::UP);
}

TEST(BondTest, SettersAndGetters) {
    Bond bond(0, 0, Bond::Type::SINGLE);
    
    bond.set_atom1_index(5);
    EXPECT_EQ(bond.get_atom1_index(), 5);
    
    bond.set_atom2_index(10);
    EXPECT_EQ(bond.get_atom2_index(), 10);
    
    bond.set_bond_type(Bond::Type::TRIPLE);
    EXPECT_EQ(bond.get_bond_type(), Bond::Type::TRIPLE);
    
    bond.set_stereochemistry(Bond::Stereo::CIS);
    EXPECT_EQ(bond.get_stereochemistry(), Bond::Stereo::CIS);
}

TEST(BondTest, BondTypeMethods) {
    Bond single_bond(0, 1, Bond::Type::SINGLE);
    Bond double_bond(0, 1, Bond::Type::DOUBLE);
    Bond triple_bond(0, 1, Bond::Type::TRIPLE);
    Bond aromatic_bond(0, 1, Bond::Type::AROMATIC);
    
    EXPECT_TRUE(single_bond.isSingle());
    EXPECT_FALSE(single_bond.isDouble());
    EXPECT_FALSE(single_bond.isTriple());
    EXPECT_FALSE(single_bond.isAromatic());
    
    EXPECT_FALSE(double_bond.isSingle());
    EXPECT_TRUE(double_bond.isDouble());
    EXPECT_FALSE(double_bond.isTriple());
    EXPECT_FALSE(double_bond.isAromatic());
    
    EXPECT_FALSE(triple_bond.isSingle());
    EXPECT_FALSE(triple_bond.isDouble());
    EXPECT_TRUE(triple_bond.isTriple());
    EXPECT_FALSE(triple_bond.isAromatic());
    
    EXPECT_FALSE(aromatic_bond.isSingle());
    EXPECT_FALSE(aromatic_bond.isDouble());
    EXPECT_FALSE(aromatic_bond.isTriple());
    EXPECT_TRUE(aromatic_bond.isAromatic());
}

TEST(BondTest, EqualityOperators) {
    Bond bond1(0, 1, Bond::Type::SINGLE);
    Bond bond2(1, 0, Bond::Type::SINGLE);  // Same atoms, different order
    Bond bond3(0, 2, Bond::Type::SINGLE);  // Different second atom
    Bond bond4(0, 1, Bond::Type::DOUBLE);  // Same atoms, different type
    
    EXPECT_TRUE(bond1 == bond2);  // Same atoms in different order should be equal
    EXPECT_FALSE(bond1 == bond3); // Different atoms
    EXPECT_FALSE(bond1 == bond4); // Same atoms but different type
    
    EXPECT_FALSE(bond1 != bond2); // Same atoms in different order
    EXPECT_TRUE(bond1 != bond3);  // Different atoms
    EXPECT_TRUE(bond1 != bond4);  // Same atoms but different type
}

TEST(MoleculeTest, AddBond) {
    MolParser::Molecule mol("TestMol");
    mol.add_atom("C", 6, 0.0, 0.0, 0.0);
    mol.add_atom("O", 8, 1.0, 0.0, 0.0);
    
    EXPECT_EQ(mol.atom_count(), 2);
    EXPECT_EQ(mol.bond_count(), 0);
    
    mol.add_bond(0, 1, Bond::Type::SINGLE);
    EXPECT_EQ(mol.bond_count(), 1);
    
    const auto& bond = mol.bonds[0];
    EXPECT_EQ(bond.get_atom1_index(), 0);
    EXPECT_EQ(bond.get_atom2_index(), 1);
    EXPECT_EQ(bond.get_bond_type(), Bond::Type::SINGLE);
}

TEST(MoleculeTest, AddBondObject) {
    MolParser::Molecule mol("TestMol");
    mol.add_atom("C", 6, 0.0, 0.0, 0.0);
    mol.add_atom("O", 8, 1.0, 0.0, 0.0);
    
    Bond bond(0, 1, Bond::Type::DOUBLE, Bond::Stereo::TRANS);
    mol.add_bond(std::move(bond));
    
    EXPECT_EQ(mol.bond_count(), 1);
    
    const auto& bond_ref = mol.bonds[0];
    EXPECT_EQ(bond_ref.get_atom1_index(), 0);
    EXPECT_EQ(bond_ref.get_atom2_index(), 1);
    EXPECT_EQ(bond_ref.get_bond_type(), Bond::Type::DOUBLE);
    EXPECT_EQ(bond_ref.get_stereochemistry(), Bond::Stereo::TRANS);
}

TEST(AtomTest, ConstructorWithAllProperties) {
    Atom atom("O", 8, 1.0, 2.0, 3.0, -2, std::make_optional(16), 1);
    
    EXPECT_EQ(atom.get_element(), "O");
    EXPECT_EQ(atom.get_atomic_number(), 8);
    EXPECT_DOUBLE_EQ(atom.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(atom.get_y(), 2.0);
    EXPECT_DOUBLE_EQ(atom.get_z(), 3.0);
    EXPECT_EQ(atom.get_charge(), -2);
    EXPECT_TRUE(atom.get_isotope().has_value());
    EXPECT_EQ(atom.get_isotope().value(), 16);
    EXPECT_EQ(atom.get_implicit_hydrogens(), 1);
}

TEST(AtomTest, SettersAndGetters) {
    Atom atom("H", 1, 0.0, 0.0, 0.0);
    
    atom.set_element("S");
    EXPECT_EQ(atom.get_element(), "S");
    
    atom.set_atomic_number(16);
    EXPECT_EQ(atom.get_atomic_number(), 16);
    
    atom.set_coordinates(5.0, 6.0, 7.0);
    EXPECT_DOUBLE_EQ(atom.get_x(), 5.0);
    EXPECT_DOUBLE_EQ(atom.get_y(), 6.0);
    EXPECT_DOUBLE_EQ(atom.get_z(), 7.0);
    
    atom.set_charge(2);
    EXPECT_EQ(atom.get_charge(), 2);
    
    atom.set_isotope(std::make_optional(32));
    EXPECT_TRUE(atom.get_isotope().has_value());
    EXPECT_EQ(atom.get_isotope().value(), 32);
    
    atom.set_implicit_hydrogens(3);
    EXPECT_EQ(atom.get_implicit_hydrogens(), 3);
}

TEST(AtomTest, ValenceElectrons) {
    Atom h_atom("H", 1, 0.0, 0.0, 0.0);  // Hydrogen
    EXPECT_EQ(h_atom.get_valence_electrons(), 1);
    
    Atom c_atom("C", 6, 0.0, 0.0, 0.0);  // Carbon
    EXPECT_EQ(c_atom.get_valence_electrons(), 4);
    
    Atom o_atom("O", 8, 0.0, 0.0, 0.0);  // Oxygen
    EXPECT_EQ(o_atom.get_valence_electrons(), 6);
    
    Atom na_atom("Na", 11, 0.0, 0.0, 0.0);  // Sodium
    EXPECT_EQ(na_atom.get_valence_electrons(), 1);
    
    Atom cl_atom("Cl", 17, 0.0, 0.0, 0.0);  // Chlorine
    EXPECT_EQ(cl_atom.get_valence_electrons(), 7);
}

TEST(AtomTest, Coordinates) {
    Atom atom("C", 6, 1.5, 2.5, 3.5);
    
    double x, y, z;
    atom.get_coordinates(x, y, z);
    
    EXPECT_DOUBLE_EQ(x, 1.5);
    EXPECT_DOUBLE_EQ(y, 2.5);
    EXPECT_DOUBLE_EQ(z, 3.5);
}

// Test the SDF Parser
TEST(SDFParserTest, CreateParser) {
    auto parser = MolParser::create_sdf_parser();
    EXPECT_NE(parser, nullptr);
}

// Test with a simple SDF content
TEST(SDFParserTest, ParseSimpleMolecule) {
    // Create a temporary SDF file for testing
    std::string temp_file = "temp_test.sdf";
    std::ofstream file(temp_file);
    file << "TestMol\n";
    file << "  SciTools MolParser\n";
    file << "  3D\n";
    file << "\n";
    file << "  2  1  0  0  0  0  0  0  0  0999 V2000\n";
    file << "    1.0000    2.0000    3.0000 C   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "    4.0000    5.0000    6.0000 O   0  0  0  0  0  0  0  0  0  0  0  0\n";
    file << "  1  2  1  0  0  0  0\n";
    file << "M  END\n";
    file << "$$$$\n";
    file.close();
    
    auto parser = MolParser::create_sdf_parser();
    auto result = parser->parse(temp_file);
    
    ASSERT_TRUE(result.has_value()) << "Parsing failed: " << result.error();
    auto molecule = std::move(result.value());
    
    EXPECT_EQ(molecule->name, "TestMol");
    EXPECT_EQ(molecule->atom_count(), 2);
    
    // Check first atom
    ASSERT_EQ(molecule->atoms[0].get_element(), "C");
    EXPECT_EQ(molecule->atoms[0].get_atomic_number(), 6);
    EXPECT_DOUBLE_EQ(molecule->atoms[0].get_x(), 1.0);
    EXPECT_DOUBLE_EQ(molecule->atoms[0].get_y(), 2.0);
    EXPECT_DOUBLE_EQ(molecule->atoms[0].get_z(), 3.0);
    
    // Check second atom
    ASSERT_EQ(molecule->atoms[1].get_element(), "O");
    EXPECT_EQ(molecule->atoms[1].get_atomic_number(), 8);
    EXPECT_DOUBLE_EQ(molecule->atoms[1].get_x(), 4.0);
    EXPECT_DOUBLE_EQ(molecule->atoms[1].get_y(), 5.0);
    EXPECT_DOUBLE_EQ(molecule->atoms[1].get_z(), 6.0);
    
    // Clean up
    std::remove(temp_file.c_str());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}