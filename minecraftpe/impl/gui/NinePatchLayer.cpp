#include <gui/NinePatchLayer.hpp>
#include <rendering/Textures.hpp>
#include <rendering/Tesselator.hpp>

NinePatchLayer* NinePatchLayer::setExcluded(int32_t a2){
	this->excluded = a2;
	return this;
}
NinePatchLayer* NinePatchLayer::exclude(int32_t a2){
	return this->setExcluded((1 << a2) | this->excluded);
}

void NinePatchLayer::getPatchInfo(int32_t a2, int32_t a3, float& xMin, float& xMax, float& yMin, float& yMax){
	switch(a2){
		case 0:
			xMin = 0;
			xMax = this->patchDescription.field_20;
			break;
		case 1:
			xMin = this->patchDescription.field_20;
			xMax = this->width2 - this->patchDescription.field_24;
			break;
		case 2:
			xMin = this->width2 - this->patchDescription.field_24;
			xMax = this->width2;
			break;
	}

	switch(a3){
		case 0:
			yMin = 0;
			yMax = this->patchDescription.field_28;
			break;
		case 1:
			yMin = this->patchDescription.field_28;
			yMax = this->height2 - this->patchDescription.field_2C;
			break;
		case 2:
			yMin = this->height2 - this->patchDescription.field_2C;
			yMax = this->height2;
			break;
	}
}

void NinePatchLayer::buildQuad(int32_t n){
	NinePatchLayer::CachedQuad* cq = &this->cachedQuads[n];
	int32_t v4 = n/3;
	int32_t v5 = n%3;

	cq->txMin = this->patchDescription.textureX[v5];
	cq->txMax = this->patchDescription.textureX[v5 + 1];
	cq->tyMin = this->patchDescription.textureY[v4];
	cq->tyMax = this->patchDescription.textureY[v4+1];
	cq->z = 0;

	this->getPatchInfo(v5, v4, cq->xMin, cq->xMax, cq->yMin, cq->yMax);
}

void NinePatchLayer::setSize(float w, float h){
	if(w != this->width2 || h != this->height2){
		int32_t v4 = 0;
		int32_t v5;
		this->width2 = w;
		this->height2 = h;
		do{
			v5 = v4++;
			this->buildQuad(v5);
		}while(v4 != 9);
	}
}

NinePatchLayer::NinePatchLayer(const NinePatchDescription& desc, const std::string& str, Textures* tex, float w, float h) :
	GuiElement(1, 1, 0, 0, 24, 24), patchDescription(desc), width2(-1), height2(-1), field_64(str), textures(tex), excluded(0){
	this->setSize(w, h);
}

void NinePatchLayer::d(Tesselator& t, const NinePatchLayer::CachedQuad& q){
	t.vertexUV(q.xMin, q.yMax, q.z, q.txMin, q.tyMax);
	t.vertexUV(q.xMax, q.yMax, q.z, q.txMax, q.tyMax);
	t.vertexUV(q.xMax, q.yMin, q.z, q.txMax, q.tyMin);
	t.vertexUV(q.xMin, q.yMin, q.z, q.txMin, q.tyMin);
}
void NinePatchLayer::draw(struct Tesselator& t, float x, float y){
	this->textures->loadAndBindTexture(this->field_64);
	t.begin(36);
	int32_t v8 = 1;
	t.addOffset(x, y, 0);
	for(int32_t i = 0; i != 9; ++i){
		if((this->excluded & v8) == 0) {
			this->d(t, this->cachedQuads[i]);
		}
		v8 *= 2;
	}
	t.addOffset(-x, -y, 0);
	t.draw(1);
}
