// Facility.h
// Purpose: Plain record holding one campus facility: ID (stored uppercase), name,
//          building (spelling from buildings.txt), and category.

#ifndef FACILITY_H
#define FACILITY_H

#include <string>

// One accepted facility record. Validation and normalization happen in
// FacilityDatabase::addFacility, not here.
struct Facility {
    std::string id;        // F plus three digits, always uppercase (e.g. "F004")
    std::string name;      // may repeat across facilities
    std::string building;  // spelling taken from buildings.txt
    std::string category;  // spelling kept from the first accepted record
};

#endif // FACILITY_H
