#include "PhotoScene.h"

PhotoScene::PhotoScene() : Scene{ { 0.0f, 0.0f }, "#000000" } {}
PhotoScene::PhotoScene(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

PhotoScene::~PhotoScene() { shutdown(); }

void PhotoScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    // background image (based off of the existing sprites and stuff i had)
    mBackground = LoadTexture("assets/game/photo_bg.png");

    // bird pic
    std::map<Direction, std::vector<int>> photoAtlas = {
        {DOWN,  { (int) mBirdID }},
        {LEFT,  { (int) mBirdID }},
        {UP,    { (int) mBirdID }},
        {RIGHT, { (int) mBirdID }},
    };

    mBird = new Entity(
        { 270.0f, 255.0f },
        { 270.0f, 270.0f },
        "assets/game/bird_photos.png",
        ATLAS,
        { 4, 4 },
        photoAtlas,
        NPC
    );

    mBird->setFlipsWhenFacingRight(true); // faces right --> towards the text
}

void PhotoScene::update(float deltaTime)
{
    // nothing moves here --> main handles enter
}

void PhotoScene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    const BirdSpecies &bird = BIRD_SPECIES[mBirdID];

    // background
    Rectangle src = { 0.0f, 0.0f, (float) mBackground.width, (float) mBackground.height };
    Rectangle dst = { 0.0f, 0.0f, 1000.0f, 600.0f };
    DrawTexturePro(mBackground, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);

    // biiiiiiiiiird
    mBird->render();

    const char *caption = TextFormat("Spotted in the %s", BIOME_NAMES[bird.biome]);
    DrawText(caption, 270 - MeasureText(caption, 24) / 2, 445, 24, ColorFromHex("#4A4A4A"));

    // bird details
    if (mIsNewDiscovery)
    {
        const char *banner = "NEW BIRD DISCOVERED!";
        DrawText(banner, 710 - MeasureText(banner, 30) / 2, 100, 30, WHITE);
    }
    else
    {
        const char *banner = "Already in your collection";
        DrawText(banner, 710 - MeasureText(banner, 26) / 2, 102, 26, WHITE);
    }

    int nameSize = 46;
    while (MeasureText(bird.name, nameSize) > 400) nameSize -= 2;
    DrawText(bird.name, 710 - MeasureText(bird.name, nameSize) / 2, 175, nameSize,
             ColorFromHex("#1F3B2D"));

    Color rarityColour = ColorFromHex("#5B6770");                       // common
    if (bird.rarity == RARITY_UNCOMMON) rarityColour = ColorFromHex("#2E8B57");
    if (bird.rarity == RARITY_RARE)     rarityColour = ColorFromHex("#C77D0A");

    DrawText("Rarity",   530, 270, 24, GRAY);
    DrawText(RARITY_NAMES[bird.rarity],     680, 270, 28, rarityColour);

    DrawText("Habitat",  530, 320, 24, GRAY);
    DrawText(BIOME_NAMES[bird.biome],       680, 320, 28, ColorFromHex("#1F3B2D"));

    DrawText("Behavior", 530, 370, 24, GRAY);
    DrawText(BEHAVIOR_NAMES[bird.behavior], 680, 370, 28, ColorFromHex("#1F3B2D"));

    DrawText("Active",   530, 420, 24, GRAY);
    DrawText(ACTIVE_NAMES[bird.activeTime], 680, 420, 28, ColorFromHex("#1F3B2D"));

    const char *prompt = "Press ENTER to continue";
    DrawText(prompt, 710 - MeasureText(prompt, 26) / 2, 475, 26, ColorFromHex("#2E8B57"));
}

void PhotoScene::shutdown()
{
    if (mBackground.id != 0)
    {
        UnloadTexture(mBackground);
        mBackground = { 0 };
    }

    delete mBird;
    mBird = nullptr;
}
