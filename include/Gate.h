/**
*  @author Sacchetto Giulio
*/

#ifndef GATE_H
#define GATE_H

#include <unordered_map>
#include <string>

/**
 * @class Gate
 * @brief Represents a monitoring gate on the highway that records vehicle passages.
 *
 * A Gate object stores its position on the highway and maintains a record of all
 * vehicle passages, associating each license plate with the time of passage.
 * It also tracks the total number of vehicles that passed through during analysis.
 */
class Gate {

    private:

        /**
         * @brief Gate identification number
         * @note Corresponds to the gate number in the highway system
         */
        int id;

        /**
         * @brief Distance in kilometers from the highway starting point
         * @note Used to calculate average speed between consecutive gates
         */
        double distance;

        /**
         * @brief Maps license plates to passage timestamps
         * @note Each plate can appear only once per gate
         */
        std::unordered_map <std::string, double> passages;

        /**
         * @brief Total number of cars that passed through this gate during analysis
         * @note Counter is incremented only when analyzing violations within a time span
         */
        int cars_counter;

    public:

        /**
         * @brief Constructs a Gate object with specified id and distance
         *
         * @param id Gate identification number
         * @param distance Distance in kilometers from the highway starting point
         */
        Gate(int id, double distance);

        /**
         * @brief Returns a constant reference to the passages map
         * @return Const reference to the unordered_map containing plate-time pairs
         */
        const std::unordered_map <std::string, double>& get_passages() const;

        /**
         * @brief Returns the distance of the gate from the starting point
         * @return Distance in kilometers
         */
        double get_distance() const;

        /**
         * @brief Returns the gate identification number
         * @return Gate ID
         */
        int get_id() const;

        /**
         * @brief Returns the number of cars counted during analysis
         * @return Total car counter
         */
        int get_cars_counter() const;

        /**
         * @brief Increments the car counter by one
         * @note Called when a car passage is analyzed within the current time span
         */
        void increment_car();

        /**
         * @brief Retrieves the passage time for a given license plate
         *
         * @param plate License plate to search for
         * @return Passage time in seconds, or -1 if the plate is not found
         */
        double get_instant(std::string plate);

        /**
         * @brief Registers a vehicle passage at this gate
         *
         * @param plate License plate of the vehicle
         * @param instant Time of passage in seconds
         * @note If the plate already exists, the passage is not overwritten
         */
        void push_passage(std::string plate, double instant);

        /**
         * @brief Resets the car counter to zero
         * @note Does not clear the passages map
         */
        void reset();
};

#endif //GATE_H