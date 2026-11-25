/**
*  @author      Semenzato Giulio
*/

/**
 * @file simulator_main.cpp
 * @brief Main application for the highway traffic simulator generation.
 *
 * This file generate a executable that loads the Highway object 
 * from Data/Highway.txt and than starts the simultor to generate 
 * the output files for the tutor executable.
 */

#include "Simulator.h"
#include "Highway.h"
#include <stdexcept>
#include <iostream>
#include <string>

int main() {
    try {

        Highway highway;
        bool loaded = highway.loadFromFile(std::string(DATA_DIR) + "Highway.txt");
        
        // if the Highway.txt file does not satisfy the project requirement
        if (!loaded) {
            throw std::runtime_error("Invalid Highway.txt file: check format and data requirements.");
        }

        Simulator simulator(highway);
        simulator.run();
    
    } catch (const std::exception& e) {
        
        std::cerr << "CRITICAL ERROR: " << e.what() << std::endl;
        return 1;
    
    }

    return 0;
}