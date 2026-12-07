#include "Entity.h"

Entity::Entity() :
    mPosition{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mAcceleration{ 0.0f, 0.0f },
    mScale{ DEFAULT_SIZE, DEFAULT_SIZE },
    mColliderDimensions{ DEFAULT_SIZE, DEFAULT_SIZE },
    mTexture{}, mTextureType{ SINGLE }, mSpriteSheetDimensions{},
    mAnimationAtlas{}, mAnimationIndices{}, mDirection{ RIGHT },
    mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED }, mAngle{ 0.0f },
    mEntityType{ EMPTY }, mAIType{ WANDERER }, mAIState{ IDLE } {}

Entity::Entity(
    Vector2     position,
    Vector2     scale,
    const char *textureFilepath,
    EntityType  entityType
) :
    mPosition{ position }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mAcceleration{ 0.0f, 0.0f },
    mScale{ scale }, mColliderDimensions{ scale },
    mTexture{ LoadTexture(textureFilepath) }, mTextureType{ SINGLE },
    mSpriteSheetDimensions{}, mAnimationAtlas{}, mAnimationIndices{},
    mDirection{ RIGHT }, mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED },
    mAngle{ 0.0f }, mEntityType{ entityType }, mAIType{ WANDERER },
    mAIState{ IDLE } {}

Entity::Entity(
    Vector2                               position,
    Vector2                               scale,
    const char                           *textureFilepath,
    TextureType                           textureType,
    Vector2                               spriteSheetDimensions,
    std::map<Direction, std::vector<int>> animationAtlas,
    EntityType                            entityType
) :
    mPosition{ position }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mAcceleration{ 0.0f, 0.0f },
    mScale{ scale }, mColliderDimensions{ scale },
    mTexture{ LoadTexture(textureFilepath) }, mTextureType{ textureType },
    mSpriteSheetDimensions{ spriteSheetDimensions },
    mAnimationAtlas{ animationAtlas },
    mAnimationIndices{ animationAtlas.at(RIGHT) }, mDirection{ RIGHT },
    mFrameSpeed{ DEFAULT_FRAME_SPEED }, mSpeed{ DEFAULT_SPEED },
    mAngle{ 0.0f }, mEntityType{ entityType }, mAIType{ WANDERER },
    mAIState{ IDLE } {}

Entity::~Entity() { UnloadTexture(mTexture); }

/**
 * Iterates through a list of collidable entities, checks for collisions with
 * the player entity, and resolves any vertical overlap by adjusting the
 * player's position and velocity accordingly.
 *
 * @param collidableEntities An array of pointers to `Entity` objects that
 * represent the entities that the current `Entity` instance can potentially
 * collide with. The `collisionCheckCount` parameter specifies the number of
 * entities in the `collidableEntities` array that need to be checked for
 * collision.
 * @param collisionCheckCount The number of entities that the current entity
 * (`Entity`) should check for collisions with. This parameter specifies how
 * many entities are in the `collidableEntities` array that need to be checked
 * for collisions with the current entity.
 */
void Entity::checkCollisionY(
    Entity *collidableEntities, int collisionCheckCount
)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        // STEP 1: For every entity that our player can collide with...
        Entity *collidableEntity = &collidableEntities[i];

        if (isColliding(collidableEntity))
        {
            // STEP 2: Calculate the distance between its centre and our centre
            //         and use that to calculate the amount of overlap between
            //         both bodies.
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(
                yDistance - (mColliderDimensions.y / 2.0f) -
                (collidableEntity->mColliderDimensions.y / 2.0f)
            );

            // STEP 3: "Unclip" ourselves from the other entity, and zero our
            //         vertical velocity.
            if (mVelocity.y > 0)
            {
                mPosition.y        -= yOverlap;
                mVelocity.y         = 0;
                mIsCollidingBottom  = true;
            }
            else if (mVelocity.y < 0)
            {
                mPosition.y     += yOverlap;
                mVelocity.y      = 0;
                mIsCollidingTop  = true;

                if (collidableEntity->mEntityType == BLOCK)
                    collidableEntity->deactivate();
            }
        }
    }
}

