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
    bool ContainsFalseTerrain = false;
    while(getline(file, nextLine)){
        istringstream line(nextLine);
        col = 0;
        while (line >> objects){
            if (objects == 'C') {
                ContainsCharger = true; // checks that there is 
                                        // a charger if so this remains true until reset for next mission
                ChargerX = col; // these save where our first found charger is
                ChargerY = row; // it is correct because the search starts left most and top most
            }
            if (!(objects == '.' || objects == '#' || objects == '~' || objects == 'C' || objects == '*')) {
                ContainsFalseTerrain = true;
            }
            col++;
        }
        if (col != width){
            cerr << RED << "Row " << row << " doesn't contain " << width << " objects" << RESET << endl;
            cout << "Invalid World Geography" << endl << "Ending program ... ";
            exit(1);
        }
        row++;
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
    if (ContainsFalseTerrain) {
        cerr << RED << "Map contains False terrain!" << RESET << endl;
        cout << "Ending program ... ";
        exit(1);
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