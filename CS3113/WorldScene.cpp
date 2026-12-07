#include "WorldScene.h"

WorldScene::WorldScene() : Scene{ { 0.0f, 0.0f }, "#000000" } {}
WorldScene::WorldScene(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

WorldScene::~WorldScene() { shutdown(); }

void WorldScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    // map
    mGameState.map = new Map(
        WORLD_COLS, WORLD_ROWS,
        (unsigned int *) WORLD_DATA,
        "assets/game/tileset.png",
        TILE_DIMENSION,
        8, 5,
        mOrigin
    );

    // world pos of the spawn tile's centre
    mGameState.spawnPoint = {
        mGameState.map->getLeftBoundary() + (WORLD_SPAWN_COL + 0.5f) * TILE_DIMENSION,
        mGameState.map->getTopBoundary()  + (WORLD_SPAWN_ROW + 0.5f) * TILE_DIMENSION
    };

    // plaeyr
    std::map<Direction, std::vector<int>> playerAnimationAtlas = {
        {DOWN,  {  0,  1,  2,  3 }},
        {UP,    {  4,  5,  6,  7 }},
        {LEFT,  {  8,  9, 10, 11 }},
        {RIGHT, { 12, 13, 14, 15 }},
    };

    mGameState.player = new Entity(
        mGameState.spawnPoint,
        { PLAYER_SIZE, PLAYER_SIZE },
        "assets/game/player.png",
        ATLAS,
        { 4, 4 },
        playerAnimationAtlas,
        PLAYER
    );

    mGameState.player->setColliderDimensions({ 41.0f, 41.0f });
    mGameState.player->setDirection(DOWN);

    // sound
    mGameState.cameraSound = LoadSound("assets/game/camera.mp3");
    mGameState.walkSound   = LoadSound("assets/game/soumages-walking-on-grass-363353.mp3");

    //  morning --> day,midnight tale --> night (all of the other music sounded so creepy?? i dont know if this is fully the vibe but it was the one i liked the most)
    // both always play, unwanted one just has volume 0
    mGameState.bgm = LoadMusicStream("assets/game/Morning.mp3");
    SetMusicVolume(mGameState.bgm, MUSIC_VOLUME);

    mGameState.nightBgm = LoadMusicStream("assets/game/Midnight_Tale.mp3");
    SetMusicVolume(mGameState.nightBgm, 0.0f);

    PlayMusicStream(mGameState.bgm);
    PlayMusicStream(mGameState.nightBgm);

    mWasNight           = false;
    mWalkTimer          = 0;
    mLastPlayerPosition = mGameState.player->getPosition();

    for (int i = 0; i < BIRD_COUNT; i++)
    {
        mBirdCalls[i]  = LoadSound(BIRD_SPECIES[i].callSound);
        mCallEndsAt[i] = 0;
    }

    mFrameCount    = 0;
    mLastCallFrame = -MIN_FRAMES_BETWEEN_CALLS; // 1st call can go right away

    // birds
    for (int i = 0; i < MAX_ACTIVE_BIRDS; i++) mBirds[i] = nullptr;
    mSpawnTimer = 0;
    mTimeOfDay  = 0;

    for (int i = 0; i < STARTING_BIRDS; i++) spawnBird();
}

