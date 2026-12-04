//
// Created by William Wright on 10/28/26.
// Modified by Andy Carle for the final project.
//

// You may add, remove, or change these methods as long as you can explain why.
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector> //added
#include "Location.h"
#include "World.h"

//World::World() changed from :
/* DO NOT ADD BACK - MB
World::World() {}

World::World(const int size, Location& chargerLoc) {
    width = size;
    height = size;
    chargingStationLocation = chargerLoc;
};
*/ // To :

using namespace std;

const string RED = "\033[31m"; // changes text color -> red
const string RESET = "\033[0m"; // changes text color -> white
// Error Output : 
// cerr << RED << "Error Message" << RESET << endl;


World::World(){}
World::World(const string &filename){ 
//World::World(const string &filename) {

    ifstream file(filename);
    if (!file) {
        cerr << RED << "Could not open " << filename << RESET << endl;
        cout << "Ending Program...";
        exit(1);
    }

    string firstLine;
    getline(file, firstLine);

    istringstream worldInfo(firstLine);

    int count = 0; // a count of how many valid integers were found 
                    // 

    string extra;
    vector<string> extraInfo;

    while (worldInfo >> extra) {

        int number;
        char leftover;
        istringstream check(extra);

    // Check whether the current item is a whole integer
        if (check >> number && !(check >> leftover)) {
  //if (check >> number) {
  //the above code accecpt 123abc or 123.123 but only stores 123 into 'number'
  //it may cause problems at plausible decimal widths or heights 
            if (number < 1 || number > 20 && count == 0) {
                cerr << RED << "Area is not between 1 & 20 units Wide" << RESET << endl;
                cout << "Ending Program ...";
                exit(1);
            }
            if (number < 1 || number > 20 && count == 1) {
                cerr << RED << "Area is not between 1 & 20 units Tall" << RESET << endl;
                cout << "Ending Program .. ";
                exit(1);
            }
            if (count == 0) { // if there are no currently valid numbers: count = 0
                width = number;
                count++;
            }
            else if (count == 1) { // if width was already found, valid nnumbers count = 1
                height = number;
                count++;
            }
            else {
                extraInfo.push_back(extra); // values stored here are whole-integers, just extra.
            }
        }
        else {
            extraInfo.push_back(extra);// Values stored here on not whole-integers
        }
    }

    if (count < 2) { // are count signifies valid values for world dimention, there MUST be two.
        cerr << RED << "Missing File Info: Width or Height "
        << "(WHOLE number)" << RESET << endl;
        cout    << "Ending Program...";
        exit(1);
    }

// Display unexpected information
    if (!extraInfo.empty()) {
        cerr << RED << "Unexpected World Information Received!" 
         << RESET << endl;

        cout << "Recorded Width: " << width << endl;
        cout << "Recorded Height: " << height << endl;

        cerr << RED << "Extra Info: ";

        for (int i = 0; i < extraInfo.size(); i++) {
            cerr << RESET << extraInfo[i] << " ";
        }

        cerr << RESET << endl;

        cout << "Would you like to ignore Extra Info and continue " << "-- or quit?" << endl
             << "Enter 'y' to Continue: ";

        char answer;
        cin >> answer;

        if (answer != 'y') { // allows quitting - as file may contain more flaws
            cout << "Ending Program...";
            exit(1);
        }
    }

    
    string nextLine;
    row = 0;
    char objects;
    bool ContainsCharger = false;
    while(getline(file, nextLine)){
        istringstream line(nextLine);
        vector<char> terrainRow;
        col = 0;

        while (line >> objects){
            /*
            if (objects == 'C') {
                ContainsCharger = true; // checks that there is 
                                        // a charger if so this remains true until reset for next mission
                ChargerX = col; // these save where our first found charger is
                ChargerY = row; // it is correct because the search starts left most and top most
            }
            */
            if (objects == 'C' && !ContainsCharger) {
            // Once we find our first charger we can never set a new starting location
                ChargerX = col;
                ChargerY = row;
                ContainsCharger = true;
            }
            if (!(objects == '.' || objects == '#' || objects == '~' || objects == 'C' || objects == '*')) {
                
                cerr << RED << "Map contains False terrain!" << RESET << endl;
                cout << "Ending program ... ";
                exit(1);
            }
            col++;
            terrainRow.push_back(objects);
        }
        if (col != width){
            cerr << RED << "Row " << row << " doesn't contain " << width << " objects" << RESET << endl;
            cout << "Invalid World Geography" << endl << "Ending program ... ";
            exit(1);
        }
        row++;
        terrain.push_back(terrainRow);
        
    }
    if (row != height){
            cerr << RED << "File doesn't contain " << height << " rows" << RESET << endl;
            cout << "Invalid World Geography" << endl << "Ending program ... ";
            exit(1);
    }

    cout << "Rows (Height): " << row << " and Collumns (Width) : " << col << endl; // personal check - remove
    if (!(ContainsCharger)) {
        cerr << RED << "Map does not contain at least one charger!" << RESET << endl;
        cout << "Ending program ... ";
        exit(1);
    }
    gridScanned.assign(row, vector<bool>(col, false));

}

char World::getTerrain(int row, int col) {
    return terrain.at(row).at(col);
}

bool World::getHasScanned(int row, int col) {
    return gridScanned.at(row).at(col);
}
void World::setHasScanned(int row, int col) {
    /*gridScanned.at(row).at(col) = true;
    gridScanned.at(row-1).at(col) = true;
    gridScanned.at(row+1).at(col) = true;
    gridScanned.at(row).at(col-1) = true;
    gridScanned.at(row).at(col+1) = true;
    gridScanned.at(row+1).at(col+1) = true;
    gridScanned.at(row-1).at(col-1) = true;
    gridScanned.at(row-1).at(col+1) = true;
    gridScanned.at(row+1).at(col-1) = true;*/

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            const int scanRow = row + dr;
            const int scanCol = col + dc;

            if (scanRow >= 0 && scanRow < height &&
                scanCol >= 0 && scanCol < width) {
                gridScanned.at(scanRow).at(scanCol) = true;
            }
        }
    }

}

bool World::isOutOfBounds(Location& location) {
    return !location.isWithinBounds(width, height);
    // getMinCoord() -> width || getMaxCoord() -> height
}

bool World::isLocationAChargingStation(Location &location) {
    return false; // TODO
}

/* Removed from not graphic version:
Location& World::getChargingStationLocation() {
    return chargingStationLocation;
}

int World::getMinCoord() {
    return 0;
}

int World::getMaxCoord() {
    return width - 1;
}
*/