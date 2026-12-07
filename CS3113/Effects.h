#ifndef EFFECTS_H
#define EFFECTS_H

#include "cs3113.h"

enum EffectType { NONE, FADEIN, FADEOUT, SHRINK, GROW };

class Effects
{
private:
    float      mAlpha;
    float      mEffectSpeed;
    float      mOverlayWidth;
    float      mOverlayHeight;
    EffectType mCurrentEffect;
    Vector2    mViewOffset;
    Vector2    mOrigin;
    Vector2    mMaxWindowDimensions;

    void drawOverlay();

public:
    static constexpr float SOLID                 = 1.0f,
                           TRANSPARENT           = 0.0f,
                           DEFAULT_SPEED         = 0.25f,
                           OVERLAY_MAX_SIZE      = 1000.0f,
                           SIZE_SPEED_MULTIPLIER = 100.0f;

    Effects(Vector2 origin, float windowWidth, float windowHeight);

    void start(EffectType effectType);
    void update(float deltaTime, Vector2 *viewOffset);
    void render();

    // getters
    EffectType getCurrentEffect() const { return mCurrentEffect; }

    // setters
    void setEffectSpeed(float newSpeed) { mEffectSpeed = newSpeed; }
};

#endif // EFFECTS_H
