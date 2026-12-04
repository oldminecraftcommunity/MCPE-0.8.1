#include <gui/NinePatchFactory.hpp>
#include <rendering/Textures.hpp>
#include <util/IntRectangle.hpp>
#include <gui/NinePatchLayer.hpp>

NinePatchFactory::NinePatchFactory(Textures* tex, const std::string& data) : textures(tex), imagePath(data), width(1), height(1){
	TextureData* td = tex->loadAndGetTextureData(data);
	if(td){
		this->width = td->image.width;
		this->height = td->image.height;
	}
}

NinePatchLayer* NinePatchFactory::createSymmetrical(const IntRectangle& tex, int32_t xStart, int32_t yStart, float w, float h){
	NinePatchDescription desc = NinePatchDescription::createSymmetrical(this->width, this->height, tex, xStart, yStart);
	return new NinePatchLayer(desc, this->imagePath, this->textures, w, h);
}
