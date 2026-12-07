#ifndef ENCYCLOPEDIASCENE_H
#define ENCYCLOPEDIASCENE_H

#include "Scene.h"

// list of every species --> sprite + name (green once photographed)
class EncyclopediaScene : public Scene
{
private:
    Entity *mBirdSprites[BIRD_COUNT] = {};

    // map of discovered birds 
    const bool *mDiscovered = nullptr;

public:
    static constexpr int   ROWS_PER_COLUMN = 7;
    static constexpr float ENTRY_WIDTH = 440.0f, ENTRY_HEIGHT = 54.0f,
                           ENTRY_SPACING = 62.0f;

    EncyclopediaScene();
    EncyclopediaScene(Vector2 origin, const char *bgHexCode);
    ~EncyclopediaScene();

    void setDiscoveredList(const bool *discovered) { mDiscovered = discovered; }

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // ENCYCLOPEDIASCENE_H