void WorldScene::update(float deltaTime)
{
    mGameState.player->update(
        deltaTime,
        nullptr,
        mGameState.map,
        nullptr,
        0
    );

    // birds run their AI --> stopped by water/shrubs like the player
    for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
    {
        if (mBirds[i] == nullptr) continue;

        // too long without a photo --> bird disappears, timeout
        mBirdAges[i]++;

        if (mBirdAges[i] >= BIRD_LIFETIME_FRAMES)
        {
            despawnBird(i);
            continue;
        }

        // flying away --> over everything, so no map
        Map *birdMap = (mBirds[i]->getAIState() == FLYING) ? nullptr : mGameState.map;

        mBirds[i]->update(
            deltaTime,
            mGameState.player,
            birdMap,
            nullptr,
            0
        );

        // flown far enough --> gone
        if (mBirds[i]->getAIState() == FLYING &&
            Vector2Distance(mBirds[i]->getPosition(), mGameState.player->getPosition()) >
            FLY_AWAY_DESPAWN_DISTANCE)
            despawnBird(i);

        // on screen --> calls when its timer runs out, then waits a random time
        // can't call now --> retries soon
        if (mBirds[i] != nullptr && mBirds[i]->getAIState() != FLYING)
        {
            mCallTimers[i]--;

            if (mCallTimers[i] <= 0)
            {
                if (isOnScreen(mBirds[i]->getPosition()) && playBirdCall(mBirdIDs[i]))
                    mCallTimers[i] = randomBetween(CALL_INTERVAL_MIN, CALL_INTERVAL_MAX);
                else
                    mCallTimers[i] = randomBetween(CALL_RETRY_MIN, CALL_RETRY_MAX);
            }
        }
    }

    // time passes
    mTimeOfDay++;
    if (mTimeOfDay >= DAY_FRAMES + NIGHT_FRAMES) mTimeOfDay -= DAY_FRAMES + NIGHT_FRAMES;

    mFrameCount++;

    // music --> day/night swap changes which song is heard
    if (isNight() != mWasNight)
    {
        mWasNight = isNight();

        SetMusicVolume(mGameState.bgm,      mWasNight ? 0.0f : MUSIC_VOLUME);
        SetMusicVolume(mGameState.nightBgm, mWasNight ? MUSIC_VOLUME : 0.0f);
    }

    UpdateMusicStream(mGameState.bgm);
    UpdateMusicStream(mGameState.nightBgm);

    // walk sound --> loops while moving
    Vector2 playerPosition = mGameState.player->getPosition();

    if (Vector2Distance(playerPosition, mLastPlayerPosition) > 0.1f)
    {
        mWalkTimer--;

        if (mWalkTimer <= 0)
        {
            PlaySound(mGameState.walkSound);

            bool isRunning = mGameState.player->getSpeed() >= RUN_SPEED_THRESHOLD;

            mWalkTimer = isRunning ? RUNNING_STEP_FRAMES : WALK_STEP_FRAMES;
        }
    }
    else
        mWalkTimer = 0;

    mLastPlayerPosition = playerPosition;

    // birds out of their time of day fly away (day birds at night, owl by day), few at a time
    for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
    {
        if (mBirds[i] == nullptr || mBirds[i]->getAIState() == FLYING) continue;

        ActiveTime activeTime = BIRD_SPECIES[mBirdIDs[i]].activeTime;

        bool outOfTime = (activeTime == ACTIVE_DAY   &&  isNight()) ||
                         (activeTime == ACTIVE_NIGHT && !isNight());

        if (outOfTime && rand() % 300 == 0) sendBirdFlying(i);
    }

    // running near a wandering/calm bird --> it flies away (friendly/shy aren't scared)
    Entity *player = mGameState.player;
    bool playerIsRunning = player->getSpeed() >= RUN_SPEED_THRESHOLD &&
                           GetLength(player->getMovement()) != 0.0f;

    if (playerIsRunning)
    {
        for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
        {
            if (mBirds[i] == nullptr || mBirds[i]->getAIState() == FLYING) continue;

            BirdBehavior behavior = BIRD_SPECIES[mBirdIDs[i]].behavior;

            if ((behavior == BEHAVIOR_WANDERING || behavior == BEHAVIOR_CALM) &&
                Vector2Distance(mBirds[i]->getPosition(), player->getPosition()) < SCARE_DISTANCE)
                sendBirdFlying(i);
        }
    }

    // every SPAWN_INTERVAL frames --> try to spawn a bird
    mSpawnTimer++;

    if (mSpawnTimer >= SPAWN_INTERVAL)
    {
        mSpawnTimer = 0;
        spawnBird();
    }
}

void WorldScene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.map->render();

    for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
        if (mBirds[i] != nullptr) mBirds[i]->render();

    mGameState.player->render();
}

void WorldScene::shutdown()
{
    for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
    {
        delete mBirds[i];
        mBirds[i] = nullptr;
    }

    delete mGameState.player;
    mGameState.player = nullptr;

    UnloadSound(mGameState.cameraSound);
    mGameState.cameraSound = {};

    UnloadSound(mGameState.walkSound);
    mGameState.walkSound = {};

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadMusicStream(mGameState.nightBgm);
    mGameState.nightBgm = {};

    for (int i = 0; i < BIRD_COUNT; i++)
    {
        UnloadSound(mBirdCalls[i]);
        mBirdCalls[i] = {};
    }

    delete mGameState.map;
    mGameState.map = nullptr;
}

Biome WorldScene::getBiomeAt(int col, int row) const
{
    for (int i = 0; i < BIOME_AREA_COUNT; i++)
    {
        const BiomeArea &area = BIOME_AREAS[i];

        if (col >= area.firstCol && col <= area.lastCol &&
            row >= area.firstRow && row <= area.lastRow)
            return area.biome;
    }

    return BIOME_MEADOW;
}

