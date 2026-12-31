// Asteroid.h
#pragma once
#include "Entity.h"

class Asteroid : public Entity
{
public:
    bool isMarked = false;
    float markTimer = 0.0f;
    bool isKicked = false;

    Asteroid(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId = 0);

    void Mark(float duration = 3.0f);
    void Kicked(const Vec2& dir);
    void Update(float dt, const Vec2& playerPos);
};