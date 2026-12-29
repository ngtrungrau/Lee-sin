#pragma once
#include"Maths.h"
struct Vertex
{
	union 
	{
		float pos[3];
		struct
		{
			float  x, y, z;
		};
		Vec3 posVec3;
	};
	union 
	{
		float color[4];
		struct
		{
			float  r, g, b, a;
		};
		Vec4 colorVec4;
	};
	union
	{
		float uv[2];
		struct  
		{
			float u, v;
		};	
		Vec2 uvVec2;
	};
	float texture_index;
	Vertex()
		: posVec3(0.0f, 0.0f, 0.0f)
		, colorVec4(0.0f, 0.0f, 0.0f, 0.0f)
		, uvVec2(0.0f, 0.0f)
		, texture_index(0.0f)
	{}
};
