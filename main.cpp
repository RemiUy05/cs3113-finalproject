/**
* Author: Remi Uy
* Assignment: Birdwarching
* Date due: 11/7/26 (but I present 11/14)
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/MenuScene.h"
#include "CS3113/WorldScene.h"
#include "CS3113/PhotoScene.h"
#include "CS3113/EncyclopediaScene.h"
#include "CS3113/Effects.h"
#include "CS3113/ShaderProgram.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

constexpr int WALK_SPEED       = 140,
              RUN_SPEED        = 416,
              WALK_FRAME_SPEED = 8,
              RUN_FRAME_SPEED  = 12;

// Global Variables
AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

Camera2D gCamera = { 0 };

Scene   *gCurrentScene   = nullptr;
std::map<SceneID, Scene *> gLevels = {};

// night shader
ShaderProgram gShader;
Vector2       gLightPosition = { 0.0f, 0.0f };

// scenes
WorldScene        *gWorld        = nullptr;
PhotoScene        *gPhoto        = nullptr;
EncyclopediaScene *gEncyclopedia = nullptr;

// sun/moon for the day night indicators
Texture2D gSunTexture  = {};
Texture2D gMoonTexture = {};

// list of birds pictured
bool gDiscovered[BIRD_COUNT] = {};

Effects *gEffects = nullptr;

// scene switching
SceneID gNextSceneID    = NO_SCENE;
bool    gIsFadingOut    = false;

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene)
{
    // world stays loaded while a photo is showing (so the player and the
    // birds are still there when we come back) instead of being reloaded.
    bool worldStaysLoaded = (gCurrentScene == gWorld &&
                             (scene == gPhoto || scene == gEncyclopedia));
    bool worldWasKept     = ((gCurrentScene == gPhoto || gCurrentScene == gEncyclopedia) &&
                             scene == gWorld);

    if (gCurrentScene && !worldStaysLoaded) gCurrentScene->shutdown();

    gCurrentScene = scene;

    if (!worldWasKept) gCurrentScene->initialise();

    // Scenes without a player (the menu, the photo) just look at the middle of the window
    if (gCurrentScene->getState().player != nullptr)
        gCamera.target = gCurrentScene->getState().player->getPosition();
    else
        gCamera.target = ORIGIN;

    // loading takes a moment --> don't count it as game time
    gPreviousTicks   = (float) GetTime();
    gTimeAccumulator = 0.0f;
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Birdwatching");
    InitAudioDevice();

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gSunTexture  = LoadTexture("assets/game/sun.png");
    gMoonTexture = LoadTexture("assets/game/moon.png");

    srand((unsigned int) time(NULL)); // so every run spawns birds differently

    gWorld = new WorldScene(ORIGIN, "#1B1B3A");
    gPhoto = new PhotoScene(ORIGIN, "#1B1B3A");
    gEncyclopedia = new EncyclopediaScene(ORIGIN, "#1B1B3A");
    gEncyclopedia->setDiscoveredList(gDiscovered);

    gLevels[MENU]       = new MenuScene(ORIGIN, "#1B1B3A");
    gLevels[MAIN_WORLD] = gWorld;
    gLevels[PHOTO]      = gPhoto;
    gLevels[ENCYCLOPEDIA] = gEncyclopedia;

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    gEffects = new Effects(ORIGIN, (float) SCREEN_WIDTH * 1.5f, (float) SCREEN_HEIGHT * 1.5f);
    gEffects->setEffectSpeed(1.5f); // a fade takes about 2/3 of a second

    switchToScene(gLevels[MENU]);
    gEffects->start(FADEIN);

    SetTargetFPS(FPS);
}

void processInput()
{
    // menu --> nter starts the game
    if (gCurrentScene == gLevels[MENU] && IsKeyPressed(KEY_ENTER))
        gNextSceneID = MAIN_WORLD;

    // world --> C takes pic of closest bird
    if (gCurrentScene == gWorld && IsKeyPressed(KEY_C) && gNextSceneID == NO_SCENE)
    {
        int slot = gWorld->findBirdNearPlayer();

        if (slot != -1)
        {
            BirdID id    = gWorld->getBirdID(slot);
            bool   isNew = !gDiscovered[id];

            gDiscovered[id] = true;                          // mark the species as discovered
            PlaySound(gCurrentScene->getState().cameraSound);
            gWorld->despawnBird(slot);                       // that bird leaves the world

            gPhoto->setBird(id, isNew);
            gNextSceneID = PHOTO;
        }
    }

    // world --> T opens the encyclopedia
    if (gCurrentScene == gWorld && IsKeyPressed(KEY_T) && gNextSceneID == NO_SCENE)
        gNextSceneID = ENCYCLOPEDIA;

    // encyclopedia --> T /enter goes back to the world
    if (gCurrentScene == gEncyclopedia && gNextSceneID == NO_SCENE &&
        (IsKeyPressed(KEY_T) || IsKeyPressed(KEY_ENTER)))
        gNextSceneID = MAIN_WORLD;

    // photo --> enter goes back to the world
    if (gCurrentScene == gPhoto && IsKeyPressed(KEY_ENTER))
        gNextSceneID = MAIN_WORLD;

    Entity *player = gCurrentScene->getState().player;

    if (player != nullptr) // player movement
    {
        player->resetMovement();

        if      (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  player->moveLeft();
        else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) player->moveRight();

        if      (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))   player->moveUp();
        else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) player->moveDown();

        // shift to run
        if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT))
        {
            player->setSpeed(RUN_SPEED);
            player->setFrameSpeed(RUN_FRAME_SPEED);
        }
        else
        {
            player->setSpeed(WALK_SPEED);
            player->setFrameSpeed(WALK_FRAME_SPEED);
        }

        // so walking diagonally isnt faster
        if (GetLength(player->getMovement()) > 1.0f) player->normaliseMovement();
    }

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        // cam follows the player but not out of the map
        Map    *map          = gCurrentScene->getState().map;
        Entity *player       = gCurrentScene->getState().player;
        Vector2 cameraTarget = ORIGIN;

        if (player != nullptr)
        {
            cameraTarget = player->getPosition();

            float minX = map->getLeftBoundary()   + ORIGIN.x,
                  maxX = map->getRightBoundary()  - ORIGIN.x,
                  minY = map->getTopBoundary()    + ORIGIN.y,
                  maxY = map->getBottomBoundary() - ORIGIN.y;

            if (cameraTarget.x < minX) cameraTarget.x = minX;
            if (cameraTarget.x > maxX) cameraTarget.x = maxX;
            if (cameraTarget.y < minY) cameraTarget.y = minY;
            if (cameraTarget.y > maxY) cameraTarget.y = maxY;
        }

        panCamera(&gCamera, &cameraTarget);
        gEffects->update(FIXED_TIMESTEP, &gCamera.target);

        // shaders light follows the player
        if (player != nullptr) gLightPosition = player->getPosition();
    }

    gTimeAccumulator = deltaTime;
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);

    // shader only applies to the world, not the menu or the photo
    if (gCurrentScene == gWorld)
    {
        gShader.begin();

        gShader.setVector2("lightPosition", gLightPosition);
        gShader.setInt("isNight", gWorld->isNight() ? 1 : 0);
    }

    gCurrentScene->render();

    if (gCurrentScene == gWorld) gShader.end();

    gEffects->render();

    EndMode2D();

    // the indicator only in world, not the other 2
    if (gCurrentScene == gWorld)
    {
        // top right of the screen --> a sun during the day, a moon at night
        bool      isNight = gWorld->isNight();
        Texture2D icon    = isNight ? gMoonTexture : gSunTexture;

        // small dark panel so the icon is easy to see on any background
        DrawRectangle(SCREEN_WIDTH - 110, 6, 104, 118, Fade(BLACK, 0.45f));

        Rectangle textureArea     = { 0.0f, 0.0f, (float) icon.width, (float) icon.height };
        Rectangle destinationArea = { SCREEN_WIDTH - 100.0f, 12.0f, 84.0f, 84.0f };

        DrawTexturePro(
            icon,
            textureArea,
            destinationArea,
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );

        const char *label = isNight ? "NIGHT" : "DAY";
        DrawText(label, SCREEN_WIDTH - 58 - MeasureText(label, 20) / 2, 98, 20, WHITE);
    }

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();

    delete gEffects;
    gEffects = nullptr;

    gShader.unload();

    UnloadTexture(gSunTexture);
    UnloadTexture(gMoonTexture);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        // scene can be switched out --> use fade out/in effects
        if (gNextSceneID == NO_SCENE)
            gNextSceneID = gCurrentScene->getState().nextSceneID;

        if (gNextSceneID != NO_SCENE && !gIsFadingOut)
        {
            gEffects->start(FADEOUT);
            gIsFadingOut = true;
        }

        if (gIsFadingOut && gEffects->getCurrentEffect() == NONE)
        {
            switchToScene(gLevels[gNextSceneID]);
            gEffects->start(FADEIN);

            gNextSceneID = NO_SCENE;
            gIsFadingOut = false;
        }

        render();
    }

    shutdown();

    return 0;
}
