// SonicWave.h
#pragma once
#include "Entity.h"
#include "Asteroid.h"

class SonicWave : public Entity
{
public:
    SonicWave(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId = 0);

    void Hit(Asteroid& target);
    void UpdateMove(float dt) override;
};