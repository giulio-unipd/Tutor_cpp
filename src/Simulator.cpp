/**
*  @author      Semenzato Giulio
*/

#include "Highway.h"
#include "Car.h"
#include "Simulator.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <array>
#include <cassert>
#include <stdexcept>


//  --------------------------------------------------------------
//
// 
//                           CONSTRUCTORS
// 
// 
//  --------------------------------------------------------------

/// @note
/// The random number generator is seeded using the current time.
Simulator::Simulator()
    : HW(),
      N_CARS(10000),
      MIN_SPEED(80),
      MAX_SPEED(190),
      MIN_DURATION(300),
      MAX_DURATION(900),
      MIN_TIME(0.5),
      MAX_TIME(10.0),
      TESTING(true)
{
    srand(static_cast<unsigned>(time(nullptr)));
}


/// @note
/// The random number generator is seeded using the current time.
Simulator::Simulator(const Highway& hw)
    : HW(hw),
      N_CARS(10000),
      MIN_SPEED(80),
      MAX_SPEED(190),
      MIN_DURATION(300),
      MAX_DURATION(900),
      MIN_TIME(0.5),
      MAX_TIME(9.5),
      TESTING(false)
{
    srand(static_cast<unsigned>(time(nullptr)));
}


/// @note
/// The random number generator is seeded using the current time.
Simulator::Simulator(const Highway& hw, std::size_t n, int min_s, int max_s, int min_d, int max_d, double min_ti, double max_ti)
    : HW(hw),
      N_CARS(n),
      MIN_SPEED(min_s),
      MAX_SPEED(max_s),
      MIN_DURATION(min_d),
      MAX_DURATION(max_d),
      MIN_TIME(min_ti),
      MAX_TIME(max_ti),
      TESTING(false)
{
    if (n == 0) {
        throw std::invalid_argument("N_CARS must be greater than zero");
    }
    if (min_s > max_s) {
        throw std::invalid_argument("MIN_SPEED must be lower or equal to MAX_SPEED");
    }
    if (min_d > max_d) {
        throw std::invalid_argument("MIN_DURATION must be lower or equal to MAX_DURATION");
    }
    if (min_ti > max_ti) {
        throw std::invalid_argument("MIN_TIME must be lower or equal to MAX_TIME");
    }
    srand(static_cast<unsigned>(time(nullptr)));
}


//  --------------------------------------------------------------
//
//
//                              METHODS
//
//
//  --------------------------------------------------------------



//  -------------------------------------------------------------------
//                           START SIMULATOR
//  -------------------------------------------------------------------


/// @details
/// The simulation workflow is:
/// 1. Car generation
/// 2. Run data export
/// 3. Gate passage export
void Simulator::run(){
    generate_cars();
    write_runs();
    write_passages();
}

//  -------------------------------------------------------------------
//                           CARS GENERATION
//  -------------------------------------------------------------------

/// @details
/// Cars are generated sequentially. Each car entry time is computed as
/// a random delay added to the previous car start time.
/// Entry and exit junctions are randomly selected with exit > entry.
void Simulator::generate_cars(){
    
    std::vector<Car> cars;
    cars.reserve(this->N_CARS);

    // cumulative simulation time
    double time = 0.0;

    // cycle for the creation and initialization of all the cars
    for(std::size_t i = 0; i < this->N_CARS; ++i){

        int entry;
        int exit;
        
        if(TESTING){
            entry = rand()%(this->TESTING_JUNCTIONS.size() - 1);
            exit = entry + 1 + rand()%(this->TESTING_JUNCTIONS.size() - 1 - entry);
        }else{
            entry = rand() % (this->HW.getsizeJunctions() - 1);
            exit = entry + 1 + rand() % (this->HW.getsizeJunctions() - 1 - entry);
        }
        time += this->MIN_TIME + (this->MAX_TIME - this->MIN_TIME) * (double(rand()) / RAND_MAX);

        cars.emplace_back(Car{
            generate_plate(),
            entry,
            exit,
            time,
            generate_speed_profile(entry, exit)
        });
    }

    this->CARS = cars;
}


/// @details
/// Letters are chosen uniformly from 'A' to 'Z' and digits from '0' to '9'.
std::string Simulator::generate_plate(){
    std::string plate;
    
    for(int i = 0; i < 2; i++){
        plate += char('A' + rand()%26); 
    }

    for(int i = 0; i < 3; i++){
        plate += char('0' + rand()%10);
    }

    for(int i = 0; i < 2; i++){
        plate += char('A' + rand()%26); 
    }

    return plate;
}


/// @details
/// The algorithm generates random speed segments until the total traveled
/// distance matches the distance between the entry and exit junctions.
/// If the last segment exceeds the target distance, its duration is
/// shortened to fit exactly.
std::vector<SpeedSegment> Simulator::generate_speed_profile(int in, int out){

    // This function is private and the program guarantees that the conditions hold.
    // Assertions are used only as a safeguard for developers in case of future
    // code modifications.
    assert(in >= 0);
    assert(out > in);
    
    // distance the car has to travel
    double distance;
    if(TESTING){
        distance = this->TESTING_JUNCTIONS[out] - this->TESTING_JUNCTIONS[in];
    }else{
        distance = this->HW.getJunction((out + 1)) - this->HW.getJunction((in + 1));
    }
    
    
    // temporary distance updated at each while cycle
    double tmp_dist = 0.0;
    
    // std::vector that will store all the speed segments of the car
    std::vector<SpeedSegment> speed_profile;

    while(tmp_dist < distance){
        
        int speed = this->MIN_SPEED + rand() % (this->MAX_SPEED - this->MIN_SPEED + 1);

        int duration = this->MIN_DURATION + rand() % (this->MAX_DURATION - this->MIN_DURATION + 1);

        // calculated distance of the segment
        double dist_seg = (static_cast<double>(speed) / 3600.0) * duration;

        // If the target distance is reached, adjust the last segment
        // to match the remaining distance exactly
        if(tmp_dist + dist_seg >= distance){
            double delta_d = distance - tmp_dist;
            duration = (delta_d / speed) * 3600.0;
            speed_profile.push_back(SpeedSegment{
                speed,
                duration
            });
            break;
        }

        // pushed speed segment to the std::vector
        speed_profile.push_back(SpeedSegment{
            speed,
            duration
        });

        // increments the temporary distance with the current calculated segment
        tmp_dist += dist_seg;
    }

    return speed_profile;
}


