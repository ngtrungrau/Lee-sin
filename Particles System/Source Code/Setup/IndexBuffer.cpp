#include "IndexBuffer.h"
#include<Debug.h>
IndexBuffer::IndexBuffer(const unsigned int* data, unsigned int count):
	count(count),m_id(0)
{
	glCall(glGenBuffers(1, &m_id));
	Bind();
	glCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(count), data, GL_STATIC_DRAW));
}

IndexBuffer::~IndexBuffer()
{
	glCall(glDeleteBuffers(1, &m_id));
}

void IndexBuffer::Bind() const
{
	glCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id));
}

void IndexBuffer::UnBind() const
{
	glCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0));
}

unsigned int IndexBuffer::GetCount() const
{
	return count;
}
