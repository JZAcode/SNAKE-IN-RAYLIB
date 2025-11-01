#include "raylib.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define WINW 1080
#define WINH 720
#define TITLE "Ray"
#define GRIDSIZE 15
#define TILESIZE 30

int gamerunning = 1;
int menu = 0;
int playerlost = 0;
const Color gridcolor = BLUE;

int snakelength = 5;


char inputchecktemp;

Rectangle MainGridRec = {
    (WINW - GRIDSIZE*TILESIZE)/2, 
    (WINH - GRIDSIZE*TILESIZE)/2, 
    TILESIZE*GRIDSIZE, TILESIZE*GRIDSIZE
    };
Rectangle BorderRec = {
    (WINW - (GRIDSIZE+2)*TILESIZE)/2, 
    (WINH - (GRIDSIZE+2)*TILESIZE)/2, 
    TILESIZE*(GRIDSIZE+2), 
    TILESIZE*(GRIDSIZE+2)
    };


typedef struct snakebody{
    int x;
    int y;
    Rectangle rect;
}snakebody;

snakebody SNAKE[13] = {};
int headx = 0, heady = 0;

void Hed() {
    SNAKE[0].x = headx;
    SNAKE[0].y = heady;
    SNAKE[0].rect.x = ((WINW - GRIDSIZE*TILESIZE)/2) + headx*TILESIZE;
    SNAKE[0].rect.y = ((WINH - GRIDSIZE*TILESIZE)/2) + heady*TILESIZE;
    SNAKE[0].rect.width = TILESIZE;
    SNAKE[0].rect.height = TILESIZE;
}

void snakemovent(){
    char userinput = GetCharPressed();
    if(userinput != 0){
        if(
            (userinput=='w' && inputchecktemp=='s') ||
            (userinput=='s' && inputchecktemp=='w') ||
            (userinput=='d' && inputchecktemp=='a') ||
            (userinput=='a' && inputchecktemp=='d')
        ) return;
        for(int i = snakelength-1; i > 0; i--){
            SNAKE[i] = SNAKE[i-1];
        }
        //some input here is this even right?
        switch(userinput){
        case('w'):
            heady -= 1;
            break;
        case('a'):
            headx -= 1;
            break;
        case('s'):
            heady += 1;
            break;
        case('d'):
            headx += 1;
            break;
        }
        Hed();
        inputchecktemp = userinput;
    }
}

void DrawSnake(snakebody snakearr[]){
    for(int i = 0; i < snakelength; i++){
        DrawRectangleRec(snakearr[i].rect, GREEN);
    }
}

void gamestate(){
    int bodycollision = 0;
    for(int i = 1; i < snakelength; i++){
        if(CheckCollisionRecs(SNAKE[0].rect, SNAKE[i].rect)) bodycollision = 1;
    }
    if(
        !CheckCollisionRecs(SNAKE[0].rect, MainGridRec) ||
        bodycollision){
        gamerunning = 0;
        playerlost = 1;
    }
}

void gameon(){
    int score = 0;
    char stringscore[50];
    sprintf(stringscore,"%s%d", "Score : ", score);
    snakemovent();
    BeginDrawing();
    ClearBackground(BLACK);
    DrawRectangleLinesEx(BorderRec, TILESIZE, RED);
    DrawRectangleRec(MainGridRec, gridcolor);
    DrawText(stringscore, TILESIZE*2, TILESIZE*2, 40, WHITE);
    DrawSnake(SNAKE);
    EndDrawing();
    gamestate();
}

void gameover(){
    BeginDrawing();
    ClearBackground(GRAY);
    DrawText("Ded", WINW/2 - 50, WINH/2 - 25, 25, WHITE);
    EndDrawing();
}
int main(){
    InitWindow(WINW, WINH, TITLE);
    Hed();
    while(!WindowShouldClose())
    {
        if(gamerunning) gameon();
        else if(menu);
        else if (playerlost) gameover();
    }
    CloseWindow();


    return 0;
}   