#pragma once
#include"Entity.h"
class Asteroid: public Entity
{
public:
	bool isMarked;
	float markTimer;
	bool isKicked;
public:
	Asteroid(std::string name,Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId);
	void Kicked(Vec2 dir);

};