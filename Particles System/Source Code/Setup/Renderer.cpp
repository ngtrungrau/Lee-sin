#include "Renderer.h"

void Renderer::Clear() const
{
	glCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
}

void Renderer::Draw(const Vao& va, const Shader& sh, unsigned int indexCount) const
{
	if (indexCount == 0) return;

	va.Bind();
	sh.Bind();
	glCall(glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr));
}