#include <cstring>
#include <iostream>
#include <raylib.h>
#include <cmath>
#include <string>

int y = 300;
int x = 400;
int scale = 1;
Font font =  GetFontDefault();

using namespace std;

int main(int argc, char* argv[]){
    int k[3] = {0,0,0};
    int len = 0;
    int pivot = 0;

    for(int i = 0; argv[1][i] != '\0'; i++){

        if(argv[1][i] == '+'){
            pivot += 1;
        }

        else{
            if(argv[1][i] >= 48 && argv[1][i] <= 57){
                k[pivot] *= 10;
                k[pivot] += argv[1][i] - 48;
            }

        }
        len++;

    }

    char name[100] = "GRAPHIC ";
    std::strcat(name, argv[1]);

    if(k[0] == 0){
        k[0] = 1;
    }


    InitWindow(800, 600, name);
    SetTargetFPS(60);
    double last_y = -(16000 * k[0] + 400*k[1] + k[2]);
    double last_x = 0;

    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(WHITE);
        for(int i = 0; i <= 800; i++){
            double x_p = double(i - x) / scale;
            double y_p = -(x_p*x_p * k[0] + x_p*k[1] + k[2]);
            DrawPixel(i, y_p + y, BLACK);
            DrawPixel(i, y, RED);
            if(i % 50 == 0){
                DrawText(to_string(int(x_p)).c_str(), i, y, 5, GREEN);
                DrawText(to_string(int(-y_p)).c_str(), i, y_p + y, 5, GREEN);
            }

            if(last_y > y_p){
                DrawRectangle(i, y_p + y, 1, abs(y_p - last_y), BLACK);
            }
            else{
                DrawRectangle(last_x, last_y + y, 1, abs(y_p - last_y), BLACK);
            }
            last_y = y_p;
            last_x = i;
        }
        for(int i = 0; i <= 600; i++){
            DrawPixel(x, i, RED);
        }

        if(!IsMouseButtonUp(MOUSE_LEFT_BUTTON)){
             x += GetMouseDelta().x;
             y += GetMouseDelta().y;
             HideCursor();
        }
        else{
            ShowCursor();
        }



        scale += GetMouseWheelMoveV().y;


        if(scale < 1){
            scale = 1;
        }
        EndDrawing();


    }
    CloseWindow();

    return 0;
}
