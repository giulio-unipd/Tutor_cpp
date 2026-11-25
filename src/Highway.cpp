
/**
*    @author Sacchetto Giulio 
*/


#include "Highway.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <sstream>
#include <cmath>

using namespace std;

//--------------------------------------------------------------
//
//
//                      CONSTRUCTORS
//
//
//--------------------------------------------------------------

    Highway::Highway(){}

//--------------------------------------------------------------
//
//
//                      METHODS
//
//
//--------------------------------------------------------------


///@brief Load and validates highway cinfiguration from a file

///This method performs the following operations: 
///1- Verify if file can be opened
///2- Read the file line by line
///3- Classify the element as gate or junction
///4- Order the gate and junction elements by distance
///5- Assign an id identifier 
///6- Validate the highway configuration

///@warning Malformed lines are ignored

bool Highway::loadFromFile(const std::string& filename){
    
    //verify if file can be opened 
    ifstream file(filename);
    if(!file.is_open()){
        cerr <<"Errore, impossibiile aprire il file " << filename << " :(" << endl; 
        return false;
    }
    
    //clear existing data
    gates.clear();
    junctions.clear();
    
    string line; 

    //read the file line by line
    while(getline(file,line)){
        
        istringstream my_line(line); 
        double distance;
        char type;

        if(!(my_line >> distance >> type)){
            continue; //ignore malformed lines
        }

        HighwayElement element;
        element.distance = distance;

        //classify the element as gate or junction
        if(type == 'V' || type == 'v'){
            element.type = GATE;
            gates.push_back(element);
        }
        else if(type == 'S' || type == 's'){
            element.type = JUNCTION;
            junctions.push_back(element);
        }
    }

    file.close();

    //order the gate elements by distance 
    sort(gates.begin(), gates.end(), 
     [](const HighwayElement& a, const HighwayElement& b) {
         return a.distance < b.distance;
     });

    //order the junction elements by distance
    sort(junctions.begin(), junctions.end(), 
     [](const HighwayElement& a, const HighwayElement& b) {
         return a.distance < b.distance;
     });

    //assign an id identifier 

    //id for gates
    for(size_t i=0; i < gates.size(); ++i){
        gates[i].id = i + 1; 
    }

    //id for junctions
    for(size_t i=0; i < junctions.size(); ++i){
        junctions[i].id = i + 1;
    }

    this->gates = gates;
    this->junctions = junctions;

    return validate();
}

///@brief Validate the highway configuration

///This method checks that the highway configuration satisfies the following conditions:
///1- Verify that there are at least two gates
///2- Need at least one junction before the first gate
///3- Need at least one junction after the last gate
///4- Verify if the minimum distance between a junction and a gate is at least 1.0 km

//metod for validate highway configuration
bool Highway::validate() const{

    //verify that there are at least two gates
    if(gates.size() < 2){
        
        cerr << "Errore: la seguente configurazione non è valida in quanto servono almeno due varchi. Numero varchi: " << gates.size() << endl; 

        return false; 
    }

    //need at least one junction before the first gate
    bool junction_before_first_gate = false;
    
    for (size_t i = 0; i < junctions.size(); ++i) {
       //if the distance of the junction is less than the distance of the first gate
        if (junctions[i].distance < gates[0].distance) {
            junction_before_first_gate = true;
            break;
        }
    }

    if(!junction_before_first_gate){
        cerr << "Errore: serve almeno uno svincolo prima del primo varco" << endl; 
        return false; 
    }

    //need at least one junction after the last gate
    bool junction_after_last_gate = false;
    for (size_t i = 0; i < junctions.size(); ++i) {
        //if the distance of the junction is greater than the distance of the last gate
        if (junctions[i].distance > gates.back().distance) {
            junction_after_last_gate = true;
            break;
        }
    }

    if(!junction_after_last_gate){
        cerr << "Errore: serve almeno uno svincolo dopo l'ultimo varco" << endl; 
        return false; 
    }

    //verify if the minimum distance between a junction and a gate is at least 1.0 km
    for(size_t i=0; i < junctions.size(); ++i){
        for(size_t j=0; j < gates.size(); ++j){
            if(fabs(junctions[i].distance - gates[j].distance) < 1.0){
                cerr << "Errore: la distanza minima tra svincolo e varco non è rispettata" << endl; 
                return false; 
            }
        }
    }
    return true;

}

///@brief Find the distance of a gate or junction given its id
///@return Distance in km if the junction is found 
///@return -1.0 if the id junction is not found

//find the gate given an id
double Highway::getGate(int gate_id) const{
    for(size_t i=0; i < gates.size(); ++i){
        if(gates[i].id == gate_id){
            return gates[i].distance;
        }
    }
    cerr << "Errore: varco con id " << gate_id << " non trovato" << endl; 
    return -1.0; //ritorna -1 se non trova il varco
}

//find the junction given an id
double Highway::getJunction(int junction_id) const{
    for(size_t i=0; i < junctions.size(); ++i){
        if(junctions[i].id == junction_id){
            return junctions[i].distance;
        }
    }
    cerr << "Errore: svincolo con id " << junction_id << " non trovato" << endl; 
    return -1.0; //ritorna -1 se non trova lo svincolo
}

///@brief Gets the number of gates in the highway
///@return The total number of gates

//metod to get the size of gates and junctions vectors
size_t Highway::getsizeGates() const{
    return gates.size();
}


///@brief Gets the number of junctions in the highway
///@return The total number of junctions

size_t Highway::getsizeJunctions() const{
    return junctions.size();
}

///@brief Gets a const reference to the vector of junctions
///@return Const reference to the vector of junctions

const std::vector<HighwayElement>& Highway::getvectorGates() const{
    return gates;
}

///@brief Gets a const reference to the vector of junctions
///@return Const reference to the vector of junctions

const std::vector<HighwayElement>& Highway::getvectorJunctions() const{
    return junctions;
}

///@brief Print the highway configuration 

void Highway::print() const{
    cout << "====== Configurazione dell'autostrada ======" << endl;
    cout << "Varchi (Gates):" << endl;
    for(size_t i=0; i < gates.size(); ++i){
        cout << "  Varco " << gates[i].id << " al km " << gates[i].distance << endl;
    }

    cout << "Svincoli (Junctions):" << endl;
    for(size_t i=0; i < junctions.size(); ++i){
        cout << "  Svincolo " << junctions[i].id << " al km " << junctions[i].distance << endl;
    }
}