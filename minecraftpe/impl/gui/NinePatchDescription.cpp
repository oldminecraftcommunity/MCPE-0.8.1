#include <gui/NinePatchDescription.hpp>
#include <util/IntRectangle.hpp>
#include <rendering/textures/TextureData.hpp>

NinePatchDescription::NinePatchDescription(float texMinX, float texMinY, float a4, float a5, float a6, float a7, float a8, float a9, float w1, float w2, float h1, float h2){
	this->textureX[0] = texMinX;
	this->textureX[1] = texMinX+a4;
	this->textureX[2] = texMinX+a5;
	this->textureX[3] = texMinX+a6;

	this->textureY[0] = texMinY;
	this->textureY[1] = texMinY+a7;
	this->textureY[2] = texMinY+a8;
	this->textureY[3] = texMinY+a9;
	this->field_20 = w1;
	this->field_24 = w2;
	this->field_28 = h1;
	this->field_2C = h2;
	this->width = -1;
	this->height = -1;

}

NinePatchDescription NinePatchDescription::createSymmetrical(int32_t atlasW, int32_t atlasH, const IntRectangle& tex, int32_t patchW, int32_t patchH){
	NinePatchDescription ret(tex.minX, tex.minY, patchW, tex.width-patchW, tex.width, patchH, tex.height-patchH, tex.height, patchW, patchW, patchH, patchH);
	if(atlasW > 0) ret.transformUVForImageSize(atlasW, atlasH);
	return ret;
}

void NinePatchDescription::transformUVForImage(const TextureData& texture){
	this->transformUVForImageSize(texture.image.width, texture.image.height);
}

void NinePatchDescription::transformUVForImageSize(int32_t w, int32_t h){
	if(this->width < 0){
		this->height = 1;
		this->width = 1;
	}

	float width = this->width;
	this->width = (float)w;
	float v4 = width/w;
	int32_t height = this->height;
	float v6 = (float)height/(float)h;
	this->textureX[0] *= v4;
	this->textureX[1] *= v4;
	this->textureX[2] *= v4;
	this->textureX[3] *= v4;

	this->textureY[0] *= v6;
	this->textureY[1] *= v6;
	this->textureY[2] *= v6;
	this->textureY[3] *= v6;
}

