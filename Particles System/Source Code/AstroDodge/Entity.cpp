// Entity.cpp
#include "Entity.h"
#include <cmath>

Entity::Entity(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId)
    : name(std::move(name)), pos(pos), size(size), speed(speed), color(color), texId(texId), isActive(true), isMoving(false)
{
}

void Entity::MoveTo(const Vec2& target)
{
    pos_target = target;
    Vec2 toTarget = pos_target - pos.xy;
    float dist = toTarget.Length();

    if (dist > 0.0001f)
    {
        moving_dir = toTarget;
        moving_dir.Normalize();
        isMoving = true;
    }
    else
    {
        isMoving = false;
    }
}

void Entity::UpdateMove(float delta_time)
{
    if (!isMoving) return;

    Vec2 toTarget = pos_target - pos.xy;
    float dist = toTarget.Length();
    float step = speed * delta_time;

    if (dist <= step)
    {
        pos.x = pos_target.x;
        pos.y = pos_target.y;
        isMoving = false;
    }
    else
    {
        pos.x += moving_dir.x * step;
        pos.y += moving_dir.y * step;
    }
}

bool Entity::checkAABB(const Entity& a, const Entity& b)
{
    bool overlapX = a.pos.x < b.pos.x + b.size.x && a.pos.x + a.size.x > b.pos.x;
    bool overlapY = a.pos.y < b.pos.y + b.size.y && a.pos.y + a.size.y > b.pos.y;
    return overlapX && overlapY;
}

float Entity::Distance(const Vec2& a, const Vec2& b)
{
    Vec2 diff = a - b;
    return diff.Length();
}   