//  -------------------------------------------------------------------
//                        PASSAGES CALCULATION
//  -------------------------------------------------------------------


/// @details
/// For each pair of consecutive junctions, this method determines which
/// gates are located between them. Gate indices are stored in increasing
/// order and each gate appears exactly once.
std::vector<std::vector<int>> Simulator::gate_between_junctions() const{
    
    std::vector<std::vector<int>> between;

    if(TESTING){

        const std::size_t n_junctions = this->TESTING_JUNCTIONS.size() -1;
        
        between.resize(n_junctions);    // creates n_junctions empty vectors

        std::size_t j = 0;  // gates index

        for (std::size_t i = 0; i < n_junctions; ++i) {

            while ((j < this->TESTING_GATES.size()) && 
                    (this->TESTING_GATES[j] > this->TESTING_JUNCTIONS[i]) && 
                    (this->TESTING_GATES[j] < this->TESTING_JUNCTIONS[i + 1])) {
                between[i].push_back(static_cast<int>(j));
                ++j;
            }
        }


    }else{
        const std::size_t n_junctions = this->HW.getsizeJunctions() -1;
        
        between.resize(n_junctions);    // creates n_junctions empty vectors

        std::size_t j = 0;  // gates index

        for (std::size_t i = 0; i < n_junctions; ++i) {

            while ((j < this->HW.getsizeGates()) && 
                   (this->HW.getGate(j + 1) > this->HW.getJunction(i + 1)) && 
                   (this->HW.getGate(j + 1) < this->HW.getJunction(i + 2))) 
            {
                between[i].push_back(static_cast<int>(j));
                ++j;
            }
        }
    }

    return between;

}


/// @details
/// The car trajectory is simulated segment by segment until the target
/// position is reached. If the position is outside the car path, -1 is returned.
double Simulator::time_in_pos(const Car& car, double pos) const{
    
    double start_pos;
    double finish_pos;

    if(TESTING){
        start_pos = this->TESTING_JUNCTIONS[car.entry_junction];
        finish_pos = this->TESTING_JUNCTIONS[car.exit_junction];
    }else{
        start_pos = this->HW.getJunction(car.entry_junction + 1);
        finish_pos = this->HW.getJunction(car.exit_junction + 1);
    }

    // returns -1 if the car never passed in that position
    if(pos < start_pos || pos > finish_pos){
        return -1;
    }

    double current_pos = start_pos;
    double current_time = car.start_time;

    for (const SpeedSegment& seg : car.speed_profile) {
        double next_pos = current_pos + seg.speed * seg.duration / 3600.0;

        if (next_pos >= pos) {
            return current_time + (pos - current_pos) * 3600.0 / seg.speed;
        }

        current_pos = next_pos;
        current_time += seg.duration;
    }

    return -1;
}


//  -------------------------------------------------------------------
//                           FILE WRITING
//  -------------------------------------------------------------------


void Simulator::write_runs(){

    std::string filepath = std::string(DATA_DIR) + "Runs.txt";

    std::ofstream out(filepath);

    if (!out) {
        throw std::runtime_error("Cannot open output file: " + filepath);
    }

    for (const Car& car : this->CARS) {

        out << car.plate << ' '
            << (car.entry_junction + 1) << ' '
            << (car.exit_junction + 1) << ' '
            << car.start_time << ' ';

        for (std::size_t i = 0; i < car.speed_profile.size(); ++i) {
            const SpeedSegment& seg = car.speed_profile[i];

            out << seg.speed << ' ' << seg.duration;

            if (i + 1 < car.speed_profile.size())
                out << ", ";
        }

        out << '\n';
    }

    out.close();
}


void Simulator::write_passages(){

    std::string filepath = std::string(DATA_DIR) + "Passages.txt";

    std::ofstream out(filepath);

    if (!out) {
        throw std::runtime_error("Cannot open output file: " + filepath);
    }
    
    std::vector<std::vector<int>> gbj = gate_between_junctions();

    for(const Car& car : this->CARS){
        int entry = car.entry_junction;
        int exit = car.exit_junction;

        // cycle for every pair of junction passed by the car
        for(int i = entry; i < exit; ++i){

            // if the pair of junction contains a gate enters the body
            if (gbj[i].size() > 0){
                for(size_t j = 0; j < gbj[i].size(); ++j){
                    
                    int gate = gbj[i][j];
                    double time;
                    
                    if(TESTING){
                        time = time_in_pos(car, this->TESTING_GATES[gate]);
                    }else{
                        time = time_in_pos(car, this->HW.getGate(gate + 1));
                    }

                    out << (gate + 1) << ' '
                        << car.plate << ' '
                        << time << '\n';

                }
            }
        }
    }
}