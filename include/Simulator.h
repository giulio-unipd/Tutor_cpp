/**
*  @author      Semenzato Giulio
*/

#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Highway.h"
#include "Car.h"
#include <string>
#include <vector>
#include <array>

/**
* @class Simulator
* @brief Menages the generation of the Runs.txt and Passages.txt files for the simulation.
*
* The Simulator is responsible for creating vehicles, assigning them random
* speed profiles, simulating their movement along a highway, and producing
* output files describing vehicle runs and gate passages.
*/
class Simulator {

public:

    /**
    * @brief Constructs a Simulator in testing mode.
    *
    * All environment variables are initialized with default values and
    * predefined junctions and gates are used.
    */
    Simulator();

    /**
    * @brief Constructs a Simulator with standard environment variables.
    *
    * @param hw Highway object used for the simulation.
    *
    * @pre The Highway object must be loaded using Highway::loadFromFile().
    */
    Simulator(const Highway& hw);

    /**
    * @brief Constructs a Simulator with custom environment variables.
    *
    * @param hw     Highway object used for the simulation.
    * @param n      Number of cars to generate.
    * @param min_s  Minimum car speed (km/h).
    * @param max_s  Maximum car speed (km/h).
    * @param min_d  Minimum duration of a SpeedSegment (seconds).
    * @param max_d  Maximum duration of a SpeedSegment (seconds).
    * @param min_ti  Minimum time between consecutive car entries (seconds).
    * @param max_ti  Maximum time between consecutive car entries (seconds).
    *
    * @pre The Highway object must be loaded using Highway::loadFromFile(). 
    * @throws std::invalid_argument
    *         If any of the following conditions is violated:
    *         - n == 0
    *         - min_s > max_s
    *         - min_d > max_d
    *         - min_ti > max_ti
    */
    Simulator(const Highway& hw,
              std::size_t n,
              int min_s,
              int max_s,
              int min_d,
              int max_d,
              double min_ti,
              double max_ti);

    /**
    * @brief Runs the traffic simulation.
    *
    * This method generates the cars, simulates their movement along the
    * highway, and writes the output files Runs.txt and Passages.txt.
    */
    void run();

private:

    /**
    * @brief Highway object used in Simulator
    * @note If not passed via the constructor, the object is not used;
    *       instead, TESTING_JUNCTIONS and TESTING_GATES are used.
    */
    Highway HW;

    /**
    * @brief Vector containing the simulator's cars.
    * @invariant CARS.size() == N_CARS.
    * @note CARS is empty until run() is called.
    */
    std::vector<Car> CARS;

    /**
    * @brief Number of cars generated in the simulation.
    * @invariant N_CARS > 0
    * @note Default value: 10000.
    */
    std::size_t N_CARS;

    /**
    * @brief Minimum allowed car speed.
    * @unit km/h
    * @note Default value: 80.
    */
    int MIN_SPEED;

    /**
    * @brief Maximum allowed car speed.
    * @unit km/h
    * @note Default value: 190.
    */
    int MAX_SPEED;

    /**
    * @brief Minimum duration of a speed segment.
    * @unit seconds
    * @note Default value: 300.
    */
    int MIN_DURATION;

    /**
    * @brief Maximum duration of a speed segment.
    * @unit seconds
    * @note Default value: 900.
    */
    int MAX_DURATION;

    /**
    * @brief Minimum time between consecutive car entries.
    * @unit seconds
    * @note Default value: 0.5.
    */
    double MIN_TIME;

    /**
    * @brief Maximum time between consecutive car entries.
    * @unit seconds
    * @note Default value: 9.5.
    */
    double MAX_TIME;

    /**
    * @brief Enables testing mode.
    *
    * When enabled, predefined junction and gate positions are used
    * instead of the data loaded from the Highway object.
    */
    bool TESTING;

    /**
    * @brief Fixed junction positions used in testing mode.
    *
    * Positions are expressed in highway coordinate units and are
    * ordered increasingly.
    */
    const std::array<double, 10> TESTING_JUNCTIONS =
        {2.0, 12.0, 34.0, 85.0, 100.0, 113.0, 128.0, 145.0, 155.0, 171.0};

    /**
    * @brief Fixed gate positions used in testing mode.
    *
    * Each gate position lies between two consecutive testing junctions.
    */
    const std::array<double, 8> TESTING_GATES =
        {5.0, 20.0, 30.0, 41.0, 106.0, 131.0, 153.0, 163.0};

    /**
    * @brief Generates all cars used in the simulation.
    *
    * The generated cars are stored in the CARS member vector.
    */
    void generate_cars();

    /**
    * @brief Generates a random car license plate.
    *
    * The format of the generated plate is "CCNNNCC",
    * where C is an uppercase letter and N is a digit.
    *
    * @return A randomly generated license plate string.
    */
    std::string generate_plate();

    /**
    * @brief Generates a random speed profile for a car.
    *
    * The speed profile is generated based on the entry and exit junctions
    * and consists of multiple SpeedSegment elements.
    *
    * @param in  Index of the entry junction.
    * @param out Index of the exit junction. 
    *
    * @return A vector of SpeedSegment objects describing the speed over time.
    * @pre in >= 0
    * @pre out > in
    */
    std::vector<SpeedSegment> generate_speed_profile(int in, int out);

    /**
    * @brief Computes which gates are located between each pair of junctions.
    *
    * @return A 2D vector where each element contains the indices of gates
    *         located between two consecutive junctions.
    */
    std::vector<std::vector<int>> gate_between_junctions() const;

    /**
    * @brief Computes the time at which a car reaches a given position.
    *
    * @param car The car being evaluated.
    * @param pos Position along the highway.
    *
    * @return Time in seconds at which the car reaches the specified position,
    *         or -1 if the position is outside the car path.
    */
    double time_in_pos(const Car& car, double pos) const;

    /**
    * @brief Writes the simulation run data to Runs.txt.
    * @throws std::runtime_error
    *         If the output file cannot be opened.
    */
    void write_runs();

    /**
    * @brief Writes the gate passage data to Passages.txt.
    * @throws std::runtime_error
    *         If the output file cannot be opened.
    */
    void write_passages();
};

#endif // SIMULATOR_H