void Entity::checkCollisionX(
    Entity *collidableEntities, int collisionCheckCount
)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        Entity *collidableEntity = &collidableEntities[i];

        if (isColliding(collidableEntity))
        {
            // When standing on a platform, we're always slightly overlapping
            // it vertically due to gravity, which causes false horizontal
            // collision detections. So the solution I found is only resolve X
            // collisions if there's significant Y overlap, preventing the
            // platform we're standing on from acting like a wall.
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(
                yDistance - (mColliderDimensions.y / 2.0f) -
                (collidableEntity->mColliderDimensions.y / 2.0f)
            );

            // Skip if barely touching vertically (standing on platform)
            if (yOverlap < Y_COLLISION_THRESHOLD) continue;

            float xDistance = fabs(mPosition.x - collidableEntity->mPosition.x);
            float xOverlap  = fabs(
                xDistance - (mColliderDimensions.x / 2.0f) -
                (collidableEntity->mColliderDimensions.x / 2.0f)
            );

            if (mVelocity.x > 0)
            {
                mPosition.x -= xOverlap;
                mVelocity.x  = 0;

                // Collision!
                mIsCollidingRight = true;
            }
            else if (mVelocity.x < 0)
            {
                mPosition.x += xOverlap;
                mVelocity.x  = 0;

                // Collision!
                mIsCollidingLeft = true;
            }
        }
    }
}

void Entity::checkCollisionY(Map *map)
{
    if (map == nullptr) return;

    Vector2 topCentreProbe = {
        mPosition.x, mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 topLeftProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 topRightProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };

    Vector2 bottomCentreProbe = {
        mPosition.x, mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomLeftProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomRightProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ABOVE (jumping upward)
    // a probe only grazing the side of a tile (xOverlap < 0.5) is a wall --> not a ceiling
    if (mVelocity.y < 0.0f &&
        ((map->isSolidTileAt(topCentreProbe, &xOverlap, &yOverlap) && xOverlap >= 0.5f) ||
         (map->isSolidTileAt(topLeftProbe,   &xOverlap, &yOverlap) && xOverlap >= 0.5f) ||
         (map->isSolidTileAt(topRightProbe,  &xOverlap, &yOverlap) && xOverlap >= 0.5f)))
    {
        mPosition.y     += yOverlap; // push down
        mVelocity.y      = 0.0f;
        mIsCollidingTop  = true;
    }

    // COLLISION BELOW (falling downward)
    if (mVelocity.y > 0.0f &&
        ((map->isSolidTileAt(bottomCentreProbe, &xOverlap, &yOverlap) && xOverlap >= 0.5f) ||
         (map->isSolidTileAt(bottomLeftProbe,   &xOverlap, &yOverlap) && xOverlap >= 0.5f) ||
         (map->isSolidTileAt(bottomRightProbe,  &xOverlap, &yOverlap) && xOverlap >= 0.5f)))
    {
        mPosition.y        -= yOverlap; // push up
        mVelocity.y         = 0.0f;
        mIsCollidingBottom  = true;
    }
}

void Entity::checkCollisionX(Map *map)
{
    if (map == nullptr) return;

    Vector2 leftCentreProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f), mPosition.y
    };
    Vector2 leftTopProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 leftBottomProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    Vector2 rightCentreProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f), mPosition.y
    };
    Vector2 rightTopProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 rightBottomProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ON RIGHT (moving right)
    // each probe uses its own overlaps --> one grazing a top/bottom edge can't hide a real hit
    if (mVelocity.x > 0.0f &&
        ((map->isSolidTileAt(rightCentreProbe, &xOverlap, &yOverlap) && yOverlap >= 0.5f) ||
         (map->isSolidTileAt(rightTopProbe,    &xOverlap, &yOverlap) && yOverlap >= 0.5f) ||
         (map->isSolidTileAt(rightBottomProbe, &xOverlap, &yOverlap) && yOverlap >= 0.5f)))
    {
        mPosition.x       -= xOverlap * 1.01f; // push left
        mVelocity.x        = 0.0f;
        mIsCollidingRight  = true;
    }

    // COLLISION ON LEFT (moving left)
    if (mVelocity.x < 0.0f &&
        ((map->isSolidTileAt(leftCentreProbe, &xOverlap, &yOverlap) && yOverlap >= 0.5f) ||
         (map->isSolidTileAt(leftTopProbe,    &xOverlap, &yOverlap) && yOverlap >= 0.5f) ||
         (map->isSolidTileAt(leftBottomProbe, &xOverlap, &yOverlap) && yOverlap >= 0.5f)))
    {
        mPosition.x      += xOverlap * 1.01f; // push right
        mVelocity.x       = 0.0f;
        mIsCollidingLeft  = true;
    }
}

