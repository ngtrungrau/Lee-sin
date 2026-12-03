#include "VaoLayout.h"

VaoLayout::VaoLayout(): stride(0)
{
}

VaoLayout& VaoLayout::Add(unsigned int type,unsigned int count)
{
	 Element element = { type,count };
	 stride += element.getSize();
	 elements.push_back(element);
	 return *this;
}
const std::vector<Element>& VaoLayout::getElements() const
{
	return elements;
}
 unsigned int VaoLayout::getStride() const
{
	return stride;
}
 unsigned int Element::getSize() const
{
	switch (type)
	{
	case GL_FLOAT: return sizeof(float) * count;
	case GL_UNSIGNED_INT: return sizeof(unsigned int) * count;
	case GL_INT: return sizeof(int) * count;
	case GL_BYTE: return sizeof(char) * count;
	default: ERROR_LOG("Not declare this type to element of VaoLayout");
		return 0;
	}
}
