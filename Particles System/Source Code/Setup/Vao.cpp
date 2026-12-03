#include "Vao.h"

Vao::Vao()
{
	glCall(glGenVertexArrays(1, &m_id));
}
Vao::~Vao()
{
	glCall(glDeleteVertexArrays(1, &m_id));
}
void Vao::Set(VertexBuffer* vbo, IndexBuffer* ibo, const VaoLayout& layout)
{
	this->vbo = vbo;
	this->ibo = ibo;
	Bind();
	vbo->Bind();
	ibo->Bind();
	unsigned int index = 0;
	unsigned int start = 0;
	for (const auto& it : layout.getElements())
	{
		glCall(glEnableVertexAttribArray(index));
		glCall(glVertexAttribPointer(index, it.count, it.type, GL_FALSE, layout.getStride(),(const void*)(start)));
		start += it.getSize();
		index++;
	}
	UnBind();
}
void Vao::Bind() const
{
	glCall(glBindVertexArray(m_id));
}

void Vao::UnBind() const
{
	glCall(glBindVertexArray(0));
}
