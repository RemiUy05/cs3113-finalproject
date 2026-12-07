#include "Map.h"

Map::Map(
    int           mapColumns,
    int           mapRows,
    unsigned int *levelData,
    const char   *textureFilePath,
    float         tileSize,
    int           textureColumns,
    int           textureRows,
    Vector2       origin
)
    : mMapColumns{ mapColumns }, mMapRows{ mapRows }, mLevelData{ levelData },
      mTextureAtlas{ LoadTexture(textureFilePath) }, mTileSize{ tileSize },
      mTextureColumns{ textureColumns }, mTextureRows{ textureRows },
      mOrigin{ origin }
{
    build();
}

Map::~Map()
{
    UnloadTexture(mTextureAtlas);
}

void Map::build()
{
    // Calculate map boundaries in world coordinates
    mLeftBoundary   = mOrigin.x - (mMapColumns * mTileSize) / 2.0f;
    mRightBoundary  = mOrigin.x + (mMapColumns * mTileSize) / 2.0f;
    mTopBoundary    = mOrigin.y - (mMapRows * mTileSize) / 2.0f;
    mBottomBoundary = mOrigin.y + (mMapRows * mTileSize) / 2.0f;

    // Precompute texture areas for each tile
    for (int row = 0; row < mTextureRows; row++)
    {
        for (int col = 0; col < mTextureColumns; col++)
        {
            Rectangle textureArea = {
                static_cast<float>(col) * (mTextureAtlas.width / mTextureColumns),
                static_cast<float>(row) * (mTextureAtlas.height / mTextureRows),
                static_cast<float>(mTextureAtlas.width) / mTextureColumns,
                static_cast<float>(mTextureAtlas.height) / mTextureRows
            };

            mTextureAreas.push_back(textureArea);
        }
    }
}

void Map::render()
{
    // draw row
    for (int row = 0; row < mMapRows; row++)
    {
        // draw column 
        for (int col = 0; col < mMapColumns; col++)
        {
            // tile index
            int tile = mLevelData[row * mMapColumns + col];

            Rectangle destinationArea = {
                mLeftBoundary + col * mTileSize,
                mTopBoundary + row * mTileSize,
                mTileSize,
                mTileSize
            };

            // draw tiles
            DrawTexturePro(
                mTextureAtlas,
                mTextureAreas[tile],
                destinationArea,
                { 0.0f, 0.0f },
                0.0f,
                WHITE
            );
        }
    }
}

bool Map::isSolidTileAt(Vector2 position, float *xOverlap, float *yOverlap)
{
    *xOverlap = 0.0f;
    *yOverlap = 0.0f;

    if (position.x < mLeftBoundary || position.x > mRightBoundary ||
        position.y < mTopBoundary || position.y > mBottomBoundary)
        return false;

    int tileXIndex = floor((position.x - mLeftBoundary) / mTileSize);
    int tileYIndex = floor((position.y - mTopBoundary) / mTileSize);

    if (tileXIndex < 0 || tileXIndex >= mMapColumns || tileYIndex < 0 ||
        tileYIndex >= mMapRows)
        return false;

    int tile = mLevelData[tileYIndex * mMapColumns + tileXIndex];

    // only water or shrubs block movement
    if (!isBlockingTile(tile)) return false;

    float tileCentreX = mLeftBoundary + tileXIndex * mTileSize + mTileSize / 2.0f;
    float tileCentreY = mTopBoundary + tileYIndex * mTileSize + mTileSize / 2.0f;

    *xOverlap = fmaxf(
        0.0f, (mTileSize / 2.0f) - fabs(position.x - tileCentreX)
    );
    *yOverlap = fmaxf(
        0.0f, (mTileSize / 2.0f) - fabs(position.y - tileCentreY)
    );

    return true;
}

// the blocking of movemetn
bool Map::isBlockingTile(unsigned int tile) const
{
    return tile == TILE_WATER || tile == TILE_WATER_SHORE ||
           (tile >= TILE_WATER_EDGE_FIRST && tile <= TILE_WATER_EDGE_LAST) ||
           tile == TILE_SHRUB_1 || tile == TILE_SHRUB_2;
}
