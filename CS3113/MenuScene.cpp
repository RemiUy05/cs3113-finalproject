#include "MenuScene.h"

MenuScene::MenuScene() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

MenuScene::MenuScene(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

MenuScene::~MenuScene() { shutdown(); }

void MenuScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    // background map
    mGameState.map = new Map(
        MENU_COLS, MENU_ROWS,        // map grid cols & rows
        mLevelData,                  // grid data
        "assets/game/tileset.png",   // texture filepath
        TILE_DIMENSION,              // tile size
        8, 5,                        // texture cols & rows
        mOrigin                      // in-game origin
    );

    // the birds flying by
    BirdID species[MENU_BIRD_COUNT] = {
        BIRD_BLUE_JAY, BIRD_NORTHERN_CARDINAL, BIRD_CHICKADEE,
        BIRD_AMERICAN_ROBIN, BIRD_EURASIAN_NUTHATCH, BIRD_DOVE
    }; // i picked the ones that i thought were like cool n recognizable. the eurasian nuthatch was like cool idk
    float heights[MENU_BIRD_COUNT] = { 0.10f, 0.28f, 0.45f, 0.62f, 0.80f, 0.92f };
    int   speeds[MENU_BIRD_COUNT]  = {   70,    55,    90,    60,    80,    50   };

    for (int i = 0; i < MENU_BIRD_COUNT; i++)
    {
        const BirdSpecies &bird = BIRD_SPECIES[species[i]];

        // birds fly to the left
        std::vector<int> flapFrames;
        for (int f = 0; f < bird.frameCount; f++) flapFrames.push_back(bird.flapFirstFrame + f);

        std::map<Direction, std::vector<int>> birdAnimationAtlas = {
            {DOWN,  flapFrames},
            {LEFT,  flapFrames},
            {UP,    flapFrames},
            {RIGHT, flapFrames},
        };

        // spread across the screen at the start
        Vector2 position = {
            mOrigin.x * 2.0f * (i / (float) MENU_BIRD_COUNT) + 80.0f,
            mOrigin.y * 2.0f * heights[i]
        };

        mBirds[i] = new Entity(
            position,
            { BIRD_SIZE, BIRD_SIZE },
            bird.spriteSheetPath,
            ATLAS,
            { (float) bird.sheetRows, (float) bird.sheetColumns },
            birdAnimationAtlas,
            NPC
        );

        mBirds[i]->setAIType(WANDERER);
        mBirds[i]->setSpeed(speeds[i]);
        mBirds[i]->setFrameSpeed(10);
    }
}

void MenuScene::update(float deltaTime)
{
    for (int i = 0; i < MENU_BIRD_COUNT; i++)
    {
        mBirds[i]->update(
            deltaTime,
            nullptr,
            nullptr,
            nullptr,
            0
        );

        // left the screen --> comes back on the right
        Vector2 position = mBirds[i]->getPosition();

        if (position.x < -BIRD_SIZE)
        {
            position.x = mOrigin.x * 2.0f + BIRD_SIZE;
            mBirds[i]->setPosition(position);
        }
    }
}

void MenuScene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.map->render();

    // camera never moves --> plain screen coords
    const char *title    = "BIRDWATCHING";
    const char *subtitle = "Find and photograph every bird in the park";
    const char *start    = "Press ENTER to start";

    DrawRectangle(mOrigin.x - 400, mOrigin.y - 250, 800, 500, Fade(BLACK, 0.6f));

    // birds in front of the panel
    for (int i = 0; i < MENU_BIRD_COUNT; i++) mBirds[i]->render();

    DrawText(title, mOrigin.x - MeasureText(title, 72) / 2, mOrigin.y - 225, 72, WHITE);
    DrawText(subtitle, mOrigin.x - MeasureText(subtitle, 22) / 2, mOrigin.y - 140, 22, LIGHTGRAY);

    DrawText("HOW TO PLAY", mOrigin.x - MeasureText("HOW TO PLAY", 26) / 2, mOrigin.y - 90, 26, YELLOW);
    DrawText("WASD / Arrow keys ... walk",          mOrigin.x - 230, mOrigin.y - 50,  24, WHITE);
    DrawText("Hold SHIFT .......... run",           mOrigin.x - 230, mOrigin.y - 15,  24, WHITE);
    DrawText("C ................... photograph a nearby bird", mOrigin.x - 230, mOrigin.y + 20, 24, WHITE);
    DrawText("T ................... bird encyclopedia",        mOrigin.x - 230, mOrigin.y + 55, 24, WHITE);

    DrawText(start, mOrigin.x - MeasureText(start, 36) / 2, mOrigin.y + 150, 36, GREEN);
}

void MenuScene::shutdown()
{
    for (int i = 0; i < MENU_BIRD_COUNT; i++)
    {
        delete mBirds[i];
        mBirds[i] = nullptr;
    }

    delete mGameState.map;
    mGameState.map = nullptr;
}
