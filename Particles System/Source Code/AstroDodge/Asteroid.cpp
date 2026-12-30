#include "Asteroid.h"

Asteroid::Asteroid(std::string name, Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId) :
	Entity(name,pos,size,speed,color,texId),isMarked(false),isKicked(false),markTimer(0.0f)
{
	
}

void Asteroid::Kicked(Vec2 dir)
{
	speed = 1200.0f;
	isKicked = true;
	MoveTo(pos.xy + dir * 20.0f);
}
