#pragma once
#include <glew.h>
#include <string>
#include "Debug.h"
class Texture
{
private:
	unsigned int m_id;
	unsigned char* m_data;
	int m_width, m_height, m_BPP;
public:
	Texture(const std::string& path);
	Texture(unsigned int width, unsigned int height, const void* data); // Dùng tạo White Texture 1x1
	~Texture();

	void Bind(unsigned int slot = 0) const;
	void UnBind() const;

	inline int GetWidth() const { return m_width; }
	inline int GetHeight() const { return m_height; }
	inline unsigned int GetId() const { return m_id; }
};