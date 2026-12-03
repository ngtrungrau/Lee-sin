#include "Vao.h"
#include "Debug.h"
#include <cstdint> // Để dùng uintptr_t

Vao::Vao() : vbo(nullptr), ibo(nullptr), m_id(0)
{
	glCall(glGenVertexArrays(1, &m_id));
}

Vao::~Vao()
{
	glCall(glDeleteVertexArrays(1, &m_id));
}

unsigned int Vao::getCountIbo() const
{
	return ibo ? ibo->GetCount() : 0; // Kiểm tra nullptr cho an toàn
}

void Vao::Set(VertexBuffer* vbo, IndexBuffer* ibo, const VaoLayout& layout)
{
	this->vbo = vbo;
	this->ibo = ibo;
	Bind();
	vbo->Bind();
	ibo->Bind();

	unsigned int index = 0;
	uintptr_t offset = 0; // Lưu số byte tính từ đầu struct (0, 12, 28, 36...)
	for (const auto& it : layout.getElements())
	{
		glCall(glEnableVertexAttribArray(index));
		glCall(glVertexAttribPointer(index, it.count, it.type, GL_FALSE, layout.getStride(), (const void*)offset));
		offset += it.getSize(); // Cộng đúng số byte (0 -> 12 -> 28 -> 36)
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