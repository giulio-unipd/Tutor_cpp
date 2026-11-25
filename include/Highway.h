/**
*  @author Sacchetto Giulio
*/
#ifndef HIGHWAY_H
#define HIGHWAY_H

#include <iostream>
#include <string>
#include <vector>


/// @brief Type of highway element: GATE or JUNCTION
///Defines the possible types of elements in the highway configuration.

enum ElementType
{
    GATE, 
    JUNCTION 
};


///@brief Reppresents a single element on the highway: gate or junction
/// @param distance Distance in km from the start of the highway
/// @param id Identification of the gate or junction

struct HighwayElement
{
    double distance; //distance in km from the start of the highway
    int id; //if for the identification of the gate or junction
    ElementType type; //type of element: GATE or JUNCTION
    
    //operator to compare elements by distance
    bool operator<(const HighwayElement& other) const {
        return distance < other.distance;
    }
};


///@class Highway
///@brief Manages th highway configuration, verify and test if the configuration is valid. 
///
///It loads the highway configuration from a file and provides access to gates and junctions.
///It also put in order the gates and junctions by distance.

/// @param gates Vector of gates ordered by distance
/// @param junctions Vector of junctions ordered by distance



class Highway
{
    private:
    std::vector<HighwayElement> gates;      // vector of gates ordered by distance
    std::vector<HighwayElement> junctions;  // vector of junctions ordered by distance

    public:
 
    /// @brief Default constructor
    ///Create an empty Highway object with no gates or junctions.

    Highway();
 

    /// @brief Load the highway configuration from a file
    /// @param filename Name of the file containing the highway configuration
    /// @return true if the file is loaded successfully 
    /// @return false if there is an error opening the file

    //load the highway configuration from file
    bool loadFromFile(const std::string& filename);

    ///@brief Validate the highway configuration

    //validate the highway configuration
    bool validate() const;

    ///@brief Print the highway configuration

    //print the highway configuration
    void print() const;

    ///@brief Find the distance of a gate or junction given its id
    ///@return Distance in km if the junction is found
    ///@return -1.0 if the id junction is not found
    ///@param gate_id Identifier of the gate to find

    //find the gate given an id
    double getGate(int gate_id) const;

    ///@brief Find the distance of a gate or junction given its id
    ///@return Distance in km if the junction is found
    ///@return -1.0 if the id junction is not found
    ///@param junction_id Identifier of the junction to find

    //find the junction given an id
    double getJunction(int junction_id) const;

    ///@brief Return the number of gates in the highway
    ///@return The total number of gates

    //return the size of gates vector
    size_t getsizeGates() const;
    
    ///@brief Return the number of junctions in the highway
    ///@return The total number of junctions

    //return the size of junctions vector
    size_t getsizeJunctions() const;

    ///@brief Gets a const reference to the vector of gates
    ///@return Const reference to the vector of gates

    //return the vector ordered of gates
    const std::vector<HighwayElement>& getvectorGates() const;  
      
    ///@brief Gets a const reference to the vector of junctions
    ///@return Const reference to the vector of junctions

    //return the vector ordered of junctions
    const std::vector<HighwayElement>& getvectorJunctions() const;    
};

#endif