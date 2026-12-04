//
// Created by William Wright on 10/28/26.
// Modified by Andy Carle for the final project.
//

#ifndef CSCI1300_CS1_WORLD_H
#define CSCI1300_CS1_WORLD_H

#include <string> // Added
#include <vector> // Added
#include "Location.h"

using namespace std;

// You may add, remove, or change these methods as long as you can explain why.

class World {
    int width;
    int height;
    int ChargerX, ChargerY;
    
    vector<vector<char>> terrain;
    vector<vector<bool>> gridScanned; // tracks if a row and collom have been scannded
    
    // Removed : Location chargingStationLocation; (DO NOT ADD BACK - MB)

public:
    // TODO: Use an appropriate constructor to initialize from the world.txt file.

    World();
    //World(const string& filename) : width(), height() {};
    World(const string& filename);


    int row, col;
    bool getHasScanned(int row, int col);
    void setHasScanned(int row, int col);
    char getTerrain(int row, int col);
    bool isOutOfBounds(Location& location);
    bool isLocationAChargingStation(Location &location);
    int getWidth() { return width;}
    int getHeight() { return height;}
    int getChargerX() { return ChargerX;}// added for rover states
    int getChargerY() { return ChargerY;}// added for rover states
    int getRow() { return row;}
    int getCol() { return col;}


    /*Removed or Altered (DO NOT CHANGE BACK - MB):
    World(const int size, Location& chargerLoc);

    bool isOutOfBounds(Location& location);
    Location& getChargingStationLocation();
    int getMinCoord();
    int getMaxCoord();
    */
};

#endif //CSCI1300_CS1_WORLD_H
