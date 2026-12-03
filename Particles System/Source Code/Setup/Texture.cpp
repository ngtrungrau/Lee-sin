#include "Texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Texture::Texture(const std::string& path)
	: m_id(0), m_data(nullptr), m_width(0), m_height(0), m_BPP(0)
{
	stbi_set_flip_vertically_on_load(1);
	m_data = stbi_load(path.c_str(), &m_width, &m_height, &m_BPP, 4);

	if (!m_data)
	{
		ERROR_LOG(std::string("[Texture Error] Không load được ảnh: ") + path);
		return;
	}

	glCall(glGenTextures(1, &m_id));
	glCall(glBindTexture(GL_TEXTURE_2D, m_id));

	glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
	glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
	glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
	glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));

	glCall(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_data));
	glCall(glBindTexture(GL_TEXTURE_2D, 0));

	stbi_image_free(m_data);
	m_data = nullptr;
}

Texture::Texture(unsigned int width, unsigned int height, const void* data)
	: m_id(0), m_data(nullptr), m_width(width), m_height(height), m_BPP(4)
{
	glCall(glGenTextures(1, &m_id));
	glCall(glBindTexture(GL_TEXTURE_2D, m_id));

	glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
	glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
	glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
	glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));

	glCall(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data));
	glCall(glBindTexture(GL_TEXTURE_2D, 0));
}

Texture::~Texture()
{
	glCall(glDeleteTextures(1, &m_id));
}

void Texture::Bind(unsigned int slot) const
{
	glCall(glActiveTexture(GL_TEXTURE0 + slot));
	glCall(glBindTexture(GL_TEXTURE_2D, m_id));
}

void Texture::UnBind() const
{
	glCall(glBindTexture(GL_TEXTURE_2D, 0));
}