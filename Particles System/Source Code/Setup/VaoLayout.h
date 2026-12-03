#pragma once
#include<glew.h>
#include<vector>
#include "Debug.h"
struct Element
{
	unsigned int type;
	unsigned int count;
	unsigned int getSize() const;
};
class VaoLayout
{
private:
	std::vector<Element> elements;
	unsigned int stride;
public:
	VaoLayout();
	VaoLayout& Add(unsigned int type, unsigned int count);
	const std::vector<Element>& getElements()const;
   unsigned int getStride() const;
};