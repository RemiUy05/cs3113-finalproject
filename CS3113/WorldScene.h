#ifndef WORLDSCENE_H
#define WORLDSCENE_H

#include "Scene.h"
#include "WorldMapData.h"

// main world --> big map to explore & photograph birds in
class WorldScene : public Scene
{
public:
    static constexpr float TILE_DIMENSION = 64.0f;
    static constexpr float PLAYER_SIZE = 192.0f;

    // bird spawning
    static constexpr int   MAX_ACTIVE_BIRDS = 14,
                           MAX_PER_SPECIES  = 2,
                           STARTING_BIRDS   = 8;
    // bird walk speed (px/sec) & collision box size
    static constexpr int   ROAMER_SPEED = 80, FOLLOWER_SPEED = 80,
                           FLEER_SPEED  = 73, CALM_SPEED     = 53;
    static constexpr float BIRD_COLLIDER_SIZE = 32.0f;

    // bird stays in a box of this many tiles
    // spawn points kept this far apart so boxes don't overlap
    static constexpr int   BIRD_AREA_TILES = 3;

    // fixed timestep --> 60 updates/sec, 1 frame = 1/60 sec
    static constexpr int   UPDATES_PER_SECOND = 60;

    // bird leaves after this many frames (7200 --> 120 sec)
    static constexpr int   BIRD_LIFETIME_FRAMES = 7200;

    // day/night take turns --> frames of each (7200 --> 120 sec, 4200 --> 70 sec)
    static constexpr int   DAY_FRAMES   = 7200,
                           NIGHT_FRAMES = 4200;

    // flown-away bird removed this far from the player
    static constexpr float FLY_AWAY_DESPAWN_DISTANCE = 700.0f;

    // running scares wandering/calm birds --> player faster than RUN_SPEED_THRESHOLD
    // within SCARE_DISTANCE makes it fly away
    static constexpr float SCARE_DISTANCE      = 260.0f,
                           RUN_SPEED_THRESHOLD = 300.0f;

    // music & footsteps
    static constexpr float MUSIC_VOLUME = 0.3f;
    static constexpr int   WALK_STEP_FRAMES    = 66,
                           RUNNING_STEP_FRAMES = 39;

    // bird calls --> random times, capped at once
    static constexpr int   MAX_SIMULTANEOUS_CALLS = 2;
    static constexpr int   MIN_FRAMES_BETWEEN_CALLS = 90,
                           CALL_INTERVAL_MIN         = 720,
                           CALL_INTERVAL_MAX         = 2100,
                           CALL_RETRY_MIN            = 60,
                           CALL_RETRY_MAX            = 240;
    static constexpr float VIEW_HALF_WIDTH           = 500.0f,
                           VIEW_HALF_HEIGHT          = 300.0f;

    // px --> how close to photograph a bird
    static constexpr float PHOTO_RANGE = 170.0f;

    static constexpr int   SPAWN_INTERVAL   = 120;   // frames --> between spawn attempts
    static constexpr float MIN_SPAWN_DISTANCE_FROM_PLAYER = 330.0f; // pixels


private:
    // every bird in the world --> empty slot = nullptr, mBirdIDs = species per slot
    Entity *mBirds[MAX_ACTIVE_BIRDS]   = {};
    BirdID  mBirdIDs[MAX_ACTIVE_BIRDS] = {};
    int     mBirdAges[MAX_ACTIVE_BIRDS] = {};
    Vector2 mBirdHomes[MAX_ACTIVE_BIRDS] = {};
    int     mSpawnTimer  = 0;
    // bird calls
    Sound   mBirdCalls[BIRD_COUNT] = {};
    int     mCallEndsAt[BIRD_COUNT] = {};
    int     mLastCallFrame = 0;
    int     mCallTimers[MAX_ACTIVE_BIRDS] = {};
    int     mFrameCount = 0;

    // walking sound
    int     mWalkTimer = 0;
    Vector2 mLastPlayerPosition = { 0.0f, 0.0f };

    bool    mWasNight = false;

    int     mTimeOfDay   = 0;

    float speciesWeight(int speciesID) const;

    int    countSpecies(BirdID id) const;
    BirdID pickRandomSpecies() const;
    bool   findSpawnPoint(const BirdSpecies &bird, Vector2 *position) const;
    bool   spawnBird();
    void   sendBirdFlying(int slot);
    bool   isOnScreen(Vector2 position) const;
    bool   playBirdCall(BirdID id);

public:
    WorldScene();
    WorldScene(Vector2 origin, const char *bgHexCode);
    ~WorldScene();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;

    int findBirdNearPlayer() const;

    void despawnBird(int slot);

    bool    isNight() const;

    int     getActiveBirdCount() const;
    Entity *getBird(int slot)    const { return mBirds[slot];   }
    BirdID  getBirdID(int slot)  const { return mBirdIDs[slot]; }

    Biome getBiomeAt(int col, int row) const;
};

#endif // WORLDSCENE_H
