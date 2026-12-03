#include "VertexBuffer.h"
#include<Debug.h>
VertexBuffer::VertexBuffer(int size):size(size)
{
	glGenBuffers(1,&m_id);
	Bind();
	glCall(glBufferData(m_id, size * sizeof(int), nullptr, GL_DYNAMIC_DRAW));

}

VertexBuffer::~VertexBuffer()
{
	glCall(glDeleteBuffers(1, &m_id));
}

void VertexBuffer::Bind()
{
	glCall(glBindBuffer(GL_ARRAY_BUFFER, m_id));
}

void VertexBuffer::UnBind()
{
	glCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
}
