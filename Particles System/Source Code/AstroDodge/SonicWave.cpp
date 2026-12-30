#include "SonicWave.h"

SonicWave::SonicWave(std::string name,Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId) :
	Entity(name,pos, size, speed, color, texId)
{
	isActive = false;
	this->speed = 1400.0f;
}
void SonicWave::Hit(Asteroid& target)
{
	target.isMarked = true;
	isActive = false;
}

void SonicWave::UpdateMove(float dt)
{
	Entity::UpdateMove(dt); // <-- Gọi hàm di chuyển của lớp cha!
	if (!isMoving) isActive = false;
}
