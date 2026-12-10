/**
*  @author Sacchetto Giulio
*/

#include "Tutor.h"
#include "Highway.h"

#include <charconv>
#include <stdexcept>
#include <fstream>
#include <iostream>
#include <unordered_set>

//  --------------------------------------------------------------
//
// 
//                           CONSTRUCTORS
// 
// 
//  --------------------------------------------------------------

/// @note
/// All time and speed variables are initialized to zero.
/// The speed limit is set to 130 km/h as a constant.
Tutor::Tutor() : 
    start_instant(0),
    final_instant(0),
    cars_counter_avg(0),
    avg_speed(0),
    speed_limit(130.0)
{}

//  --------------------------------------------------------------
//
//
//                              METHODS
//
//
//  --------------------------------------------------------------

//  -------------------------------------------------------------------
//                           TIME MANAGEMENT
//  -------------------------------------------------------------------

/// @details
/// The method converts the input string to seconds, validates that it is
/// greater than the current final instant, and updates the time window.
/// The system then moves from the previous final instant to the new one.
void Tutor::set_time(const std::string& instant) {

    double new_time = convert_to_seconds(instant);

    if (new_time <= final_instant) {
        //std::cout << "ERROR: The specified instant (" << new_time << "s) is earlier or equal to the current instant (" << final_instant << "s)." << std::endl;
        throw std::invalid_argument("New time must be greater than current time");
    }
    start_instant = final_instant;
    final_instant = new_time;
    std::cout << "\nMoving from " << start_instant << "s to " << final_instant << "s..." << std::endl;

}

//  -------------------------------------------------------------------
//                        VIOLATION ANALYSIS
//  -------------------------------------------------------------------

/// @details
/// The algorithm:
/// 1. Iterates through all gates and their recorded passages
/// 2. Filters passages within the current time span
/// 3. For each passage, checks if the same vehicle passed the previous gate
/// 4. Calculates average speed between consecutive gates
/// 5. Issues a violation if speed exceeds the limit
void Tutor::analize_violations() {

    std::string cur_plate;
    double cur_instant, prev_instant, speed;
    //cycle through the gates looking for car passages whithin that time span
    for(size_t i=0; i<gates.size(); i++) {
        //get the passages of i-th gate
        const auto& cur_passages = gates[i].get_passages();
        for(const auto& pair : cur_passages) {
            cur_plate = pair.first;
            cur_instant = pair.second;
            //check whether the car passage occured whithin that time span  
            if(cur_instant > start_instant && cur_instant <= final_instant) {
                gates[i].increment_car();
                //for gates beyond the first:
                if(i>0) {
                    //check whether the same car also passed under the previous gate, and if so, at what instant
                    prev_instant = gates[i-1].get_instant(cur_plate);
                    //if the car also passed under the previous gate, calculate the average speed 
                    if(prev_instant > 0 && prev_instant < cur_instant) {
                        speed = car_speed(i, cur_instant - prev_instant);  //car average speed between gates
                        avg_speed_update(speed);  //overall average speed calculated by the Tutor system
                        //If the average speed exceeds the limit, a violation is issued.
                        if(speed > speed_limit) {
                            Violation v { cur_plate, gates[i-1].get_id(), gates[i].get_id(), speed, prev_instant, cur_instant };
                            v.print(); 
                            violations.push_back(v);
                        }
                    }
                }
            }
        }
    }
}

//  -------------------------------------------------------------------
//                           STATISTICS
//  -------------------------------------------------------------------

/// @details
/// Displays:
/// - Statistics for each gate (cars passed, average cars per minute)
/// - Overall average speed of vehicles
/// - Total number of violations
/// - Number of distinct sanctioned vehicles
void Tutor::stats() {
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "               SYSTEM TUTOR STATISTICS" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    // Statistics for each gate
    std::cout << "\nStatistics for each gate:" << std::endl;
    double total_time_minutes = final_instant / 60.0;
    
    for(size_t i=0; i<gates.size(); i++) {
        int cars = gates[i].get_cars_counter();  // Total number of vehicles passed
        double avg_per_minute = (total_time_minutes > 0) ? cars / total_time_minutes : 0;
        
        std::cout << "  Gate " << gates[i].get_id() 
                  << " (km " << gates[i].get_distance() << "): \t"
                  << cars << " cars passed, \t"
                  << avg_per_minute << " cars/minute" << std::endl;
    }
    
    // Velocità media dei veicoli
    std::cout << "\nAverage speed of vehicles: ";
    if(cars_counter_avg > 0) {
        std::cout << avg_speed << " km/h" << std::endl;
    } else {
        std::cout << "N/A (No vehicles with calculated speed)" << std::endl;
    }
    
    // Numero di veicoli sanzionati
    std::cout << "\nTotal number of violations: " << violations.size() << std::endl;
    
    // Conta i veicoli distinti sanzionati
    std::unordered_set<std::string> unique_plates;
    for(const auto& v : violations) {
        unique_plates.insert(v.plate);
    }
    std::cout << "Number of distinct sanctioned vehicles: " << unique_plates.size() << std::endl;
    std::cout << std::string(60, '=') << std::endl << std::endl;
 }

//  -------------------------------------------------------------------
//                           SYSTEM RESET
//  -------------------------------------------------------------------