int WorldScene::getActiveBirdCount() const
{
    int count = 0;

    for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
        if (mBirds[i] != nullptr) count++;

    return count;
}

int WorldScene::countSpecies(BirdID id) const
{
    int count = 0;

    for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
        if (mBirds[i] != nullptr && mBirdIDs[i] == id) count++;

    return count;
}

void WorldScene::despawnBird(int slot)
{
    delete mBirds[slot];
    mBirds[slot] = nullptr;
}

bool WorldScene::isNight() const
{
    return mTimeOfDay >= DAY_FRAMES;
}

// species pick chance --> rarity weight x time of day
float WorldScene::speciesWeight(int speciesID) const
{
    const BirdSpecies &bird = BIRD_SPECIES[speciesID];
    float weight = (float) RARITY_SPAWN_WEIGHT[bird.rarity];

    switch (bird.activeTime)
    {
    case ACTIVE_DAY:     if (isNight()) weight  = 0.0f; break; // asleep at night
    case ACTIVE_EVENING: if (isNight()) weight *= 3.0f; break; // 3x as frequent at night
    case ACTIVE_NIGHT:   weight = isNight() ? weight * 4.0f : 0.0f; break; // only at night
    }

    return weight;
}

// picks the next species --> each one under MAX_PER_SPECIES gets a share of the roll
// equal to its weight (common often, rare seldom, changes w/ time of day)
// returns BIRD_COUNT if none can spawn
BirdID WorldScene::pickRandomSpecies() const
{
    float totalWeight = 0.0f;

    for (int i = 0; i < BIRD_COUNT; i++)
        if (countSpecies((BirdID) i) < MAX_PER_SPECIES)
            totalWeight += speciesWeight(i);

    if (totalWeight <= 0.0f) return BIRD_COUNT;

    float roll = totalWeight * (((rand() % 10000) + 1) / 10000.0f);

    for (int i = 0; i < BIRD_COUNT; i++)
    {
        if (countSpecies((BirdID) i) >= MAX_PER_SPECIES) continue;

        roll -= speciesWeight(i);
        if (roll <= 0.0f) return (BirdID) i;
    }

    return BIRD_COUNT;
}

// tries random tiles until one is in the bird's biome + not blocked + not near the player + far enough from other birds
bool WorldScene::findSpawnPoint(const BirdSpecies &bird, Vector2 *position) const
{
    Map *map = mGameState.map;

    for (int attempt = 0; attempt < 200; attempt++)
    {
        int col = rand() % WORLD_COLS;
        int row = rand() % WORLD_ROWS;

        if (getBiomeAt(col, row) != bird.biome)      continue;
        if (map->isBlockingTile(map->getLevelData()[row * map->getMapColumns() + col])) continue;

        Vector2 candidate = {
            map->getLeftBoundary() + (col + 0.5f) * TILE_DIMENSION,
            map->getTopBoundary()  + (row + 0.5f) * TILE_DIMENSION
        };

        if (Vector2Distance(candidate, mGameState.player->getPosition()) <
            MIN_SPAWN_DISTANCE_FROM_PLAYER) continue;

        // birds stay near spawn --> compare against area centres
        bool tooCloseToABird = false;
        float minGap = BIRD_AREA_TILES * TILE_DIMENSION;

        for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
            if (mBirds[i] != nullptr &&
                fabs(candidate.x - mBirdHomes[i].x) < minGap &&
                fabs(candidate.y - mBirdHomes[i].y) < minGap)
                tooCloseToABird = true;

        if (tooCloseToABird) continue;

        *position = candidate;
        return true;
    }

    return false; // no good spot --> try again later
}

