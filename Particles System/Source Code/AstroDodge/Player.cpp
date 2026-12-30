#include "Player.h"

Player::Player(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId)
    : Entity(name,pos, size, speed, color, texId) // Gọi constructor của lớp cha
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

void Player::skillQ(SonicWave& sonic_wave)
{
    KeyBoard& input = KeyBoard::getInstance();
    if (input.IsKeyDown(Key::Q))
    {
        if (!sonic_wave.isActive)
        {
            Vec2 dir = input.GetMouseWorldPos() - pos.xy;
            dir.Normalize();
            sonic_wave.isActive = true;
            sonic_wave.pos = pos;
            sonic_wave.MoveTo(pos.xy + dir * 700.0f);
        }
    }
}

void Player::skillQ2(Asteroid& asteroid)
{
    KeyBoard& input = KeyBoard::getInstance();
    if (input.IsKeyDown(Key::Q) && asteroid.isMarked)
    {
        MoveTo(asteroid.pos.xy);
        state = PlayerState::DashingQ;
        speed = 1000.0f;
    }
}

void Player::skillW()
{
}

void Player::UpdateMove(float dt)
{
    Entity::UpdateMove(dt);
    if (!isMoving)
    {
        state = PlayerState::Normal;
    }
}
