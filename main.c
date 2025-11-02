#include "raylib.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define WINW 1080
#define WINH 720
#define TITLE "Ray"
#define GRIDSIZE 15
#define TILESIZE WINH/24
#define MENU 0
#define RUNNING 1
#define GAMEOVER 2

int gamestate = MENU;
const Color gridcolor = BLUE;

int snakelength = 5;

Texture2D TitleSprite;
Texture2D PlayButtonSpriteA;

Font GameFont;

int inputchecktemp;
int score = 0;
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
snakebody BBSNAKE[13] = {};
int headx = 0, heady = 0;

void MakeBBSNAKE(){
    for(int i = 0; i < 13; i++){
        BBSNAKE[i] = SNAKE[i];
    }
}

void resetSNAKE(){
    for(int i = 0; i < 13; i++){
        SNAKE[i] = BBSNAKE[i];
    }   
}
void Hed() {
    SNAKE[0].x = headx;
    SNAKE[0].y = heady;
    SNAKE[0].rect.x = ((WINW - GRIDSIZE*TILESIZE)/2) + headx*TILESIZE;
    SNAKE[0].rect.y = ((WINH - GRIDSIZE*TILESIZE)/2) + heady*TILESIZE;
    SNAKE[0].rect.width = TILESIZE;
    SNAKE[0].rect.height = TILESIZE;
}

