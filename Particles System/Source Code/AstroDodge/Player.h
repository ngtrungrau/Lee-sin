#pragma once
#include"Maths.h"
#include "KeyBoard.h"

class Player
{
private:
	
	

	Vec2 dir;
	Vec2 mouse_pos;
	bool isMoving;
public:
	Vec3 pos;
	Vec2 size;
	float speed;
	Vec4 color;
	unsigned int texId;
	Player(Vec3 pos,Vec2 size,float speed,Vec4 color,unsigned int texId);
	void Move(float delta_time);
};