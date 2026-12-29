#include "VertexBuffer.h"
VertexBuffer::VertexBuffer(unsigned int size):size(size)
{
	glGenBuffers(1,&m_id);
	Bind();
	glCall(glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW));
}

VertexBuffer::~VertexBuffer()
{
	glCall(glDeleteBuffers(1, &m_id));
}

void VertexBuffer::Bind()const
{
	glCall(glBindBuffer(GL_ARRAY_BUFFER, m_id));
}

void VertexBuffer::UnBind()const
{
	glCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
}

void VertexBuffer::setData(const void* data, unsigned int size)
{
	Bind();
	glCall(glBufferSubData(GL_ARRAY_BUFFER, 0, size, data));
	UnBind();
}
