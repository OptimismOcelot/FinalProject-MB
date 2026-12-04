//
// WorldView draws the world, the rover, and the status panel.
//

#include <algorithm>
#include <cmath>
#include <cstdlib>


#include "graphics/Window.h"
#include "graphics/Color.h"
#include "graphics/Point.h"
#include "graphics/Rectangle.h"
#include "graphics/Triangle.h"
#include "graphics/Text.h"
#include "WorldView.h"
#include "World.h"
using namespace std;
// The part after the colon is a member initializer list. It sets world and
// rover before the constructor body runs, which is the only way to set a
// reference member.
WorldView::WorldView(World& theWorld, Rover& theRover)
    : world(theWorld), rover(theRover) {
}


/*
WorldView::pixelToCell() { // for goal creation

}
*/
void WorldView::draw(Window& window) {
    
    double Avaliable_Panel_Space = 250.0; // in pixels (Width)
    double CellBoarder = 2.0; // in pixels
    double CellWidth = (window.getWidth() - Avaliable_Panel_Space) / world.getCol();
    //double CellHeight = window.getHeight() / world.getRow();
    double CellHeight = CellWidth; // for square cells
    


    for (int j = 0; j < world.getRow(); j++) {
        for (int i = 0; i < world.getCol(); i++) {
            // i = char's inside rows; significant to x
            // j = rows in vector; significant to y
            Color CellColor;
            double CellTop = (j*CellHeight + CellBoarder*j + CellBoarder);
            double CellLeft = (i*CellWidth + CellBoarder*i + CellBoarder);
            double CellCenterX = CellLeft + CellWidth / 2.0;
            double CellCenterY = CellTop + CellHeight / 2.0;
            switch(world.getTerrain(j, i)) {
                case '.': 
                
                case 'C': 
                     
                case '#': 
                    
                case '*':
                    CellColor = Color::Green;
                    break;
                case '~':
                    CellColor = Color::Yellow;
                    break;
            }

            
            Rectangle box(
                Point(
                    CellLeft,
                    CellTop
                ),
                CellWidth, CellHeight, CellColor
            );
            // Above code leaves blank spaces like the outline code below
            //box.setOutlineColor(Color::Black);
            box.draw(window);
            if (world.getTerrain(j, i) == 'C') {
                //Letter Center X = [(Scale * 7) / 2] : {getWidth() is lagging} 
                //Letter Center Y = [(Scale * 9) / 2] : Same Here
                Text C(
                    "C", 
                    Point (CellCenterX - (21/2), CellCenterY - (27/2)), 
                    Color::Gray, 3
                );
                C.draw(window);
            }
            if (world.getTerrain(j, i) == '#') {
                Text R(
                    "R",
                    Point (CellCenterX - (21/2), CellCenterY - (27/2)),
                    Color::Black, 3
                );
                R.draw(window);
            }
            if (world.getTerrain(j, i) == '*' && world.getHasScanned(j, i)) {
            
                Text DigSite(
                    "{ }",
                    Point (CellCenterX - (25), CellCenterY - (27/2)),
                    Color::Black, 3
                );
                DigSite.draw(window);
            }
        }
    }
    
    Text mouse("", Point(60, 310), Color::LightGray);
    mouse.setText("Mouse: " + std::to_string(window.getMouseX()) + ", "
                      + std::to_string(window.getMouseY()));
    mouse.draw(window);



/*
    // TODO: draw everything. Replace ALL of the code below with your own.
    //
    // PLACEHOLDER: a triangle wanders randomly around the window so you can
    // see the program is running.
    
    // double turn = (rand() % 41 - 20) / 100.0;   // -0.20 to 0.20 radians
    double turn = 0;
    demoHeading += turn;
    double speed = 120;                          // pixels per second
    demoX += cos(demoHeading) * speed * window.getDeltaTime();
    demoY += sin(demoHeading) * speed * window.getDeltaTime();

    // Bounce off the edges of the window.
    double margin = 20;
    const double PI = 3.14159265358979;

    // if (demoX < margin || demoX > window.getWidth() - margin) {

    //     demoHeading = PI - demoHeading;
    //     demoX = max(margin, min(demoX, window.getWidth() - margin));
    // }
    // if (demoY < margin || demoY > window.getHeight() - margin) {
    //     demoHeading = -demoHeading;
    //     demoY = max(margin, min(demoY, window.getHeight() - margin));
    // }

    const double HALF_PI = PI / 2;
    const double EPS = 1e-6;
double w = window.getWidth();
double h = window.getHeight();

// Snap to nearest 90 degrees (do this once at start, or every frame, it's harmless)
demoHeading = round(demoHeading / HALF_PI) * HALF_PI;

bool hit = false;

if (demoX < margin - EPS)          { demoX = margin;     hit = true; }
else if (demoX > w - margin + EPS) { demoX = w - margin; hit = true; }

if (demoY < margin - EPS)          { demoY = margin;     hit = true; }
else if (demoY > h - margin + EPS) { demoY = h - margin; hit = true; }

if (hit) {
    demoHeading += HALF_PI;   // clockwise on screen
}
    

    Text title("DEFAULT VIEW", Point(20, 20), Color::White, 3);
    title.draw(window);
    Text note("This placeholder is drawn by WorldView::draw in WorldView.cpp.",
              Point(20, 60), Color::LightGray, 1);
    note.draw(window);
    Text note2("Replace it with your own drawing of the world and the rover.",
               Point(20, 76), Color::LightGray, 1);
    note2.draw(window);

    // The rover's state, read through the reference to main's Rover.
    Text roverState("Rover " + rover.toString(), Point(20, 100), Color::LightGray, 1);
    roverState.draw(window);
    // A triangle pointing in the direction it's heading.
    double size = 18;
    Point nose(demoX + cos(demoHeading) * size,
               demoY + sin(demoHeading) * size);
    Point backLeft(demoX + cos(demoHeading + 2.5) * size,
                   demoY + sin(demoHeading + 2.5) * size);
    Point backRight(demoX + cos(demoHeading - 2.5) * size,
                    demoY + sin(demoHeading - 2.5) * size);
    
    Triangle demoTriangle(nose, backLeft, backRight, Color::Orange);
    demoTriangle.setOutlineColor(Color::Pink);
    demoTriangle.draw(window); 
*/    
}
