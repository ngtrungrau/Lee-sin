#pragma once
#include<glew.h>

class VertexBuffer
{
private:
	float* data;
	unsigned int m_id;
	unsigned int size;
public:
	VertexBuffer(int size);
	~VertexBuffer();
	void Bind();
	void UnBind();
};