/// @details
/// Resets all time variables, counters, and statistics to their initial state.
/// All gate counters are reset and the violations list is cleared.
void Tutor::reset() {

    start_instant = 0;
    final_instant = 0;
    cars_counter_avg = 0;
    avg_speed = 0;
    
    // Reset of all gate counters
    for(size_t i=0; i<gates.size(); i++) {
        gates[i].reset();
    }
    
    // clears the list of violations
    violations.clear();
    
    std::cout << "\nThe system has been reset to its initial state." << std::endl;
}

//  -------------------------------------------------------------------
//                           DATA LOADING
//  -------------------------------------------------------------------

/// @details
/// This method initializes the Gate objects vector by extracting gate
/// information from the Highway object used by the simulator.
/// Each gate is created with its ID and distance from the starting point.
void Tutor::load_gates(const Highway* highway) {
    std::vector<HighwayElement> g = highway->getvectorGates();
    for(size_t i=0; i<highway->getsizeGates(); i++) {
        Gate gate(g[i].id, g[i].distance);      //initialize Gate Object
        gates.push_back(gate);
    }
    //std::cout << "DEBUG: gates.size() after load = " << gates.size() << std::endl;
}

/// @details
/// Reads passage events from the specified file and stores them in the
/// corresponding Gate objects. Each line contains: gate_id, plate, instant.
/// Invalid gate IDs are skipped with a warning message.
void Tutor::load_passages(std::string passages_file) {

    int gate_id;
    std::string plate;
    double instant;
    
    std::ifstream passages(passages_file);
    if(!passages) throw std::runtime_error("Unable to open file");

    while(passages >> gate_id >> plate >> instant) {
        
        // Validate gate_id
        if (gate_id < 1 || gate_id > (int)gates.size()) {
            std::cerr << "Warning: Invalid Gate " << gate_id << "(Plate " << plate << ", Instant " << instant << ") - skipping passage" << std::endl;
            continue;
        }
        
        //store the passage in the corresponding Gate object
        gates[gate_id-1].push_passage(plate, instant);
    }
}

//  -------------------------------------------------------------------
//                           HELPER METHODS
//  -------------------------------------------------------------------

/// @details
/// Updates the cumulative average speed using the formula:
/// new_avg = (old_avg * count + new_speed) / (count + 1)
void Tutor::avg_speed_update(double speed) {
    avg_speed = (avg_speed*cars_counter_avg + speed) / (cars_counter_avg + 1);
    cars_counter_avg++;
}

/// @details
/// Calculates average speed in km/h using the formula:
/// speed = (distance_difference / time_difference) * 3600
/// where distance is in km and time in seconds.
///
/// @param i Index of the current gate
/// @param t Time elapsed between the two consecutive gates (in seconds)
double Tutor::car_speed(int i, double t) { 
    return (gates[i].get_distance() - gates[i-1].get_distance()) * 3600.0 / t; 
}

/// @details
/// Converts a time string to seconds. Accepts two formats:
/// - Plain number: interpreted as seconds (e.g., "100" = 100s)
/// - Number with 'm' suffix: interpreted as minutes (e.g., "5m" = 300s)
///
/// @throws std::invalid_argument If the input is empty, has invalid format,
///                               contains invalid characters, or is negative
/// @throws std::out_of_range If the number is too large
double Tutor::convert_to_seconds(const std::string& instant) {

    if (instant.empty()) throw std::invalid_argument("Empty time value");

    bool is_minutes = false;
    std::string time_str = instant;

    if (time_str.back() == 'm') {
        is_minutes = true;
        time_str.pop_back();
    }

    if (time_str.empty()) throw std::invalid_argument("Missing numeric value");

    double value = 0;

    /* Convert string to double using stod (C++11 compatible)
     */
    size_t pos = 0;
    //value = std::stod(time_str, &pos);
    try {
        value = std::stod(time_str, &pos);
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument("Invalid number format");
    } catch (const std::out_of_range&) {
        throw std::out_of_range("Number too large");
    }
    
    // Check if all characters were consumed
    if (pos != time_str.size()) {
        throw std::invalid_argument("Invalid characters in input");
    }

    if (value < 0) throw std::invalid_argument("Negative time not allowed");

    if(is_minutes) value *= 60;

    return value;
}

//  -------------------------------------------------------------------
//                           USER INTERFACE
//  -------------------------------------------------------------------

/// @details
/// Displays all available commands with their syntax and examples.
void Tutor::print_help() {
    std::cout << "\nAvailable commands:" << std::endl;
    std::cout << "  set_time <instant>  - Sets the system to the specified time instant" << std::endl;
    std::cout << "                        (must be > current instant)" << std::endl;
    std::cout << "                        Format: number (seconds) or number+'m' (minutes)" << std::endl;
    std::cout << "                        Examples: set_time 100  or  set_time 5m" << std::endl;
    std::cout << "  reset               - Resets the system to the initial state" << std::endl;
    std::cout << "  stats               - Shows complete statistics" << std::endl;
    std::cout << "  help                - Shows this message" << std::endl;
    std::cout << "  exit                - Terminates the program" << std::endl;
}

//  -------------------------------------------------------------------
//                           GETTERS
//  -------------------------------------------------------------------

double Tutor::get_final_instant() const { return final_instant; }

double Tutor::get_speed() const { return avg_speed; }