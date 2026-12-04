#pragma once
#include <nbt/ListTag.hpp>
#include <nbt/FloatTag.hpp>

struct ListTag;
struct ListTagFloatAdder
{
	ListTag* tag;
	ListTagFloatAdder(float f)
		: tag(0) {
		(*this)(f);
	}
	void add(const std::string& name, float a2) { /*might not exist?*/
		if(!this->tag) this->tag = new ListTag();
		this->tag->add(new FloatTag(name, a2));
	}
	ListTagFloatAdder& operator()(float a2) {
		this->add("", a2);
		return *this;
	}
};
