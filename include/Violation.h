/**
*  @author Sacchetto Giulio
*/

#ifndef VIOLATION_H
#define VIOLATION_H

#include <string>

/**
 * @struct Violation
 * @brief Represents a speed violation detected by the Tutor system.
 *
 * This structure stores all relevant information about a vehicle that exceeded
 * the speed limit between two consecutive gates. It includes the vehicle
 * identification, gate information, calculated average speed, and time data.
 */
struct Violation {

    /**
     * @brief License plate of the violating vehicle
     */
    std::string plate;

    /**
     * @brief ID of the starting gate where the vehicle was first detected
     */
    int starting_gate_id;

    /**
     * @brief ID of the final gate where the violation was confirmed
     */
    int final_gate_id;

    /**
     * @brief Calculated average speed in km/h between the two gates
     */
    double avg_speed;

    /**
     * @brief Time in seconds when the vehicle passed the starting gate
     */
    double starting_instant;

    /**
     * @brief Time in seconds when the vehicle passed the final gate
     */
    double final_instant;

    /**
     * @brief Prints the violation details to standard output
     * @note Output includes plate, gates, average speed, and time instants
     */
    void print() const;
    
};

#endif //VIOLATION_H