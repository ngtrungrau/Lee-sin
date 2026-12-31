// Player.cpp
#include "Player.h"
#include <algorithm>
#include <limits>

Player::Player(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId)
    : Entity(std::move(name), pos, size, speed, color, texId), baseSpeed(speed)
{
}

void Player::Move()
{
    KeyBoard& input = KeyBoard::getInstance();
    if (input.IsMouseDown(Mouse::Right) && state == PlayerState::Normal)
    {
        MoveTo(input.GetMouseWorldPos());
    }
}

void Player::skillQ(SonicWave& sonic_wave, std::vector<Asteroid>& asteroids)
{
    KeyBoard& input = KeyBoard::getInstance();
    if (!input.IsKeyPressed(Key::Q) || state != PlayerState::Normal) return;

    // Ưu tiên Q2 nếu có thiên thạch đang bị đánh dấu
    Asteroid* markedAst = nullptr;
    for (auto& ast : asteroids)
    {
        if (ast.isActive && ast.isMarked)
        {
            markedAst = &ast;
            break;
        }
    }

    if (markedAst != nullptr)
    {
        qTarget = markedAst;
        state = PlayerState::DashingQ;
        speed = 1200.0f;
        MoveTo(qTarget->pos.xy);
        return;
    }

    // Pha Q1: Bắn sóng âm
    if (!sonic_wave.isActive && cd.Q <= 0.0f)
    {
        Vec2 toMouse = input.GetMouseWorldPos() - pos.xy;
        if (toMouse.Length() > 0.0001f)
        {
            Vec2 dir = toMouse;
            dir.Normalize();
            sonic_wave.isActive = true;
            sonic_wave.pos = pos;
            sonic_wave.MoveTo(pos.xy + dir * 700.0f);
            cd.Q = 3.0f;
        }
    }
}

void Player::skillW()
{
    KeyBoard& input = KeyBoard::getInstance();
    if (!input.IsKeyPressed(Key::W) || state != PlayerState::Normal || cd.W > 0.0f) return;

    Vec2 toMouse = input.GetMouseWorldPos() - pos.xy;
    if (toMouse.Length() > 0.0001f)
    {
        Vec2 dir = toMouse;
        dir.Normalize();
        Vec2 target = (toMouse.Length() <= 200.0f) ? input.GetMouseWorldPos() : (pos.xy + dir * 200.0f);

        state = PlayerState::DashingW;
        speed = 1000.0f;
        shieldTimer = 2.0f;
        cd.W = 5.0f;
        MoveTo(target);
    }
}

void Player::skillE(std::vector<Asteroid>& asteroids)
{
    KeyBoard& input = KeyBoard::getInstance();
    if (!input.IsKeyPressed(Key::E) || cd.E > 0.0f) return;

    waveE.active = true;
    waveE.center = GetCenter();
    waveE.radius = 0.0f;
    waveE.timer = waveE.duration;
    cd.E = 4.0f;

    for (auto& ast : asteroids)
    {
        if (ast.isActive && Entity::Distance(waveE.center, ast.GetCenter()) <= waveE.maxRadius)
        {
            ast.isActive = false;
            score += 10;
        }
    }
}

void Player::skillR(std::vector<Asteroid>& asteroids)
{
    KeyBoard& input = KeyBoard::getInstance();
    if (!input.IsKeyPressed(Key::R) || cd.R > 0.0f) return;

    const float kickRange = 140.0f;
    Asteroid* nearest = nullptr;
    float bestDist = std::numeric_limits<float>::max();

    for (auto& ast : asteroids)
    {
        if (!ast.isActive || ast.isKicked) continue;
        float d = Entity::Distance(GetCenter(), ast.GetCenter());
        if (d <= kickRange && d < bestDist)
        {
            bestDist = d;
            nearest = &ast;
        }
    }

    if (nearest != nullptr)
    {
        Vec2 kickDir = input.GetMouseWorldPos() - pos.xy;
        if (kickDir.Length() < 0.0001f) kickDir = { 1.0f, 0.0f };
        nearest->Kicked(kickDir);
        cd.R = 7.0f;
    }
}

void Player::UpdateCooldowns(float dt)
{
    cd.Q = std::max(0.0f, cd.Q - dt);
    cd.W = std::max(0.0f, cd.W - dt);
    cd.E = std::max(0.0f, cd.E - dt);
    cd.R = std::max(0.0f, cd.R - dt);
    shieldTimer = std::max(0.0f, shieldTimer - dt);

    if (waveE.active)
    {
        waveE.timer -= dt;
        float progress = 1.0f - (waveE.timer / waveE.duration);
        waveE.radius = waveE.maxRadius * std::min(1.0f, progress);
        if (waveE.timer <= 0.0f)
        {
            waveE.active = false;
        }
    }
}

void Player::UpdateMove(float dt)
{
    if (state == PlayerState::DashingQ)
    {
        if (qTarget != nullptr && qTarget->isActive)
        {
            MoveTo(qTarget->pos.xy);
        }
        else
        {
            isMoving = false;
            qTarget = nullptr;
        }
    }

    Entity::UpdateMove(dt);

    if (!isMoving)
    {
        if (state == PlayerState::DashingQ && qTarget != nullptr)
        {
            qTarget->isMarked = false;
            qTarget->isActive = false;
            qTarget = nullptr;
            score += 20;
        }
        state = PlayerState::Normal;
        speed = baseSpeed;
    }
}