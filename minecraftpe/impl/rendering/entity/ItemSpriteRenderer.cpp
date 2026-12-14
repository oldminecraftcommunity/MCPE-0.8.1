#include <rendering/entity/ItemSpriteRenderer.hpp>
#include <item/Item.hpp>
#include <rendering/Tesselator.hpp>
#include <rendering/EntityRenderDispatcher.hpp>

ItemSpriteRenderer::ItemSpriteRenderer(Item* a2)
	: meshBuffer(),item(a2), textureFile() {
	AppPlatform::_singleton->addListener(this, 1.0f);
}

ItemSpriteRenderer::~ItemSpriteRenderer() {
	AppPlatform::_singleton->removeListener(this);
}
void ItemSpriteRenderer::render(Entity* e, float x, float y, float z, float a6, float a7) {
	if(!this->meshBuffer.arrayBuffer || this->meshBuffer.arraysCount <= 3 || !this->meshBuffer.drawMode || !this->meshBuffer.vertexFormat) {
		const TextureUVCoordinateSet* icon = this->item->getIcon(0, 0, 0);
		this->textureFile = this->item->itemTexture;
		float minX = icon->minX;
		float maxX = icon->maxX;
		float minY = icon->minY;
		float maxY = icon->maxY;
		Tesselator::instance.begin(4);
		Tesselator::instance.normal(Vec3::UNIT_Z);
		Tesselator::instance.vertexUV(-0.5f, -0.25f, 0, minX, maxY);
		Tesselator::instance.vertexUV(0.5f, -0.25f, 0, maxX, maxY);
		Tesselator::instance.vertexUV(0.5f, 0.75f, 0, maxX, minY);
		Tesselator::instance.vertexUV(-0.5f, 0.75f, 0, minX, minY);
		this->meshBuffer = Tesselator::instance.end();
	}
	glEnable(0xBC0u);
	glPushMatrix();
	glTranslatef(x, y, z);
	glScalef(0.5, 0.5, 0.5);
	this->bindTexture(this->textureFile);
	glRotatef(180.0 - EntityRenderer::entityRenderDispatcher->field_14, 0, 1, 0);
	glRotatef(-EntityRenderer::entityRenderDispatcher->field_18, 1, 0, 0);
	this->meshBuffer.render();
	glPopMatrix();
	glDisable(0xBC0u);
}