/**
 * Checks if two entities are colliding based on their positions and collider
 * dimensions.
 *
 * @param other represents another Entity with which you want to check for
 * collision. It is a pointer to the Entity class.
 *
 * @return returns `true` if the two entities are colliding based on their
 * positions and collider dimensions, and `false` otherwise.
 */
bool Entity::isColliding(Entity *other) const
{
    if (!other->isActive() || other == this) return false;

    float xDistance = fabs(mPosition.x - other->getPosition().x) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance = fabs(mPosition.y - other->getPosition().y) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}

/**
 * Updates the current frame index of an entity's animation based on the
 * elapsed time and frame speed.
 *
 * @param deltaTime represents the time elapsed since the last frame update.
 */
void Entity::animate(float deltaTime)
{
    mAnimationIndices = mAnimationAtlas.at(mDirection);

    mAnimationTime += deltaTime;
    float secondsPerFrame = 1.0f / mFrameSpeed;

    if (mAnimationTime >= secondsPerFrame)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= mAnimationIndices.size();
    }
}

// Sprites that only face left are flipped by render() when we face right
void Entity::faceMovementDirection()
{
    if      (mMovement.x < -0.1f) mDirection = LEFT;
    else if (mMovement.x >  0.1f) mDirection = RIGHT;
}

void Entity::AIWander() { moveLeft(); }

/*
    ROAMER and CALM birds: stand still for a bit (IDLE), then walk in a random
    direction for a bit (WALKING), then stand still again... A calm bird just
    has a much longer idle time and a much shorter walk. Hitting something
    while walking ends the walk early.
*/

// roamer + calm birds stand still for a bit (idle) then walk in a direction (walking) then still again (idle) 
// calm birds idle longer and walk less
void Entity::AIRoam(int idleMin, int idleMax, int walkMin, int walkMax)
{
    if (mAIState == WALKING &&
        (mIsCollidingLeft || mIsCollidingRight ||
         mIsCollidingTop  || mIsCollidingBottom))
        mAITimer = 0;

    if (mAITimer > 0) return; // keep doing current thing

    if (mAIState == WALKING)
    {
        resetMovement();
        mAIState = IDLE;
        mAITimer = randomBetween(idleMin, idleMax);
    }
    else
    {
        resetMovement();

        switch (rand() % 4)
        {
        case 0: mMovement.x = -1.0f; mDirection = LEFT;  break;
        case 1: mMovement.x =  1.0f; mDirection = RIGHT; break;
        case 2: mMovement.y = -1.0f;                     break;
        default: mMovement.y = 1.0f;                     break;
        }

        mAIState = WALKING;
        mAITimer = randomBetween(walkMin, walkMax);
    }
}


