/**
*  @author Sacchetto Giulio
*
*/

/**
 * @file tutor_main.cpp
 * @brief Main application for the Highway Tutor monitoring system
 *
 * This program provides an interactive command-line interface for the Tutor
 * system. It loads highway configuration and vehicle passage data, then allows
 * users to advance through time and analyze speed violations.
 */

#include "Tutor.h"
#include "Highway.h"
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>

/**
 * @brief Main entry point for the Tutor system application
 *
 * @details
 * The program workflow:
 * 1. Loads highway configuration from Highway.txt
 * 2. Initializes the Tutor system with gates from the highway
 * 3. Loads vehicle passages from Passages.txt
 * 4. Enters an interactive command loop accepting:
 *    - set_time: advance time and analyze violations
 *    - reset: reset the system to initial state
 *    - stats: display statistics
 *    - help: show available commands
 *    - exit/quit: terminate the program
 *
 * @return 0 on success, -1 on error (file loading failure)
 */
int main() {

    // Load highway configuration
    Highway highway;
    if (!highway.loadFromFile(std::string(DATA_DIR) + "Highway.txt")) {
        std::cerr << "Error: unable to load file Highway.txt" << std::endl;
        return -1;
    }

    // Initialize Tutor system
    Tutor tutor;

    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "         SYSTEM TUTOR HIGHWAY" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    std::cout << "\nLoading highway configuration..." << std::endl;

    // Load gates from highway into tutor system
    tutor.load_gates(&highway);
    
    std::cout << "Loading car passages..." << std::endl;
    // Load passage data from file
    try { 
        tutor.load_passages(std::string(DATA_DIR) + "Passages.txt"); 
    }
    catch (const std::exception& e) { 
        std::cerr << "Error: " << e.what() << std::endl; 
        return -1;
    }
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "System ready. Current time: 0 seconds" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    tutor.print_help();
    
    // Track current simulation time
    double currentTime = 0.0;
    std::string command;
    
    // Main command loop
    while (true) {
        std::cout << "\n[t=" << currentTime << "s] > ";
        std::cin >> command;
        
        // Command: set_time - advance simulation time and analyze violations
        if (command == "set_time") {
            std::string time_arg;
            std::cin >> time_arg;
            try { 
                tutor.set_time(time_arg); 
                tutor.analize_violations();
                currentTime = tutor.get_final_instant();
            }
            catch (const std::exception& e) { 
                std::cerr << "Error: " << e.what() << std::endl;
                continue; 
            }
            
        // Command: reset - reset system to initial state
        } else if (command == "reset") {
            std::cout << "\nSystem resetting..." << std::endl;
            tutor.reset();
            currentTime = 0.0;
            //std::cout << "System reset." << std::endl;

        // Command: stats - display system statistics
        } else if (command == "stats") {
            tutor.stats();
            
        // Command: help - show available commands
        } else if (command == "help") {
            tutor.print_help();

        // Command: exit/quit - terminate the program
        } else if (command == "exit" || command == "quit") {
            std::cout << "\nSystem shutting down..." << std::endl;
            break;

        // Unknown command
        } else {
            std::cout << "ERROR: Unknown command. Type 'help'." << std::endl;
        }
    }
    
    return 0;
}