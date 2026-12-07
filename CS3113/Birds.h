#ifndef BIRDS_H
#define BIRDS_H

#include "cs3113.h"

/*
    every species --> ID = BirdID = index in BIRD_SPECIES

    sprites --> frames numbered left to right, top to bottom, each entry says which to use:
        walkFirstFrame  first frame of its walking/perched animation
        flapFirstFrame  first frame of its flying (flapping) animation
        frameCount      how many frames each animation has
    drawWidth / drawHeight are the size the bird is drawn at in the world.
    (The 13 garden birds are 16x16 frames in two sheets, drawn at 4x. The owl
    is its own sheet of 6 bigger frames.)

    Habitats follow real life as closely as our five biomes allow.
    NOTE: the names are my best reading of the pixel art; rename freely.
*/
struct BirdSpecies
{
    BirdID       id;
    const char  *name;
    Biome        biome;
    Rarity       rarity;
    BirdBehavior behavior;
    ActiveTime   activeTime;

    const char  *spriteSheetPath;
    int          sheetColumns;
    int          sheetRows;
    int          walkFirstFrame;
    int          flapFirstFrame;
    int          frameCount;
    float        drawWidth;
    float        drawHeight;

    const char  *callSound;
};

// cacaw
#define BIRD_SOUND_FOLDER "assets/bird_sounds/"

constexpr const char *GARDEN_BIRDS_SHEET = "assets/game/garden_birds.png";
constexpr const char *NUTHATCH_SHEET     = "assets/game/eurasian_nuthatch.png"; // this was part of the other asian garden bids but i liked this one
constexpr const char *OWL_SHEET          = "assets/game/owl.png"; // i wanted a night bid

//14 species --> mostly day birds, 2 evening birds (more at night), owl = night
constexpr BirdSpecies BIRD_SPECIES[BIRD_COUNT] = {
    //  id                      name                        biome           rarity             behavior            active time     sheet                cols rows walk flap n   w     h        call sound
    { BIRD_BLUE_JAY,          "Blue Jay",                  BIOME_FOREST,   RARITY_COMMON,   BEHAVIOR_WANDERING, ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16,  32,   0, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "freesound_community-blue-jay-93532.mp3" }, // woodlands
    { BIRD_NORTHERN_CARDINAL, "Northern Cardinal",         BIOME_GARDEN,   RARITY_UNCOMMON, BEHAVIOR_CALM,      ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16,  36,   4, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "freesound_community-cardinal-37075.mp3" }, // thickets, gardens
    { BIRD_CEDAR_WAXWING,     "Cedar Waxwing",             BIOME_LAKESIDE, RARITY_UNCOMMON, BEHAVIOR_SHY,       ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16,  40,   8, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "freesound_community-200617-cedar-waxwings-high-pitched-calls-toronto-7pm-62612.mp3" }, // berries + drinking at water
    { BIRD_CHICKADEE,         "Chickadee",                 BIOME_FOREST,   RARITY_COMMON,   BEHAVIOR_FRIENDLY,  ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16,  44,  12, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "freesound_community-creekandchickadee-55045.mp3" }, // curious woodland bird
    { BIRD_CROW,              "Crow",                      BIOME_CLEARING, RARITY_COMMON,   BEHAVIOR_WANDERING, ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16,  96,  64, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "u_a4gfvwagf1-crow-sound-effect-hd-336784.mp3" }, // open bare ground
    { BIRD_HOUSE_SPARROW,     "House Sparrow",             BIOME_MEADOW,   RARITY_COMMON,   BEHAVIOR_WANDERING, ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16, 100,  68, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "freesound_community-200401-house-finch-extended-songs-calls-roof-toronto-6pm-51811.mp3" }, // grassy fields
    { BIRD_HUMMINGBIRD,       "Hummingbird",               BIOME_GARDEN,   RARITY_RARE,     BEHAVIOR_SHY,       ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16, 104,  72, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "XC1083908_-_Anna_s_Hummingbird_-_Calypte_anna.mp3" }, // feeds on flowers
    { BIRD_AMERICAN_ROBIN,    "American Robin",            BIOME_MEADOW,   RARITY_COMMON,   BEHAVIOR_FRIENDLY,  ACTIVE_EVENING, GARDEN_BIRDS_SHEET, 16, 16, 108,  76, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "freesound_community-robin-calling-41175.mp3" }, // grassy lawns, sings on into dusk
    { BIRD_STELLERS_JAY,      "Steller's Jay",             BIOME_FOREST,   RARITY_RARE,     BEHAVIOR_WANDERING, ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16, 160, 128, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "freesound_community-stellar-jays-58509.mp3" }, // deep forest
    { BIRD_DOVE,              "Dove",                      BIOME_LAKESIDE, RARITY_COMMON,   BEHAVIOR_CALM,      ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16, 164, 132, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "dragon-studio-mourning-dove-coo-335480.mp3" }, // drinks at the water's edge
    { BIRD_MAGPIE,            "Magpie",                    BIOME_CLEARING, RARITY_UNCOMMON, BEHAVIOR_FRIENDLY,  ACTIVE_DAY,     GARDEN_BIRDS_SHEET, 16, 16, 168, 136, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "spinopel-magpie-calls-393136.mp3" }, // open ground, bold
    { BIRD_WOOD_THRUSH,       "Wood Thrush",               BIOME_FOREST,   RARITY_UNCOMMON, BEHAVIOR_SHY,       ACTIVE_EVENING, GARDEN_BIRDS_SHEET, 16, 16, 172, 140, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "freesound_community-woodthrushinmorningshawneeforestmay272012-24479.mp3" }, // forest floor, famous evening singer
    { BIRD_EURASIAN_NUTHATCH, "Eurasian Nuthatch",         BIOME_FOREST,   RARITY_UNCOMMON, BEHAVIOR_CALM,      ACTIVE_DAY,     NUTHATCH_SHEET,      4,  4,   8,   0, 4, 64.0f, 64.0f, BIRD_SOUND_FOLDER "XC1090681_-_Eurasian_Nuthatch_-_Sitta_europaea.mp3" }, // tree trunks
    { BIRD_OWL,               "Owl",                       BIOME_FOREST,   RARITY_UNCOMMON, BEHAVIOR_WANDERING, ACTIVE_NIGHT,   OWL_SHEET,           6,  1,   0,   0, 6, 240.0f, 173.0f, BIRD_SOUND_FOLDER "lazychillzone-owl-hooting-223549.mp3" }, // hunts the woods at night
};

// spawn chance per rarity --> a species weight = its rarity
constexpr int RARITY_SPAWN_WEIGHT[3] = { 60, 30, 10 };

/*
    chance also depends on day/night:
        ACTIVE_DAY      day: normal      night: never (asleep)
        ACTIVE_EVENING  day: normal      night: 3x as likely
        ACTIVE_NIGHT    day: never       night: 4x as likely
*/

constexpr const char *RARITY_NAMES[3]   = { "Common", "Uncommon", "Rare" };
constexpr const char *BIOME_NAMES[5]    = { "Forest", "Meadow", "Garden", "Lakeside", "Clearing" };
constexpr const char *BEHAVIOR_NAMES[4] = { "Wandering", "Friendly", "Shy", "Calm" };
constexpr const char *ACTIVE_NAMES[3]   = { "Daytime", "Day & night", "Night" };

#endif // BIRDS_H
