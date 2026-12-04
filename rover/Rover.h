//
// Created by William Wright on 10/28/26.
//

#ifndef CSCI1300_CS1_ROVER_H
#define CSCI1300_CS1_ROVER_H
#include "Direction.h"
#include "Location.h"
#include "Mission.h"
#include "World.h"
#include <vector>


class Rover {
private:
    static const char COMMAND_FORWARD = 'F';
    static const char COMMAND_LEFT = 'L';
    static const char COMMAND_RIGHT = 'R';
    static const char COMMAND_SCAN = 'S';
    static const char COMMAND_CHARGE = 'C';
    static const char COMMAND_BACKWARD = 'B';//Added-MB
    static const char COMMAND_PHOTOGRAPH = 'P';//Added-MB
    static const char COMMAND_DRILL = 'D';//Added-MB
    static const int MOVE_COST = 2;
    static const int TURN_COST = 1;
    static const int SCAN_COST = 3;
    static const int FULL_CHARGE = 40;
    static const int BACKWARD_COST = 3;//Added-MB
    static const int DRILL_COST = 5;//Added-MB
    static const int PHOTO_COST = 1;//Added=MB

    Location location;
    Direction heading;
    int batteryLevel;
    World &world;

    string directionToString(Direction direction);
    bool isAtLocation(Location& position);
    void setPosition(Location next);

    bool turnLeft();
    bool turnRight();
    bool goForward();
    bool charge();
    bool scan();
    bool goBackward();
    bool takePhoto();
    bool drill();

    bool executeCommand(char command);
    void printCommandStatus(char command, bool wasSuccessful);

public:
    // TODO: You'll need additional member functions for this class
    Rover(World& mars, Location initialLocation, Direction initialHeading, int initialBatteryLevel);
    // Rover() changed from :
    // Rover(Location initialLocation, Direction initialHeading, int initialBatteryLevel);
    // DO NOT ADD BACK - MB

    // void putOnWorld(World mars); - removed DO NOT ADD BACK - MB

    string toString();

    void executeMission(Mission &missions); 

};

#endif //CSCI1300_CS1_ROVER_H
