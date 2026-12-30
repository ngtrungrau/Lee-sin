#include "Player.h"
#include "Maths.h"
#include "DeltaTime.h"
Player::Player(Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId) :
	pos(pos), size(size), speed(speed), color(color), texId(texId),dir(0.0f,0.0f),isMoving(false) {
}

void Player::Move(float delta_time)
{
    KeyBoard& input = KeyBoard::getInstance();

    if (input.IsMouseDown(Mouse::Left))
    {
        mouse_pos = input.GetMouseWorldPos();
        Vec2 toTarget = mouse_pos - pos.xy;
        float dist = toTarget.Length();

        if (dist > 0.0001f)
        {
            dir = toTarget;
            dir.Normalize();
            isMoving = true;
        }
    }

    if (isMoving)
    {
        Vec2 toTarget = mouse_pos - pos.xy;
        float dist = toTarget.Length();
        float step = speed * delta_time;

        if (dist <= step)
        {
            pos.x = mouse_pos.x;
            pos.y = mouse_pos.y;
            isMoving = false;
        }
        else
        {
            pos.x += dir.x * step;
            pos.y += dir.y * step;
        }
    }
}