#pragma once
#include<glew.h>
#include<Debug.h>
class VertexBuffer
{
private:
	unsigned int m_id;
	unsigned int size;
public:
	VertexBuffer(unsigned int size);
	~VertexBuffer();
	void Bind() const;
	void UnBind() const;
	void setData(const void* data, unsigned int size);
};