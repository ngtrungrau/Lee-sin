#include "Renderer.h"

void Renderer::Clear() const
{
	glCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
}

void Renderer::Init()
{
	data = std::make_unique<Vertex[]>(MAX_VERTEX);
	ptr = data.get();
	unsigned int offset = 0;
	for (unsigned int i = 0; i < MAX_INDICES; i += 6)
	{
		indices_arr[i + 0] = offset + 0;
		indices_arr[i + 1] = offset + 1;
		indices_arr[i + 2] = offset + 2;

		indices_arr[i + 3] = offset + 0;
		indices_arr[i + 4] = offset + 2;
		indices_arr[i + 5] = offset + 3;

		offset += 4;
	}
	ibo = std::make_unique<IndexBuffer>(indices_arr, MAX_INDICES);
	vbo = std::make_unique<VertexBuffer>(MAX_VERTEX * sizeof(Vertex));
	layout.Add(GL_FLOAT, 3);//pos
	layout.Add(GL_FLOAT, 4);//color
	layout.Add(GL_FLOAT, 2);//UV
	layout.Add(GL_FLOAT, 1);// texture
	vao = std::make_unique<Vao>();
	vao->Set(vbo.get(), ibo.get(), layout);

	// Shader + textures
	shader = std::make_unique<Shader>("Shader/Default_Shader.shader");
	texture = std::make_unique<Texture>("Texture/Default_Texture.png");
	texture->Bind(0);
	SetupTextureSamplers(shader.get());

	// Texture slot
	texture_slot = 1;
	for (int i = 0; i < TEXTURE_SLOT; i++) check_texture_id[i] = 0;
	check_texture_id[0] = texture->GetId();
}
void Renderer::BeginBatch()
{
	ptr = data.get();
	quadCount = 0;
	texture_slot = 1;
}

void Renderer::EndBatch()
{
	if (quadCount == 0) return;
	unsigned int size = static_cast<unsigned int>((uint8_t*)ptr - (uint8_t*)data.get());
	vbo->setData(data.get(), size);
}

void Renderer::Flush(Shader* shader) const
{
	if (quadCount == 0) return;
	for (int i = 0; i < texture_slot; i++)
	{
		glCall(glActiveTexture(GL_TEXTURE0 + i));
		glCall(glBindTexture(GL_TEXTURE_2D,check_texture_id[i]));
	}
	vao->Bind();
	if (shader == nullptr) this->shader->Bind();
	else shader->Bind();
	glCall(glDrawElements(GL_TRIANGLES, quadCount*6, GL_UNSIGNED_INT,nullptr));
}

void Renderer::Shutdown()
{
	vao.reset();
	vbo.reset();
	ibo.reset();
	data.reset();
	shader.reset();
	texture.reset();
}

void Renderer::SetupTextureSamplers(Shader* s) // set up sampler cho shader
{

	int samplers[32];
	for (int i = 0; i < 32; i++) samplers[i] = i;
	s->Bind();
	s->SetUniform1iv("u_Textures", 32, samplers);

	Mat4 ortho_project;
	ortho_project.Ortho(-WIDTH_WINDOW / 2.0f, WIDTH_WINDOW / 2.0f, -HEIGHT_WINDOW / 2.0f, HEIGHT_WINDOW / 2.0f, -1.0f, 1.0f);
	s->SetUniform4Mat("u_ViewProjection", ortho_project);
}

float Renderer::TextureSlot(unsigned int texture_id)
{
	for (unsigned int i = 1; i < texture_slot; i++)
	{
		if (check_texture_id[i] == texture_id)
			return static_cast<float>(i);
	}

	if (texture_slot >= 32)
	{
		EndBatch();
		Flush();
		BeginBatch();
	}

	float texIndex = static_cast<float>(texture_slot);
	check_texture_id[texture_slot] = texture_id;
	texture_slot++;
	return texIndex;
}

void Renderer::DrawQuad(Vec3 pos, Vec2 size, Vec4 color)
{
	if (quadCount >= MAX_QUADS)
	{
		EndBatch();
		Flush();
		BeginBatch();
	}

	float texIndex = 0.0f;

	// Góc dưới trái
	ptr->posVec3 = pos;
	ptr->colorVec4 = color;
	ptr->uvVec2 = { 0.0f, 0.0f };
	ptr->texture_index = texIndex;
	ptr++;

	// Góc dưới phải
	ptr->posVec3 = { pos.x + size.x, pos.y, pos.z };
	ptr->colorVec4 = color;
	ptr->uvVec2 = { 1.0f, 0.0f };
	ptr->texture_index = texIndex;
	ptr++;

	// Góc trên phải
	ptr->posVec3 = { pos.x + size.x, pos.y + size.y, pos.z };
	ptr->colorVec4 = color;
	ptr->uvVec2 = { 1.0f, 1.0f };
	ptr->texture_index = texIndex;
	ptr++;

	// Góc trên trái
	ptr->posVec3 = { pos.x, pos.y + size.y, pos.z };
	ptr->colorVec4 = color;
	ptr->uvVec2 = { 0.0f, 1.0f };
	ptr->texture_index = texIndex;
	ptr++;

	quadCount++;
}

void Renderer::DrawQuad(Vec3 pos, Vec2 size,unsigned int textureId, Vec4 tintColor)
{
	if (quadCount >= MAX_QUADS)
	{
		EndBatch();
		Flush();
		BeginBatch();
	}

	float texIndex = TextureSlot(textureId);
	// Góc dưới trái
	ptr->posVec3 = pos;
	ptr->colorVec4 = tintColor;
	ptr->uvVec2 = { 0.0f, 0.0f };
	ptr->texture_index = texIndex;
	ptr++;

	// Góc dưới phải
	ptr->posVec3 = { pos.x + size.x, pos.y, pos.z };
	ptr->colorVec4 = tintColor;
	ptr->uvVec2 = { 1.0f, 0.0f };
	ptr->texture_index = texIndex;
	ptr++;

	// Góc trên phải
	ptr->posVec3 = { pos.x + size.x, pos.y + size.y, pos.z };
	ptr->colorVec4 = tintColor;
	ptr->uvVec2 = { 1.0f, 1.0f };
	ptr->texture_index = texIndex;
	ptr++;

	// Góc trên trái
	ptr->posVec3 = { pos.x, pos.y + size.y, pos.z };
	ptr->colorVec4 = tintColor;
	ptr->uvVec2 = { 0.0f, 1.0f };
	ptr->texture_index = texIndex;
	ptr++;

	quadCount++;
}

