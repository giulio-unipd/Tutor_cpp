/**
*  @author Sacchetto Giulio
*/

#include "Gate.h"

//  --------------------------------------------------------------
//
// 
//                           CONSTRUCTORS
// 
// 
//  --------------------------------------------------------------

/// @note
/// The car counter is initialized to zero.
Gate::Gate(int id, double distance) :   
    id(id), 
    distance(distance),
    cars_counter(0)
{}

//  --------------------------------------------------------------
//
//
//                              GETTERS
//
//
//  --------------------------------------------------------------

const std::unordered_map <std::string, double>& Gate::get_passages() const { return passages; }

double Gate::get_distance() const { return distance; }

int Gate::get_id() const { return id; }

int Gate::get_cars_counter() const { return cars_counter; }


//  --------------------------------------------------------------
//
//
//                              METHODS
//
//
//  --------------------------------------------------------------

/// @details
/// Passages are stored in an unordered map for efficient lookup.
/// If the license plate is already registered, the method does not overwrite
/// the existing entry, ensuring each car passes only once per gate.
void Gate::push_passage(std::string plate, double instant) {
    passages.emplace(plate, instant); 
}

/// @details
/// This method is called by the Tutor system when analyzing violations
/// within a specific time span.
void Gate::increment_car() {
    cars_counter++;
}

/// @details
/// This method searches for a license plate in the passages map.
/// If the plate is not found, it returns -1 to indicate absence.
double Gate::get_instant(std::string plate) {
    auto it = passages.find(plate);
    if (it != passages.end()) {
        return it->second;
    }
    else {
        return -1;  //plate not found
    }
}

/// @details
/// The passages map is not cleared, only the counter is reset.
/// This allows for repeated analysis of the same passage data.
void Gate::reset() {
    cars_counter = 0;
}