#include "raylib.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <string.h>


#define WINW 1080
#define WINH 720
#define TITLE "Ray"
#define GRIDSIZE 15
#define TILESIZE WINH/24
#define MENU 0
#define RUNNING 1
#define GAMEOVER 2

int gamestate = MENU;
int wallsloaded = 0;
const Color gridcolor = {255,150, 200, 255};

int snakelength = 3;
int level = 1;
int score = 0;
Texture2D TitleSprite;
Texture2D PlayButtonSpriteA;

Font GameFont;

int inputchecktemp;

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


typedef struct object{
    int x;
    int y;
    Rectangle rect;
}object;

object SNAKE[13];
object BBSNAKE[13];
int headx = 0, heady = 0;
void Hed(){
    SNAKE[0].x = headx;
    SNAKE[0].y = heady;
    SNAKE[0].rect.x = ((WINW - GRIDSIZE*TILESIZE)/2) + headx*TILESIZE;
    SNAKE[0].rect.y = ((WINH - GRIDSIZE*TILESIZE)/2) + heady*TILESIZE;
    SNAKE[0].rect.width = TILESIZE;
    SNAKE[0].rect.height = TILESIZE;
}
void resetSNAKE(){
    memset(SNAKE, 0, sizeof(SNAKE));
    inputchecktemp = 0;
    Hed();
}

object WALL[100];

void resetwalls(){
    memset(WALL, 0, sizeof(WALL));
}

object APPLE[20];

void initapplesfirst(){
    int i = 0;
    for(int y = 0; y < GRIDSIZE; y++){
        for(int x = 0; x < GRIDSIZE; x++){
            if(
                (y==0 && x==4) ||
                (y==1 && x==12) ||
                (y==5 && x==6) ||
                (y==6 && x==1) ||
                (y==6 && x==13) ||
                (y==9 && (x>=11 && x!=14))||
                (y==13 && x==0)
            ){
                APPLE[i].x = x;
                APPLE[i].y = y;
                APPLE[i].rect.x = ((WINW - GRIDSIZE*TILESIZE)/2) + x*TILESIZE;
                APPLE[i].rect.y = ((WINH - GRIDSIZE*TILESIZE)/2) + y*TILESIZE;
                APPLE[i].rect.width = TILESIZE;
                APPLE[i].rect.height = TILESIZE;
                i++;
            }
        }
    }
}
void DrawApples(object Apple[], int applenumber){
    for(int i = 0; i < applenumber; i++){
        DrawRectangleRec(Apple[i].rect, (Color){0,255, 255, 255});
    }
}


/*               LEVELS               */
void initwallsfirst(){
    int i = 0;
    for(int y = 0; y < GRIDSIZE; y++){
        for(int x = 0; x < GRIDSIZE; x++){
            if(
                (y==0 && x==12) ||
                (y==1 && (x>=2 && x<=5)) ||
                (y==2 && (x<=2 || (x>=8&&x<=11) || x==13)) ||
                (y==3 && (x>=11 && x!= 14)) ||
                (y==5 && ((x>=2 && x<=5) || x>=10)) ||
                (y==6 && (x>=5 && x<=11)) ||
                (y==7 && x>=13) ||
                (y==8 && (x>=4 && x!=14))||
                (y==9 && x==6) ||
                (y==10 && (x==6 || (x>=11 && x!=14))) ||
                (y==11 && (x<=4 || x==10)) ||
                (y==12 && x==10) ||
                (y==13 && x==11) ||
                (y==14 && x==11)
            ){
                WALL[i].x = x;
                WALL[i].y = y;
                WALL[i].rect.x = ((WINW - GRIDSIZE*TILESIZE)/2) + x*TILESIZE;
                WALL[i].rect.y = ((WINH - GRIDSIZE*TILESIZE)/2) + y*TILESIZE;
                WALL[i].rect.width = TILESIZE;
                WALL[i].rect.height = TILESIZE;
                i++;
            }
        }
    }
}
void initfirstlevel(){
    initwallsfirst();
    initapplesfirst();
}

void DrawWalls(object Wall[], int wallnumber){
    for(int i = 0; i < wallnumber; i++){
        DrawRectangleRec(Wall[i].rect, RED);
    }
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

void DrawSnake(object snakearr[]){
    for(int i = 0; i < snakelength; i++){
        DrawRectangleRec(snakearr[i].rect, GREEN);
    }
}

void SnakeConditions(){
    int bodycollision = 0;
    int wallcollision = 0;
    //checks body collisions
    for(int i = 1; i < snakelength; i++){
        if(CheckCollisionRecs(SNAKE[0].rect, SNAKE[i].rect)) bodycollision = 1;
    }
    //check wall collisions
    for(int i = 0; i < 100; i++){
        if(CheckCollisionRecs(SNAKE[0].rect, WALL[i].rect)) wallcollision = 1;
    }



    //check apple collisions
    for(int i = 0; i < 20; i++){
        if(CheckCollisionRecs(APPLE[i].rect, SNAKE[0].rect)){
            for(int j = i; j < 19; j++){
                APPLE[j] = APPLE[j+1];
            }
            snakelength++;
            score++;
        }
    }
    if(
        !CheckCollisionRecs(SNAKE[0].rect, MainGridRec) ||
        bodycollision ||
        wallcollision
    )
    {
        resetwalls();
        wallsloaded = 0;
        gamestate = GAMEOVER;
        snakelength = 3;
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
    int wallnumber;
    int applenumber;
    if(!wallsloaded){
        initfirstlevel();
        wallsloaded = 1;
        if(level == 1){
            wallnumber = 100;
            applenumber = 10;
        }
    }
    char stringscore[50];
    snprintf(stringscore, sizeof(stringscore), "Score : %d", score);
    snakemovent();
    SnakeConditions();
    BeginDrawing();
    ClearBackground(BLACK);
    DrawRectangleLinesEx(BorderRec, TILESIZE, RED);
    DrawRectangleRec(MainGridRec, gridcolor);
    DrawTextEx(GameFont, stringscore, (Vector2){TILESIZE*2, TILESIZE*2}, 24, 0, WHITE);
    DrawWalls(WALL, wallnumber);
    DrawApples(APPLE, applenumber);
    DrawSnake(SNAKE);
    EndDrawing();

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