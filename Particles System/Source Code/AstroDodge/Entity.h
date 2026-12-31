// Entity.h
#pragma once
#include <string>
#include "Maths.h"

class Entity
{
protected:
    Vec2 moving_dir = { 0.0f, 0.0f };
    Vec2 pos_target = { 0.0f, 0.0f };
    bool isMoving = false;

public:
    std::string name;
    Vec3 pos;
    Vec2 size;
    float speed;
    Vec4 color;
    unsigned int texId;
    bool isActive = true;

    Entity(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId = 0);
    virtual ~Entity() = default;

    void MoveTo(const Vec2& target);
    virtual void UpdateMove(float dt);
    void StopMove() { isMoving = false; }
    bool IsMoving() const { return isMoving; }

    Vec2 GetCenter() const { return { pos.x + size.x * 0.5f, pos.y + size.y * 0.5f }; }

    static bool checkAABB(const Entity& a, const Entity& b);
    static float Distance(const Vec2& a, const Vec2& b);
};