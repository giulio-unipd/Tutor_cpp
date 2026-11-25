
/**
*   @author Sacchetto Giulio
*/

#ifndef CAR_H
#define CAR_H
#include <string>
#include <vector>


//--------------------------------------------------------------
//
//                      STRUCTURES
//
//--------------------------------------------------------------

///@struct SpeedSegment
///@brief Struct that represents a speed segment

///@param speed Speed in km/h
///@param duration Duration in seconds

//structure that represents a speed segment
struct SpeedSegment
{
    int speed;     // km/h
    int duration;  // seconds
};

///@struct Car
///@brief Struct that represents the characteristics of a vehicle

//structure that represents the characteristics of a car
struct Car
{
    std::string plate;             // plate format AB 123 CD
    int entry_junction;           // access junction    
    int exit_junction;            // exit junction
    double start_time;            // departure time in seconds
    std::vector<SpeedSegment> speed_profile; // speed profile
};
///@param plate License plate
///@param entry_junction Index of the entry junction
///@param exit_junction Index of the exit junction
///@param start_time Start time in seconds
///@param speed_profile Vector of SpeedSegment representing the speed profile
#endif //CAR_H