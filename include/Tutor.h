/**
*  @author Sacchetto Giulio
*/

#ifndef TUTOR_H
#define TUTOR_H

#include "Gate.h"
#include "Highway.h"
#include "Violation.h"
#include <string>
#include <vector>

/**
* @class Tutor
* @brief Monitors vehicle passages between gates, computes average speed, and detects violations.
*
* The Tutor System is responsible for for monitoring vehicle transits along a highway segment.
* It records passage events at successive gates, 
* associates them with the same vehicle, and computes the average speed over the monitored section. 
* When the calculated average speed exceeds the prescribed limit, 
* the class triggers the issuance of a violation.
*/
class Tutor {

    private:
    
        /**
         * @brief UDT Gate vector
         * @pre Must be initialized through the designated method 
         *       Tutor::load_gates(const Highway* highway)
         */
        std::vector<Gate> gates;

        /**
         * @brief UDT Violation vector
         */
        std::vector<Violation> violations;

        /**
         * @brief Starting instant
         */
        double start_instant;

        /**
         * @brief Final instant
         */
        double final_instant;

        /**
         * @brief Total cars number whose avarage speed is knwown
         */
        int cars_counter_avg;

        /**
         * @brief Avarage speed
         */
        double avg_speed;

        /**
         * @brief Speed limit
         * @note The Tutor constructor sets it to 130 km/h
         */
        const double speed_limit;

        /**
         * @brief Increments the number of violations (tickets)
         */
        void increment_ticket();

        /**
         * @brief Calculates new avarage speed 
         *        and increments the total number of car whose avarage speed is knwown
         * @param speed New speed value to be used for avarage speed calculation
         */
        void avg_speed_update(double speed);

        /**
         * @brief Calculates the avarage speed [Km/h] of a car between two gates
         * @param i Gate number
         * @param t instant of passage
         */
        double car_speed(int i, double t); 

        /**
         * @brief Converts string to double 
         * @param instant absolute (non-relative) time reference
         * 
         * @pre The input must meet the required specifications
         */
        double convert_to_seconds(const std::string& instant);

    public:

        /**
         * @brief Constructs a Tutor object, all variables are initialized to zero
         * @note The speed limit is set to 130 km/h
         */
        Tutor();

        /**
         * @brief Advances the system time to a new instant and analyzes violations
         *
         * @param instant Time instant as a string (format: number or number +'m' for minutes)
         *
         * @throws std::invalid_argument If the new time is not greater than the current time
         *                               or if the format is invalid
         */
        void set_time(const std::string& instant);

        /**
         * @brief Resets the Tutor system to its initial state
         * @note Clears all violations, resets counters, and resets gate statistics
         */
        void reset();

        /**
         * @brief Displays complete system statistics
         * @note Shows gate statistics, average speed, and violation counts
         */
        void stats();

        /**
         * @brief Analyzes vehicle passages to detect speed violations
         * @details Processes all gate passages within the current time span,
         *          calculates average speeds between consecutive gates,
         *          and generates violations when speed limit is exceeded
         */
        void analize_violations();

        /**
         * @brief Initializes the Gate objects vector from a Highway object
         *
         * @param highway Pointer to the Highway object containing gate information
         *
         * @pre The Highway object must be properly initialized
         */
        void load_gates(const Highway* highway);

        /**
         * @brief Loads vehicle passage data from a file
         *
         * @param passages_file Path to the file containing passage records
         *
         * @throws std::runtime_error If the file cannot be opened
         * @note Each line format: gate_id plate instant
         */
        void load_passages(std::string passages_file);

        /**
         * @brief Returns the current final instant of the analysis period
         * @return Final instant in seconds
         */
        double get_final_instant() const;

        /**
         * @brief Returns the overall average speed of analyzed vehicles
         * @return Average speed in km/h
         */
        double get_speed() const;

        /**
         * @brief Displays available commands and usage instructions
         */
        void print_help();

};

#endif //TUTOR_H