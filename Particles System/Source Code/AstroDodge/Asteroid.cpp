// Asteroid.cpp
#include "Asteroid.h"
#include <cmath>

Asteroid::Asteroid(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId)
    : Entity(std::move(name), pos, size, speed, color, texId), isMarked(false), markTimer(0.0f), isKicked(false)
{
}

void Asteroid::Mark(float duration)
{
    isMarked = true;
    markTimer = duration;
    color = { 1.0f, 0.9f, 0.1f, 1.0f }; // Màu vàng khi bị dính Q1
}

void Asteroid::Kicked(const Vec2& dir)
{
    Vec2 nDir = dir;
    if (nDir.Length() > 0.0001f) nDir.Normalize();

    speed = 800.0f;
    isKicked = true;
    color = { 1.0f, 0.3f, 0.1f, 1.0f }; // Màu cam đỏ khi bị sút bởi R
    MoveTo(pos.xy + nDir * 800.0f);
}

void Asteroid::Update(float dt, const Vec2& playerPos)
{
    if (!isActive) return;

    if (isMarked)
    {
        markTimer -= dt;
        if (markTimer <= 0.0f)
        {
            isMarked = false;
            if (!isKicked) color = { 0.8f, 0.8f, 0.8f, 1.0f };
        }
    }

    if (!isKicked)
    {
        MoveTo(playerPos);
    }

    UpdateMove(dt);

    // Nếu bị đá bay ra khỏi biên xa thì hủy
    if (isKicked && !isMoving)
    {
        isActive = false;
    }
}   