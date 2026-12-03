#pragma once
#include<glew.h>
#include"IndexBuffer.h"
#include"VertexBuffer.h"
#include<memory>
#include<Debug.h>
#include<VaoLayout.h>
class Vao
{
private:
	VertexBuffer* vbo;
	IndexBuffer* ibo;
	unsigned int m_id;
public:
	Vao();
	~Vao();
	unsigned int getCountIbo() const;
	void Set(VertexBuffer* vbo,IndexBuffer* ibo,const VaoLayout& layout);
	void Bind()const;
	void UnBind()const;
};