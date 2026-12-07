#include "EncyclopediaScene.h"

EncyclopediaScene::EncyclopediaScene() : Scene{ { 0.0f, 0.0f }, "#000000" } {}
EncyclopediaScene::EncyclopediaScene(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

EncyclopediaScene::~EncyclopediaScene() { shutdown(); }

// entry i's top-left corner --> 2 columns
Vector2 entryPosition(int i)
{
    int column = i / EncyclopediaScene::ROWS_PER_COLUMN;
    int row    = i % EncyclopediaScene::ROWS_PER_COLUMN;

    return { 40.0f + column * 470.0f, 105.0f + row * EncyclopediaScene::ENTRY_SPACING };
}

// create encyclopedia for all birds --> 1 sprite per specie 
void EncyclopediaScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    // 1 sprite per species from the photo scene atlas
    for (int i = 0; i < BIRD_COUNT; i++)
    {
        std::map<Direction, std::vector<int>> spriteAtlas = {
            {DOWN,  { i }},
            {LEFT,  { i }},
            {UP,    { i }},
            {RIGHT, { i }},
        };

        Vector2 entry = entryPosition(i);

        mBirdSprites[i] = new Entity(
            { entry.x + 36.0f, entry.y + ENTRY_HEIGHT / 2.0f },
            { 52.0f, 52.0f },
            "assets/game/bird_photos.png",
            ATLAS,
            { 4, 4 },
            spriteAtlas,
            NPC
        );

        mBirdSprites[i]->setFlipsWhenFacingRight(true); // faces right --> towards its name
    }
}

void EncyclopediaScene::update(float deltaTime)
{
    // nothing moves here --> main handles T/enter
}

void EncyclopediaScene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    // background --> 5 green bands, darker at top
    const char *backgroundColours[5] = { "#1F3B2D", "#244434", "#294E3B", "#2D5842", "#2F5E46" };

    for (int i = 0; i < 5; i++)
        DrawRectangle(0, i * 120, 1000, 120, ColorFromHex(backgroundColours[i]));

    // header
    const char *title = "BIRD ENCYCLOPEDIA";
    DrawText(title, 500 - MeasureText(title, 44) / 2, 18, 44, WHITE);

    int found = 0;
    for (int i = 0; i < BIRD_COUNT; i++)
        if (mDiscovered != nullptr && mDiscovered[i]) found++;

    const char *progress = TextFormat("Discovered %d / %d", found, BIRD_COUNT);
    DrawText(progress, 500 - MeasureText(progress, 22) / 2, 68, 22, LIGHTGRAY);

    // list
    Color foundGreen = ColorFromHex("#5CE07A");

    for (int i = 0; i < BIRD_COUNT; i++)
    {
        const BirdSpecies &bird = BIRD_SPECIES[i];
        bool isFound = (mDiscovered != nullptr && mDiscovered[i]);
        Vector2 entry = entryPosition(i);

        // entry bg --> greener once found
        DrawRectangle(entry.x, entry.y, ENTRY_WIDTH, ENTRY_HEIGHT,
                      isFound ? Fade(foundGreen, 0.22f) : Fade(WHITE, 0.08f));

        mBirdSprites[i]->render();

        // name --> white until photographed, then green
        int nameSize = 26;
        while (MeasureText(bird.name, nameSize) > 340) nameSize -= 2;

        DrawText(bird.name, entry.x + 80, entry.y + 7, nameSize, isFound ? foundGreen : WHITE);

        if (isFound)
        {
            const char *details = TextFormat("%s  |  %s  |  %s", RARITY_NAMES[bird.rarity],
                                            BIOME_NAMES[bird.biome], ACTIVE_NAMES[bird.activeTime]);
            DrawText(details, entry.x + 80, entry.y + 34, 16, LIGHTGRAY);
        }
        else
            DrawText("Not found yet", entry.x + 80, entry.y + 34, 16, GRAY);
    }

    const char *hint = "Press T or ENTER to return";
    DrawText(hint, 500 - MeasureText(hint, 22) / 2, 555, 22, LIGHTGRAY);
}

void EncyclopediaScene::shutdown()
{
    for (int i = 0; i < BIRD_COUNT; i++)
    {
        delete mBirdSprites[i];
        mBirdSprites[i] = nullptr;
    }
}