// follower they roam around and then when player gets close the walk toward them and stops at a certain distance
void Entity::AIFollow(Entity *target)
{
    float distance = Vector2Distance(mPosition, target->getPosition());

    switch (mAIState)
    {
    case FOLLOWING:
        if (distance > FOLLOW_RANGE || distance < FOLLOW_STOP_DISTANCE)
        {
            // lost the player, or close enough
            resetMovement();
            mAIState = IDLE;
            mAITimer = randomBetween(60, 120);
        }
        else if ((mIsCollidingLeft || mIsCollidingRight) &&
                 (mIsCollidingTop  || mIsCollidingBottom))
        {
            // can't get any closer --> wait a moment before trying again
            resetMovement();
            mAIState    = IDLE;
            mAITimer    = randomBetween(60, 120);
            mAICooldown = 90;
        }
        else
        {
            Vector2 toTarget = Vector2Subtract(target->getPosition(), mPosition);
            if (GetLength(toTarget) != 0.0f) Normalise(&toTarget);

            mMovement = Vector2Scale(toTarget, FOLLOW_SPEED_MULTIPLIER);
            steerAroundObstacles();
            faceMovementDirection();
        }
        break;

    default: // IDLE or WALKING
        if (distance <= FOLLOW_STOP_DISTANCE)
        {
            // already next to the player --> stay put
            resetMovement();
            mAIState = IDLE;
            mAITimer = 30;
        }
        else if (distance < FOLLOW_RANGE && mAICooldown <= 0)
            mAIState = FOLLOWING;
        else
            AIRoam(60, 150, 30, 90);
        break;
    }
}

// idle behaviour (standing / wandering) for whichever kind of bird this is
void Entity::AIRoamLikeMyType()
{
    switch (mAIType)
    {
    case CALM:  AIRoam(180, 420, 18, 48); break;
    case FLEER: AIRoam(60, 150, 30, 90); break;
    default:    AIRoam(30, 90, 60, 180); break;
    }
}

// if smth blocks one axis of movement, only move along the OTHER axis --> slide around the obstacle 

void Entity::steerAroundObstacles()
{
    if ((mIsCollidingLeft && mMovement.x < 0.0f) ||
        (mIsCollidingRight && mMovement.x > 0.0f))
    {
        mMovement.x = 0.0f;

        if (fabs(mMovement.y) < 0.3f)
            mMovement.y = (mRoamHalfSize > 0.0f && mRoamCentre.y < mPosition.y) ? -1.0f : 1.0f;
    }

    if ((mIsCollidingTop && mMovement.y < 0.0f) ||
        (mIsCollidingBottom && mMovement.y > 0.0f))
    {
        mMovement.y = 0.0f;

        if (fabs(mMovement.x) < 0.3f)
            mMovement.x = (mRoamHalfSize > 0.0f && mRoamCentre.x < mPosition.x) ? -1.0f : 1.0f;
    }
}

// fleer --> shy bird if player in distance than it runs away a bit
void Entity::AIFlee(Entity *target)
{
    float distance = Vector2Distance(mPosition, target->getPosition());

    if (mAIState == FLEEING)
    {
        bool blockedX = mIsCollidingLeft || mIsCollidingRight;
        bool blockedY = mIsCollidingTop  || mIsCollidingBottom;

        if (mAITimer <= 0 || (blockedX && blockedY))
        {
            resetMovement();
            mAIState    = IDLE;
            mAITimer    = randomBetween(30, 60);
            mAICooldown = FLEE_COOLDOWN;
        }
        else
        {
            Vector2 awayFromTarget = Vector2Subtract(mPosition, target->getPosition());
            if (GetLength(awayFromTarget) != 0.0f) Normalise(&awayFromTarget);

            mMovement = Vector2Scale(awayFromTarget, FLEE_SPEED_MULTIPLIER);
            steerAroundObstacles();
            faceMovementDirection();
        }

        return;
    }

    if (distance < FLEE_TRIGGER_DISTANCE && mAICooldown <= 0)
    {
        mAIState = FLEEING;
        mAITimer = FLEE_FRAMES;
    }
    else
        AIRoamLikeMyType();
}


// scared bird flies off
void Entity::flyAway(Vector2 awayFrom)
{
    Vector2 away = Vector2Subtract(mPosition, awayFrom);

    if (GetLength(away) != 0.0f) Normalise(&away);
    else                         away = { 1.0f, 0.0f };

    mMovement     = Vector2Scale(away, FLY_SPEED_MULTIPLIER);
    mRoamHalfSize = 0.0f;
    mAIState      = FLYING;

    faceMovementDirection();
}

void Entity::AIActivate(Entity *target)
{
    // already flying away just keep going
    if (mAIState == FLYING) return;

    switch (mAIType)
    {
    case WANDERER:
        AIWander();
        break;

    case FOLLOWER:
        AIFollow(target);
        break;

    case FLEER:
        AIFlee(target);
        break;

    case ROAMER:
        AIRoam(30, 90, 60, 180);
        break;

    case CALM:
        AIRoam(180, 420, 18, 48);
        break;

    default:
        break;
    }
}

