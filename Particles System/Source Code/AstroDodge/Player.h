// Player.h
#pragma once
#include <vector>
#include "Entity.h"
#include "Asteroid.h"
#include "SonicWave.h"
#include "KeyBoard.h"

enum class PlayerState
{
    Normal,
    DashingQ,
    DashingW
};

struct SkillCooldown
{
    float Q = 0.0f;
    float W = 0.0f;
    float E = 0.0f;
    float R = 0.0f;
};

struct ShockwaveE
{
    bool active = false;
    Vec2 center = { 0.0f, 0.0f };
    float radius = 0.0f;
    float maxRadius = 180.0f;
    float timer = 0.0f;
    float duration = 0.25f;
};

class Player : public Entity
{
public:
    PlayerState state = PlayerState::Normal;
    SkillCooldown cd;
    ShockwaveE waveE;

    float baseSpeed;
    float shieldTimer = 0.0f;
    int hp = 3;
    int score = 0;

    Asteroid* qTarget = nullptr;

    Player(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId = 0);

    void Move();
    void skillQ(SonicWave& sonic_wave, std::vector<Asteroid>& asteroids);
    void skillW();
    void skillE(std::vector<Asteroid>& asteroids);
    void skillR(std::vector<Asteroid>& asteroids);

    void UpdateCooldowns(float dt);
    void UpdateMove(float dt) override;
};