#include "CS3113/cs3113.h"
#include <math.h>

/**
* Author: [Abdulrahman Albaoud]
* Assignment: Simple 2D Scene
* Date due: [02/14/2026]
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/


enum Direction { FORWARD, BACKWARD};

// Global Constants
constexpr int   SCREEN_WIDTH  = 1600 / 2,
                SCREEN_HEIGHT = 900 / 2,
                FPS           = 60,
                SIZE          = 200,
                FRAME_LIMIT   = 100;
constexpr float MAX_AMP       = 10.0f;

constexpr char    BG_COLOUR[]   = "#000000";
constexpr Vector2 ORIGIN        = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
constexpr Vector2 ORIGIN_GOKU   = { ORIGIN.x + 300, ORIGIN.y + 200};
constexpr Vector2 ORIGIN_VEGETA = { ORIGIN.x - 110, ORIGIN.y + 30};
constexpr Vector2 BASE_SIZE     = { (float) SIZE, (float) SIZE };
constexpr float   LIMIT_TIME    = 2.0f;
constexpr float   LIMIT_ANGLE   = 10.0f;

constexpr char BACKGROUND[]   = "assets/Wastelands.png";
constexpr char GOKU_ONE[]     = "assets/Goku_Pose_One.png";
constexpr char GOKU_TWO[]     = "assets/Goku_Pose_Two.png";
constexpr char GOKU_THREE[]   = "assets/Goku_Pose_Three.png";
constexpr char GOKU_FOUR[]    = "assets/Goku_Pose_Four.png";
constexpr char GOKU_AURA[]    = "assets/Goku_Aura.png";
constexpr char GOKU_BEAM[]    = "assets/Goku_Beam.png";
constexpr char VEGETA_ONE[]   = "assets/Vegeta_Pose_One.png";
constexpr char VEGETA_TWO[]   = "assets/Vegeta_Pose_Two.png";
constexpr char VEGETA_THREE[] = "assets/Vegeta_Pose_Three.png";





//Place holder
auto COLOR_BACKGROUND = WHITE;
auto COLOR_GOKU       = WHITE;


// Global Variables
AppStatus gAppStatus           = RUNNING;
float     gScaleFactor         = SIZE,
          gAngle               = 0.0f,
          gAngleAura           = 0.0f,
          gAngleVegetaAura     = 0.0f,
          gPulseTime           = 0.0f,
          gFrametime           = 0.0f,
          gPreviousTicks       = 0.0f,
          gBackgroundX         = 0.0f,
          gRevealPercent       = 0.3f,
          gBackgroundY         = 0.0f;


Direction gDriection     = FORWARD;

bool      gAura          = false;
bool      gBeam          = false;



Vector2   gPosition        = ORIGIN;
Vector2   gScale           = BASE_SIZE;
Vector2   gPositionGoku    = ORIGIN_GOKU;
Vector2   gPositionVegeta  = ORIGIN_VEGETA;
Vector2   gScaleAura       = BASE_SIZE;

Texture2D gTexture,
          gBackgroundTexture,
          gGokuTextureOne,
          gGokuTextureTwo,
          gGokuTextureThree,
          gGokuTextureFour,
          gGokuTextureAura,
          gGokuTextureBeam,
          gGokuTextureChanger,
          gVegetaTextureOne,
          gVegetaTextureTwo,
          gVegetaTextureThree,
          gVegetaTextureBeam,
          gVegetaTextureChanger;


Music     gMusic;
Music     gKaioken;
Music     gKamehameha;
Music     gGalickGun;

// Function Declarations
void initialise();
void processInput();
void update();
void render();
void shutdown();

// Function Definitions
void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Project 1");

    gBackgroundTexture    = LoadTexture(BACKGROUND)  ;
    gGokuTextureOne       = LoadTexture(GOKU_ONE)    ;
    gGokuTextureTwo       = LoadTexture(GOKU_TWO)    ;
    gGokuTextureThree     = LoadTexture(GOKU_THREE)  ;
    gGokuTextureFour      = LoadTexture(GOKU_FOUR)   ;
    gGokuTextureAura      = LoadTexture(GOKU_AURA)   ;
    gGokuTextureBeam      = LoadTexture(GOKU_BEAM)   ;
    gVegetaTextureOne     = LoadTexture(VEGETA_ONE)  ;
    gVegetaTextureTwo     = LoadTexture(VEGETA_TWO)  ;
    gVegetaTextureThree   = LoadTexture(VEGETA_THREE);
    gVegetaTextureBeam    = LoadTexture(GOKU_BEAM)   ;
    gGokuTextureChanger   = gGokuTextureOne          ;
    gVegetaTextureChanger = gVegetaTextureOne        ;



    SetTargetFPS(FPS);

    InitAudioDevice();
    gMusic   = LoadMusicStream("assets/Rising_Force.mp3");
    gKaioken = LoadMusicStream("assets/KAIOKEN.mp3");
    SetMusicVolume(gMusic, 0.4f);
    SetMusicVolume(gKaioken,1.0f);
    PlayMusicStream(gMusic);
    PlayMusicStream(gKaioken);

    gKamehameha   = LoadMusicStream("assets/Kamehameha.mp3");
    gGalickGun = LoadMusicStream("assets/GalickGun.mp3");
    SetMusicVolume(gKamehameha, 0.6f);
    SetMusicVolume(gGalickGun,0.1f);
    PlayMusicStream(gGalickGun);
    PlayMusicStream(gKamehameha);
    SeekMusicStream(gGalickGun, 5.0f);


}

void processInput() 
{
    if (WindowShouldClose()) gAppStatus = TERMINATED;
}



void update() 
{
    /**
     * @todo Calculate delta time
     */

     float ticks = (float) GetTime();
     float deltaTime = ticks - gPreviousTicks;
     gPreviousTicks = ticks;
     UpdateMusicStream(gMusic);


    /**
     * @todo Apply delta time to the time-dependent logic
     */
    gPulseTime += 100.0f * deltaTime;
    gFrametime += 1.0f;


    if(gPositionVegeta.y > gPosition.y -50){gPositionVegeta.y -= 1.0f;}
    if(250 <gFrametime && gFrametime < 550)
    {
     UpdateMusicStream(gKaioken);
    }
    if(450 <gFrametime)
    {
        gPositionGoku.x   = ORIGIN_GOKU.x + 1 * cos(gPulseTime/2);
        gPositionGoku.y   = ORIGIN_GOKU.y + 1 * sin(gPulseTime/2);
        gPositionVegeta.x = ORIGIN_VEGETA.x + 1 * sin(gPulseTime/2);
        gPositionVegeta.y = (gPosition.y - 50) + 1 * cos(gPulseTime/2);

        //gPositionGoku.x += 1.0f * gDriection == FORWARD ? 1 : -1;
        //gPositionGoku.y += 1.0f * gDriection == FORWARD ? 1 : -1;
        

        gScaleAura = {
            BASE_SIZE.x + MAX_AMP * cos(gPulseTime / 4),
            BASE_SIZE.y + MAX_AMP * sin(gPulseTime / 4)
        };
        gAngleAura       += 1.0f * gDriection == FORWARD ? 1 : -1;
        gAngleVegetaAura += 2.0f * gDriection == FORWARD ? 1 : -1;

        if      (gAngleAura >  LIMIT_ANGLE) gDriection = BACKWARD;
        else if (gAngleAura < -LIMIT_ANGLE) gDriection = FORWARD;
    }
    

    if(700 < gFrametime && gFrametime <1160)
    {
        UpdateMusicStream(gKamehameha);
        UpdateMusicStream(gGalickGun);
    }

    /**
     * @todo Switch member every 100 fames
     */
         if (gFrametime <= 249) {
            gGokuTextureChanger   = gGokuTextureOne;
            gVegetaTextureChanger = gVegetaTextureOne;
        }
    else if (gFrametime == 250) {
        
        gGokuTextureChanger = gGokuTextureTwo ;
        gAura = true;
    }

    else if (gFrametime == 450) {
        gGokuTextureChanger = gGokuTextureThree;
        gVegetaTextureChanger = gVegetaTextureTwo;
        COLOR_BACKGROUND = RED;
    }
    
    else if (gFrametime >= 1000) {
        gGokuTextureChanger = gGokuTextureFour ;
        gVegetaTextureChanger = gVegetaTextureThree ;
        gBeam = true;
        gRevealPercent *= 1.01f;
        if (gRevealPercent > 1.0f) gRevealPercent = 1.0f;
        
        if      (static_cast<int>(gFrametime) % 100 == 0) {COLOR_BACKGROUND = PURPLE;}
        else if (static_cast<int>(gFrametime) % 100 == 50) {COLOR_BACKGROUND = RED;}
    }



    if(gFrametime == 2500) {
        
        gFrametime = 0.0f;
        gAura      = false;
        gBeam      = false;
        COLOR_BACKGROUND = WHITE;
        COLOR_GOKU = WHITE;
        gAngleAura = 0.0f;
        gAngleVegetaAura = 0.0f;
        gPositionVegeta.y = ORIGIN_VEGETA.y;
        gRevealPercent = 0.3f;
        SeekMusicStream(gKaioken, 0.0f);
        SeekMusicStream(gKamehameha, 0.0f);
        SeekMusicStream(gGalickGun, 5.0f);
    }

}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));



    Rectangle textureAreaBackground = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gBackgroundTexture.width),
        static_cast<float>(gBackgroundTexture.height)
    };


    // Destination rectangle – centred on gPosition
    Rectangle destinationAreaBackground = {
        gPosition.x - 200,
        gPosition.y - 50,
        static_cast<float>(gBackgroundTexture.width) *1.55f,
        static_cast<float>(gBackgroundTexture.height)* 1.19f
    };


    Rectangle textureAreaGoku = {
            // top-left corner
        0.0f, 0.0f,

            // bottom-right corner (of texture)
        static_cast<float>(gGokuTextureChanger.width),
        static_cast<float>(gGokuTextureChanger.height)
    };

    Rectangle destinationAreaGoku = {
        gPositionGoku.x,
        gPositionGoku.y,
        static_cast<float>(gScale.x),
        static_cast<float>(gScale.y)
    };

    Rectangle textureAreaVegeta = {
            // top-left corner
        0.0f, 0.0f,

            // bottom-right corner (of texture)
        static_cast<float>(gVegetaTextureChanger.width),
        static_cast<float>(gVegetaTextureChanger.height)
    };

    Rectangle destinationAreaVegeta = {
        gPositionVegeta.x,
        gPositionVegeta.y,
        static_cast<float>(gScale.x),
        static_cast<float>(gScale.y)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 objectOrigin = {
        static_cast<float>(gScale.x),
        static_cast<float>(gScale.y)
    };


    Rectangle textureAreaGokuAura = {
        0.0f, 0.0f,

        static_cast<float>(gGokuTextureAura.width),
        static_cast<float>(gGokuTextureAura.height)
    };

    Rectangle destinationAreaGokuAura = {
        gPositionGoku.x - 35 ,
        gPositionGoku.y - 55 ,
        static_cast<float>(gScaleAura.x) * 1.4f,
        static_cast<float>(gScaleAura.y) * 1.4f
    };

    Rectangle destinationAreaVegetaAura = {
        gPositionVegeta.x - 35 ,
        gPositionVegeta.y - 55 ,
        static_cast<float>(gScaleAura.x) * 1.3f,
        static_cast<float>(gScaleAura.y) * 1.3f
    };

    Rectangle textureAreaGokuBeam = {
        0.0f, 0.0f,
        -static_cast<float>(gGokuTextureBeam.width) * gRevealPercent,
        static_cast<float>(gGokuTextureBeam.height),
    };


    Rectangle destinationAreaGokuBeam = {
        gPositionGoku.x - 170,
        gPositionGoku.y - 60,
        static_cast<float>(gScale.x),
        static_cast<float>(gScale.y)
    };

    Rectangle textureAreaVegetaBeam = {
        0.0f, 0.0f,
        -static_cast<float>(gGokuTextureBeam.width) * gRevealPercent,
        static_cast<float>(gGokuTextureBeam.height),
    };

    Rectangle destinationAreaVegetaBeam = {
        gPositionVegeta.x + 25,
        gPositionVegeta.y - 150,
        -static_cast<float>(gScale.x),
        static_cast<float>(gScale.y)
    };

    // Render the texture on screen
    DrawTexturePro(
        gBackgroundTexture, 
        textureAreaBackground, 
        destinationAreaBackground, 
        objectOrigin, 
        gAngle, 
        COLOR_BACKGROUND
    );


    DrawTexturePro(
        gGokuTextureChanger, 
        textureAreaGoku, 
        destinationAreaGoku, 
        objectOrigin, 
        gAngle, 
        COLOR_GOKU
    );

    DrawTexturePro(
        gVegetaTextureChanger, 
        textureAreaVegeta, 
        destinationAreaVegeta, 
        objectOrigin, 
        gAngle, 
        WHITE
    );

    DrawTexturePro(
        gGokuTextureAura, 
        textureAreaGokuAura, 
        destinationAreaVegetaAura, 
        objectOrigin,
        gAngleVegetaAura, 
        VIOLET
    );


    if(gAura)
    {
        DrawTexturePro(
            gGokuTextureAura, 
            textureAreaGokuAura, 
            destinationAreaGokuAura, 
            objectOrigin,
            gAngleAura, 
            WHITE
    );
    }

    if(gBeam)
    {
        DrawTexturePro(
            gGokuTextureBeam, 
            textureAreaGokuBeam, 
            destinationAreaGokuBeam, 
            objectOrigin,
            (gAngle + 30), 
            WHITE
        );
        DrawTexturePro(
            gGokuTextureBeam, 
            textureAreaVegetaBeam, 
            destinationAreaVegetaBeam, 
            objectOrigin,
            (gAngle - 136), 
            DARKPURPLE
        );
    };

    EndDrawing();
}

void shutdown() { 
    
    CloseWindow();
    UnloadTexture(gBackgroundTexture);
    UnloadTexture(gGokuTextureOne);
    UnloadTexture(gGokuTextureTwo);
    UnloadTexture(gGokuTextureThree);
    UnloadTexture(gGokuTextureFour);
    UnloadTexture(gGokuTextureAura);
    UnloadTexture(gGokuTextureBeam);
    UnloadTexture(gVegetaTextureBeam);
    UnloadTexture(gVegetaTextureOne);
    UnloadTexture(gVegetaTextureTwo);
    UnloadTexture(gVegetaTextureThree);
    UnloadMusicStream(gMusic);
    UnloadMusicStream(gKaioken);
    CloseAudioDevice(); 
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}