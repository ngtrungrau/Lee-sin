#pragma once
#include <glew.h>
#include "Vao.h"
#include "Shader.h"
#include "Debug.h"
#include"Maths.h"
#include "Texture.h"
#include "Vertex.h"
#include"VaoLayout.h"
#include <memory>
#include "Platform.h"
class Renderer
{
private:
	Renderer() = default;
	~Renderer() = default;

	static constexpr unsigned int MAX_QUADS = 10000;
	static constexpr unsigned int MAX_VERTEX = MAX_QUADS * 4;
	static constexpr unsigned int MAX_INDICES = MAX_QUADS * 6;
	static constexpr unsigned int TEXTURE_SLOT = 32;

	std::unique_ptr<Vertex[]> data; 
	Vertex* ptr = nullptr;// Con trỏ di động dùng để ghi đỉnh
	unsigned int quadCount = 0;

	//draw
	std::unique_ptr<Vao> vao;
	VaoLayout layout;
	std::unique_ptr<VertexBuffer> vbo;
	std::unique_ptr<IndexBuffer> ibo;
	unsigned int indices_arr[MAX_INDICES];

	//shader + textures
	std::unique_ptr<Shader> shader;
	std::unique_ptr<Texture> texture;

	// Texture Slot
	unsigned int texture_slot;
	unsigned int check_texture_id[TEXTURE_SLOT];

public:
	Renderer(const Renderer& other) = delete;
	Renderer& operator=(const Renderer&) = delete;
	static Renderer& getInstance()
	{
		static Renderer instance;
		return instance;
	}
	void Clear() const;
	void Init();
	void Shutdown();
	void BeginBatch();
	void EndBatch();
	void Flush(Shader* shader = nullptr) const;
	void SetupTextureSamplers(Shader* s);
	float TextureSlot(unsigned int texture_id);
	void DrawQuad(Vec3 pos, Vec2 size, Vec4 color);
	void DrawQuad(Vec3 pos, Vec2 size, unsigned int textureId, Vec4 tintColor);
	

};