#include "Entity.h"

void Entity::MoveTo(const Vec2& target)
{
    pos_target = target;
    Vec2 Target = pos_target - pos.xy;
    float dist = Target.Length();

    if (dist > 0.0001f)
    {
        moving_dir = Target;
        moving_dir.Normalize();
        isMoving = true;
    }
}

void Entity::UpdateMove(float delta_time) 
{
    if (isMoving)
    {
        std::cout << name << " " << pos.x << " " << pos.y << '\n';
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
}