void Entity::update(
    float   deltaTime,
    Entity *player,
    Map    *map,
    Entity *collidableEntities,
    int     collisionCheckCount
)
{
    if (mEntityStatus == INACTIVE) return;

    if (mEntityType == NPC)
    {
        // the AI's timers count down (they are used by the bird behaviors)
        mAITimer--;
        mAICooldown--;

        AIActivate(player);
    }

    resetColliderFlags();

    mVelocity.x = mMovement.x * mSpeed;
    mVelocity.y = mMovement.y * mSpeed;

    mVelocity.x += mAcceleration.x * deltaTime;
    mVelocity.y += mAcceleration.y * deltaTime;

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(collidableEntities, collisionCheckCount);
    checkCollisionY(map);

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(collidableEntities, collisionCheckCount);
    checkCollisionX(map);

    // Never leave the roam box (if there is one). Touching its edge counts
    // as a collision, so the AI knows to turn around.
    if (mRoamHalfSize > 0.0f)
    {
        float limitX = mRoamHalfSize - (mColliderDimensions.x / 2.0f);
        float limitY = mRoamHalfSize - (mColliderDimensions.y / 2.0f);

        if (mPosition.x < mRoamCentre.x - limitX)
        {
            mPosition.x       = mRoamCentre.x - limitX;
            mIsCollidingLeft  = true;
        }
        if (mPosition.x > mRoamCentre.x + limitX)
        {
            mPosition.x       = mRoamCentre.x + limitX;
            mIsCollidingRight = true;
        }
        if (mPosition.y < mRoamCentre.y - limitY)
        {
            mPosition.y       = mRoamCentre.y - limitY;
            mIsCollidingTop   = true;
        }
        if (mPosition.y > mRoamCentre.y + limitY)
        {
            mPosition.y       = mRoamCentre.y + limitY;
            mIsCollidingBottom = true;
        }
    }

    if (mTextureType == ATLAS && GetLength(mMovement) != 0)
        animate(deltaTime);
    else
    {
        // standing still: go back to the first (standing) frame
        mCurrentFrameIndex = 0;
        mAnimationTime     = 0.0f;
    }
}

void Entity::render()
{
    if (mEntityStatus == INACTIVE) return;

    Rectangle textureArea;

    switch (mTextureType)
    {
    case SINGLE:
        textureArea = { // top-left corner
                        0.0f,
                        0.0f,

                        // bottom-right corner (of texture)
                        static_cast<float>(mTexture.width),
                        static_cast<float>(mTexture.height)
        };
        break;
    case ATLAS:
        textureArea = getUVRectangle(
            &mTexture,
            mAnimationIndices[mCurrentFrameIndex],
            mSpriteSheetDimensions.x,
            mSpriteSheetDimensions.y
        );

    default:
        break;
    }

    // sprites that only face left are mirrored when the entity faces right
    if (mFlipsWhenFacingRight && mDirection == RIGHT)
        textureArea.width = -textureArea.width;

    Rectangle destinationArea = { mPosition.x,
                                  mPosition.y,
                                  static_cast<float>(mScale.x),
                                  static_cast<float>(mScale.y) };

    Vector2 originOffset = { static_cast<float>(mScale.x) / 2.0f,
                             static_cast<float>(mScale.y) / 2.0f };

    DrawTexturePro(
        mTexture, textureArea, destinationArea, originOffset, mAngle, WHITE
    );

    // displayCollider();
}

void Entity::displayCollider()
{
    Rectangle colliderBox = { mPosition.x - mColliderDimensions.x / 2.0f,
                              mPosition.y - mColliderDimensions.y / 2.0f,
                              mColliderDimensions.x,
                              mColliderDimensions.y };

    DrawRectangleLines(
        colliderBox.x,      // Top-left X
        colliderBox.y,      // Top-left Y
        colliderBox.width,  // Width
        colliderBox.height, // Height
        GREEN               // Color
    );
}