bool WorldScene::spawnBird()
{
    if (getActiveBirdCount() >= MAX_ACTIVE_BIRDS) return false;

    BirdID id = pickRandomSpecies();
    if (id == BIRD_COUNT) return false;

    const BirdSpecies &bird = BIRD_SPECIES[id];

    Vector2 position;
    if (!findSpawnPoint(bird, &position)) return false;

    int slot = 0;
    while (mBirds[slot] != nullptr) slot++;

    // walking/perched frames --> play while walking, standing shows the 1st
    std::vector<int> walkFrames;
    for (int i = 0; i < bird.frameCount; i++) walkFrames.push_back(bird.walkFirstFrame + i);

    std::map<Direction, std::vector<int>> birdAnimationAtlas = {
        {DOWN,  walkFrames},
        {LEFT,  walkFrames},
        {UP,    walkFrames},
        {RIGHT, walkFrames},
    };

    mBirds[slot] = new Entity(
        position,
        { bird.drawWidth, bird.drawHeight },
        bird.spriteSheetPath,
        ATLAS,
        { (float) bird.sheetRows, (float) bird.sheetColumns },
        birdAnimationAtlas,
        NPC
    );

    mBirdIDs[slot]   = id;
    mBirdAges[slot]  = 0;

    // new bird calls within 90 frames if on screen, else once it comes into view
    mCallTimers[slot] = randomBetween(0, 90);
    mBirdHomes[slot] = position;

    // bird never leaves its box
    mBirds[slot]->setRoamArea(position, BIRD_AREA_TILES * TILE_DIMENSION / 2.0f);

    // behavior --> which AI it runs
    switch (bird.behavior)
    {
    case BEHAVIOR_WANDERING:
        mBirds[slot]->setAIType(ROAMER);
        mBirds[slot]->setSpeed(ROAMER_SPEED);
        break;

    case BEHAVIOR_FRIENDLY:
        mBirds[slot]->setAIType(FOLLOWER);
        mBirds[slot]->setSpeed(FOLLOWER_SPEED);
        break;

    case BEHAVIOR_SHY:
        mBirds[slot]->setAIType(FLEER);
        mBirds[slot]->setSpeed(FLEER_SPEED);
        break;

    case BEHAVIOR_CALM:
        mBirds[slot]->setAIType(CALM);
        mBirds[slot]->setSpeed(CALM_SPEED);
        break;
    }

    mBirds[slot]->setAIState(IDLE);
    mBirds[slot]->setAITimer(randomBetween(0, 120));
    mBirds[slot]->setFrameSpeed(8);
    mBirds[slot]->setColliderDimensions({ BIRD_COLLIDER_SIZE, BIRD_COLLIDER_SIZE });
    mBirds[slot]->setFlipsWhenFacingRight(true);

    return true;
}

int WorldScene::findBirdNearPlayer() const
{
    int   closestSlot     = -1;
    float closestDistance = PHOTO_RANGE;

    for (int i = 0; i < MAX_ACTIVE_BIRDS; i++)
    {
        if (mBirds[i] == nullptr || mBirds[i]->getAIState() == FLYING) continue;

        float distance = Vector2Distance(
            mBirds[i]->getPosition(), mGameState.player->getPosition()
        );

        if (distance <= closestDistance)
        {
            closestDistance = distance;
            closestSlot     = i;
        }
    }

    return closestSlot;
}

// takes off --> flap frames, flies away from the player
void WorldScene::sendBirdFlying(int slot)
{
    const BirdSpecies &bird = BIRD_SPECIES[mBirdIDs[slot]];

    std::vector<int> flapFrames;
    for (int i = 0; i < bird.frameCount; i++) flapFrames.push_back(bird.flapFirstFrame + i);

    std::map<Direction, std::vector<int>> flyingAtlas = {
        {DOWN,  flapFrames},
        {LEFT,  flapFrames},
        {UP,    flapFrames},
        {RIGHT, flapFrames},
    };

    mBirds[slot]->setAnimationAtlas(flyingAtlas);
    mBirds[slot]->setFrameSpeed(14);
    mBirds[slot]->flyAway(mGameState.player->getPosition());
}

// is this pos on screen?
bool WorldScene::isOnScreen(Vector2 position) const
{
    Vector2 playerPosition = mGameState.player->getPosition();

    return fabs(position.x - playerPosition.x) < VIEW_HALF_WIDTH &&
           fabs(position.y - playerPosition.y) < VIEW_HALF_HEIGHT;
}

// plays a bird call unless too noisy
bool WorldScene::playBirdCall(BirdID id)
{
    int now = mFrameCount;

    if (now - mLastCallFrame < MIN_FRAMES_BETWEEN_CALLS) return false;
    if (mCallEndsAt[id] > now)                           return false;

    int callsPlaying = 0;
    for (int i = 0; i < BIRD_COUNT; i++)
        if (mCallEndsAt[i] > now) callsPlaying++;

    if (callsPlaying >= MAX_SIMULTANEOUS_CALLS) return false;

    PlaySound(mBirdCalls[id]);

    // sample rate 0 --> no audio device, no call length
    int sampleRate  = (int) mBirdCalls[id].stream.sampleRate;
    int callFrames  = (sampleRate > 0) ? (int) ((long long) mBirdCalls[id].frameCount * UPDATES_PER_SECOND / sampleRate) : 0;

    mLastCallFrame  = now;
    mCallEndsAt[id] = now + callFrames;

    return true;
}
