#include "FEHLCD.h"
#include "FEHUtility.h"

// Physics Constants (Modify these with your teammate to tweak jump feel)
const float GRAVITY = 2.0;         // Pulls cube and stuff
const float JUMP_STRENGTH = -15.0; // Upward velocity
const int GROUND_Y = 220;          // Y-coordinate of floor
const int RADIUS = 10;             // Size of the player cube/circle

void RunGame() {
    float x, y;
    float x1 = 150;
    float y1 = GROUND_Y;
    float velocity = 0.0;

    while (true) {
        // 1. Clear previous position
        LCD.SetFontColor(BLACK);
        LCD.FillCircle(x1, y1, RADIUS);

        // 2. Check for touch input
        if (LCD.Touch(&x, &y)) {
           
            if (y1 >= GROUND_Y) {
                velocity = JUMP_STRENGTH;
            }
        }

        // 3. Apply physics type of stuff
        velocity += GRAVITY;
        y1 += velocity;

        // 4. Ground touchy check
        if (y1 >= GROUND_Y) {
            y1 = GROUND_Y;
            velocity = 0.0;
        }

        // 5. Draw player at the new position
        LCD.SetFontColor(RED);
        LCD.FillCircle(x1, y1, RADIUS);
        LCD.Update();

        // frame rate ;)
        Sleep(0.03);
    }
}

int main() {
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();

    RunGame();

    return 0;
}

