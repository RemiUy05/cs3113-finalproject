#ifndef CS3113_H
#define CS3113_H

#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"
#include <iostream>
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <map>
#include <vector>
#include <string>

#define LOG(argument) std::cout << argument << '\n'

enum AppStatus   { TERMINATED, RUNNING };
enum TextureType { SINGLE, ATLAS       };

enum SceneID     { NO_SCENE = -1, MENU, MAIN_WORLD, PHOTO, ENCYCLOPEDIA };

// tile IDs in the map arrays --> ID = index in tileset.png
enum TileID
{
    TILE_DIRT             = 0,
    TILE_GRASS            = 1,
    TILE_WATER            = 2,
    TILE_WATER_SHORE      = 3,
    TILE_FLOWER_1         = 4,
    TILE_FLOWER_2         = 5,
    TILE_SHRUB_1          = 6,
    TILE_SHRUB_2          = 7,
    TILE_WATER_EDGE_FIRST = 8,
    TILE_WATER_EDGE_LAST  = 23,
    TILE_DIRT_EDGE_FIRST  = 24,
    TILE_DIRT_EDGE_LAST   = 39
};

// bird data --> a bird's ID is its enum value
enum BirdID
{
    BIRD_BLUE_JAY,
    BIRD_NORTHERN_CARDINAL,
    BIRD_CEDAR_WAXWING,
    BIRD_CHICKADEE,
    BIRD_CROW,
    BIRD_HOUSE_SPARROW,
    BIRD_HUMMINGBIRD,
    BIRD_AMERICAN_ROBIN,
    BIRD_STELLERS_JAY,
    BIRD_DOVE,
    BIRD_MAGPIE,
    BIRD_WOOD_THRUSH,
    BIRD_EURASIAN_NUTHATCH,
    BIRD_OWL,
    BIRD_COUNT
};

// where bird lives --> diff biomes
enum Biome
{
    BIOME_FOREST,   // shrubby woods (north + west)
    BIOME_MEADOW,   // open flower fields
    BIOME_GARDEN,   // flower garden, south
    BIOME_LAKESIDE, // around the ponds and the lake
    BIOME_CLEARING  // bare dirt clearing and trail
};

// when bird is out
enum ActiveTime
{
    ACTIVE_DAY,     // day birds --> only at day
    ACTIVE_EVENING, // seen by day, more at night
    ACTIVE_NIGHT    // night birds --> only at night
};

enum Rarity { RARITY_COMMON, RARITY_UNCOMMON, RARITY_RARE };

// how bird acts (the diff AIs)
enum BirdBehavior
{
    BEHAVIOR_WANDERING, // wanders randomly
    BEHAVIOR_FRIENDLY,  // approaches player in range
    BEHAVIOR_SHY,       // walks away when approached
    BEHAVIOR_CALM       // mostly still, sometimes moves
};

Color     ColorFromHex(const char *hex);
int       randomBetween(int low, int high);
void      Normalise(Vector2 *vector);
float     GetLength(const Vector2 vector);
Rectangle getUVRectangle(const Texture2D *texture, int index, int rows, int cols);
void      panCamera(Camera2D *camera, const Vector2 *targetPosition);


#endif // CS3113_H
