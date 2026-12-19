#pragma once
#include <_types.h>
#include <gui/Screen.hpp>

namespace Touch {
	struct THeader;
	struct TButton;
}
struct NinePatchLayer;
struct ImageButton;
struct OptionsScreen: Screen
{
	Touch::THeader* headerOptions;
	Touch::TButton* buttonBack;
	ImageButton* highlightedCategory;
	std::vector<ImageButton*> categories;
	std::vector<struct OptionsPane*> optionPanes;
	struct OptionsPane* selectedCategory;
	NinePatchLayer* inactiveCategoryBg;
	NinePatchLayer* activeCategoryBg;
	int32_t field_84, field_88;
	bool_t isInWorld;

	OptionsScreen(bool_t);

	void closeScreen();
	int32_t createCategoryButton(int32_t, int32_t, struct ImageDef&, int32_t, int32_t, int32_t, int32_t);
	void createCategoryButtons(void);
	void generateOptionScreens(void);
	void selectCategory(int32_t);

	virtual ~OptionsScreen();
	virtual void render(int32_t, int32_t, float);
	virtual void init();
	virtual void setupPositions();
	virtual bool_t handleBackEvent(bool_t);
	virtual void tick();
	virtual void removed();
	virtual bool_t renderGameBehind(){
		return 1;
	}
	virtual void setTextboxText(const std::string&);
	virtual void buttonClicked(Button*);
	virtual void mouseClicked(int32_t, int32_t, int32_t);
	virtual void mouseReleased(int32_t, int32_t, int32_t);
	virtual void keyPressed(int32_t);
	virtual void keyboardNewChar(const std::string&, bool_t);

};
