#pragma once
#include<glew.h>
class IndexBuffer
{
private:
	unsigned int m_id;
	unsigned int count;
public:
	IndexBuffer(const unsigned int* data, unsigned int count);
	~IndexBuffer();
	void Bind() const;
	void UnBind() const;
	unsigned int GetCount()const;

};