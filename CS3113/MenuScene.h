#ifndef MENUSCENE_H
#define MENUSCENE_H

#include "Scene.h"

constexpr int MENU_COLS = 21,
              MENU_ROWS = 13;

constexpr int MENU_BIRD_COUNT = 6;

// title screen --> background, flying birds, title + instructions
class MenuScene : public Scene
{
private:
    Entity *mBirds[MENU_BIRD_COUNT];

    unsigned int mLevelData[MENU_COLS * MENU_ROWS] = {
         1,  1,  1,  1,  1,  1,  7,  1,  4,  1,  7,  1,  4,  1,  6,  1,  7,  6,  7,  6,  1,
         6,  1,  6,  4,  1,  1,  6,  1,  1,  5,  1,  1,  5,  4,  1,  1,  7,  1,  1,  5,  1,
         7,  1,  7,  1,  7,  1,  1,  6,  1,  1,  1,  4,  1,  1,  1,  1,  1,  1,  7,  1,  6,
         7,  1,  4,  1,  1,  1,  4,  1,  1,  1,  1,  5,  7,  1,  1,  1,  4,  1,  4,  6,  1,
         1,  7,  4,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  5,  1,  1,  7,  1,  7,
         5,  7,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  7,  1,  1,  5,  5,  1,
         1,  4,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
         1,  1,  1,  6,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  4,  1,  1,  1,  4,  1,  5,
         7, 13,  9,  9, 17,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  7,  1,  1,
         4, 12,  2,  2, 16,  5,  1,  1,  1,  1,  1,  1,  6,  1,  1,  1, 29, 25, 25, 33,  5,
         1, 12,  2,  2, 16,  1,  1,  1,  1,  1,  1,  5,  1,  1,  1,  7, 28,  0,  0, 32,  1,
         5, 14, 10, 10, 18,  7,  4,  1,  1,  7,  5,  1,  5,  1,  1,  5, 30, 26, 26, 34,  1,
         1,  1,  1,  1,  6,  5,  1,  1,  7,  4,  7,  1,  1,  6,  7,  1,  1,  1,  1,  1,  1

    };

public:
    static constexpr float TILE_DIMENSION = 48.0f; // 16px art, drawn at 3x
    static constexpr float BIRD_SIZE      = 64.0f; // 16px frame, drawn at 4x

    MenuScene();
    MenuScene(Vector2 origin, const char *bgHexCode);
    ~MenuScene();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // MENUSCENE_H
