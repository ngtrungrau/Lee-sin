#pragma once
#include <glew.h>
#include "Vao.h"
#include "Shader.h"
#include "Debug.h"

class Renderer
{
private:
	Renderer() = default;
	~Renderer() = default;
public:
	Renderer(const Renderer& other) = delete;
	Renderer& operator=(const Renderer&) = delete;
	static Renderer& getInstance()
	{
		static Renderer instance;
		return instance;
	}
	void Draw(const Vao& va, const Shader& sh, unsigned int indexCount) const;
	void Clear() const;
};