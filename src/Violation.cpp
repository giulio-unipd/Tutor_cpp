/**
*  @author Sacchetto Giulio
*/

#include "Violation.h"
#include <iostream> 
#include <iomanip>


//  --------------------------------------------------------------
//
//
//                              METHODS
//
//
//  --------------------------------------------------------------

/// @details
/// The output format displays the license plate, gate IDs, average speed,
/// and passage times in a human-readable format on the console.
void Violation::print() const {
    std::cout << "\n[VIOLATION]\n"
              << "\tPlate: " << plate << " from gate " << starting_gate_id << " to gate " << final_gate_id << " average speed " << avg_speed << " Km/h." 
              << "\n\tStarting instant: " << starting_instant << " s, final instant: " << final_instant << " s." << std::endl;
}