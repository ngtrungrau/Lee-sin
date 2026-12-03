#pragma once
struct Vertex
{
	union 
	{
		float pos[3];
		struct
		{
			float  x, y, z;
		};
	};
	union 
	{
		float color[4];
		struct
		{
			float  r, g, b, a;
		};
	};
	union
	{
		float uv[2];
		struct  
		{
			float u, v;
		};	
	};
	float texture_index;
};
