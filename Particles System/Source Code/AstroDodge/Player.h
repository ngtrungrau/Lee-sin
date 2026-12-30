#pragma once
#include "Maths.h"
#include "KeyBoard.h"
#include "Entity.h"
#include"SonicWave.h"
#include"Asteroid.h"
class Player : public Entity
{
	enum class PlayerState
	{
		Normal,
		DashingQ,
		DashingW
	};

public:
	int hp;
	float shield_timer;
	PlayerState state;
	Player(std::string name,Vec3 pos, Vec2 size, float speed, Vec4 color, unsigned int texId = 0);
	void Move();
	void skillQ(SonicWave& sonic_wave);
	void skillQ2(Asteroid& asteroid);
	void skillW();
	void UpdateMove(float dt) override;
};