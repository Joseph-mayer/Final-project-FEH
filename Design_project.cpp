#include "FEHLCD.h"
#include "FEHUtility.h"
#include "FEHKeyboard.h"
// Physics Constants (Modify these with your teammate to tweak jump feel)
const float GRAVITY = 2.0;         // Pulls cube and stuff
const float JUMP_STRENGTH = -15.0; // Upward velocity
const int GROUND_Y = 220;          // Y-coordinate of floor
const int side_length = 20;             // Size of the player cube

void drawgeometrydashcube(float x, float y, float size) {
    // 1.outer black Border 
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(x - 2, y - 2, size + 4, size + 4);

    // 2.main orange body
    LCD.SetFontColor(ORANGE);
    LCD.FillRectangle(x, y, size, size);

    // 3.eyes 
    LCD.SetFontColor(CYAN);
    float eyeSize = size * 0.22;
    float eyeY = y + (size * 0.25);
    LCD.FillRectangle(x + (size * 0.2), eyeY, eyeSize, eyeSize);
    LCD.FillRectangle(x + (size * 0.58), eyeY, eyeSize, eyeSize);

    // 4.mouth
    float mouthWidth = size * 0.6;
    float mouthHeight = size * 0.18;
    LCD.FillRectangle(x + (size * 0.2), y + (size * 0.65), mouthWidth, mouthHeight);
}

void rungame() {
    float x, y;
    float x1 = 150-(side_length/2);
    float y1 = GROUND_Y-side_length;
    float velocity = 0.0;

    while (true) {
        //Clear previous position
        LCD.SetFontColor(BLACK);
        LCD.FillRectangle(x1, y1,side_length,side_length);
       // Check for keypress
        if (Keyboard.isPressed(KEY_UP)) {
            if(y1 >= GROUND_Y - side_length) {
        velocity=JUMP_STRENGTH;
            }
        }
        //Apply physics type of stuff
        velocity += GRAVITY;
        y1 += velocity;
        // Ground touchy check
        if (y1 >= GROUND_Y-side_length) {
            y1 = GROUND_Y-side_length;
            velocity = 0.0;
        }
drawgeometrydashcube(x1, y1, side_length); 
        LCD.Update();
        // frame rate ;)
        Sleep(0.03);
    }
}
int main() {
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();

    rungame();

    return 0;
}

