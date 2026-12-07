#ifndef PHOTOSCENE_H
#define PHOTOSCENE_H

#include "Scene.h"

// after a photo --> big picture, name & details
class PhotoScene : public Scene
{
private:
    Texture2D mBackground = { 0 };
    Entity   *mBird       = nullptr;

    BirdID mBirdID = BIRD_BLUE_JAY;
    bool   mIsNewDiscovery = false;

public:
    static constexpr float TILE_DIMENSION = 64.0f;

    PhotoScene();
    PhotoScene(Vector2 origin, const char *bgHexCode);
    ~PhotoScene();

    // which bird was photographed + if 1st time
    void setBird(BirdID id, bool isNewDiscovery)
        { mBirdID = id; mIsNewDiscovery = isNewDiscovery; }

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // PHOTOSCENE_H
