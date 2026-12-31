// SonicWave.cpp
#include "SonicWave.h"

SonicWave::SonicWave(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId)
    : Entity(std::move(name), pos, size, speed, color, texId)
{
    isActive = false;
    this->speed = 1400.0f;
}

void SonicWave::Hit(Asteroid& target)
{
    target.Mark(3.0f);
    isActive = false;
    isMoving = false;
}

void SonicWave::UpdateMove(float dt)
{
    Entity::UpdateMove(dt);
    if (!isMoving)
    {
        isActive = false;
    }
}