void snakemovent(){
    int userinput = GetCharPressed();
    if(userinput != 0){
        if(
            (userinput=='w' && inputchecktemp=='s') ||
            (userinput=='s' && inputchecktemp=='w') ||
            (userinput=='d' && inputchecktemp=='a') ||
            (userinput=='a' && inputchecktemp=='d')
        ) return;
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
        default:
            return;
        }
        for(int i = snakelength-1; i > 0; i--){
            SNAKE[i] = SNAKE[i-1];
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

void SnakeOK(){
    int bodycollision = 0;
    for(int i = 1; i < snakelength; i++){
        if(CheckCollisionRecs(SNAKE[0].rect, SNAKE[i].rect)) bodycollision = 1;
    }
    if(
        !CheckCollisionRecs(SNAKE[0].rect, MainGridRec) ||
        bodycollision){
        gamestate = GAMEOVER;
    }
}

void LoadAssets(){
    TitleSprite = LoadTexture("./assets/sprites/UI/Title.png");
    PlayButtonSpriteA = LoadTexture("./assets/sprites/UI/UI Big Play Button.png");

    GameFont = LoadFont("./assets/fonts/sproutlandfont.ttf");
}
void UnloadAssets(){
    UnloadTexture(TitleSprite);
    UnloadTexture(PlayButtonSpriteA);

    UnloadFont(GameFont);
}


void DrawMenu(){
    int ScreenWidth = GetScreenWidth(), ScreenHeight = GetScreenHeight();
    Rectangle PlayButtonRec = {ScreenWidth/3, ScreenHeight/1.75, ScreenWidth/3, ScreenHeight/5};
    Rectangle TitleRec = {ScreenWidth/4, ScreenHeight/5, ScreenWidth/2, ScreenHeight/3};
    Rectangle CreditsButtonRec = {ScreenHeight*1/10, ScreenHeight*8/10, ScreenWidth/5, ScreenHeight/10};
    char CreditMessage[] = "Jasneeer";

    Vector2 textSize = MeasureTextEx(GameFont, CreditMessage, 32, 0);
    float textX = CreditsButtonRec.x + (CreditsButtonRec.width - textSize.x) / 2;
    float textY = CreditsButtonRec.y + (CreditsButtonRec.height - textSize.y) / 2;

    if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
        Vector2 mousepos = GetMousePosition();
        if(CheckCollisionPointRec(mousepos, PlayButtonRec)){
            gamestate = RUNNING;
        }
    }

    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexturePro(PlayButtonSpriteA, (Rectangle){PlayButtonSpriteA.width, PlayButtonSpriteA.height/2, PlayButtonSpriteA.width/2, PlayButtonSpriteA.height/2}, PlayButtonRec, (Vector2){0,0}, 0, WHITE);
    DrawTexturePro(TitleSprite, (Rectangle){0,0,TitleSprite.width, TitleSprite.height}, TitleRec, (Vector2){0,0}, 0, WHITE);
    DrawRectangleRec(CreditsButtonRec, GRAY);
    DrawTextEx(GameFont, CreditMessage, (Vector2){textX, textY}, 32, 0, RED);
    EndDrawing();
}

void gameon(){
    char stringscore[50];
    snprintf(stringscore, sizeof(stringscore), "Score : %d", score);
    snakemovent();
    BeginDrawing();
    ClearBackground(BLACK);
    DrawRectangleLinesEx(BorderRec, TILESIZE, RED);
    DrawRectangleRec(MainGridRec, gridcolor);
    DrawTextEx(GameFont, stringscore, (Vector2){TILESIZE*2, TILESIZE*2}, 24, 0, WHITE);
    DrawSnake(SNAKE);
    EndDrawing();
    SnakeOK();
}

void gameover(){
    int ScreenWidth = GetScreenWidth(), ScreenHeight = GetScreenHeight();
    Rectangle RestartButtonRec = {ScreenWidth*3/7, ScreenHeight/1.75, ScreenWidth/7, ScreenHeight/12};
    Rectangle MenuButtonRec = {ScreenWidth*3/7, ScreenHeight/1.5, ScreenWidth/7, ScreenHeight/12};

    Vector2 RestarttextSize = MeasureTextEx(GameFont, "Restart", 28, 0);
    Vector2 RestarttextCoords = {
    RestartButtonRec.x + (RestartButtonRec.width - RestarttextSize.x) / 2,
    RestartButtonRec.y + (RestartButtonRec.height - RestarttextSize.y) / 2
    };

    Vector2 MenutextSize = MeasureTextEx(GameFont, "Menu", 32, 0);
    Vector2 MenutextCoords = {
    MenuButtonRec.x + (MenuButtonRec.width - MenutextSize.x) / 2,
    MenuButtonRec.y + (MenuButtonRec.height - MenutextSize.y) / 2
    };

    char stringscore[50];
    snprintf(stringscore, sizeof(stringscore), " Final Score : %d", score);
    Vector2 ScoretextSize = MeasureTextEx(GameFont, stringscore, 32, 0);
    Vector2 FScoretectSizeCoords = {
        (GetScreenWidth() - ScoretextSize.x) / 2,
        (GetScreenHeight() - ScoretextSize.y) / 2
    };

    
    BeginDrawing();
    if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
        Vector2 mousepos = GetMousePosition();
        if(CheckCollisionPointRec(mousepos, MenuButtonRec)){
            headx = 0;
            heady = 0;
            resetSNAKE();
            gamestate = MENU;
        }
        if(CheckCollisionPointRec(mousepos, RestartButtonRec)){
            headx = 0;
            heady = 0;
            resetSNAKE();
            gamestate = RUNNING;
        }       
    }

    ClearBackground(GRAY);
    DrawTextEx(GameFont, stringscore, FScoretectSizeCoords, 32, 0, RED);
    DrawRectangleRec(RestartButtonRec, GREEN);
    DrawTextEx(GameFont, "Restart", RestarttextCoords, 28, 0, WHITE);
    DrawRectangleRec(MenuButtonRec, GREEN);
    DrawTextEx(GameFont, "Menu", MenutextCoords, 32, 0, WHITE);
    EndDrawing();
}
int main(){
    InitWindow(WINW, WINH, TITLE);
    Hed();
    MakeBBSNAKE();
    LoadAssets();
    while(!WindowShouldClose())
    {
        switch (gamestate)
        {
        case 0:
            DrawMenu();
            break;
        case 1:
            gameon();
            break;
        case 2:
            gameover();
            break;
        }
    }
    UnloadAssets();
    CloseWindow();

    return 0;
}   