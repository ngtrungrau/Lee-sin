#pragma once
#include "Maths.h"
#include <iostream>
#include <string>
class Entity
{
protected:
	Vec2 moving_dir = { 0.0f, 0.0f };
	Vec2 pos_target = { 0.0f, 0.0f };
	bool isMoving;
	

public:
	std::string name;
	Vec3 pos;
	Vec2 size;
	float speed;
	Vec4 color;
	unsigned int texId;
	bool isActive;

	Entity(std::string name,Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId = 0)
		: name(name),pos(pos), size(size), speed(speed), color(color), texId(texId),isActive(true),
		isMoving(false)
	{}
	void MoveTo(const Vec2& target);
	virtual void UpdateMove(float dt) ;
	virtual ~Entity() = default;
};