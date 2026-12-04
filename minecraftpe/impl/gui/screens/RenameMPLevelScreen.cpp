#include <gui/screens/RenameMPLevelScreen.hpp>
#include <Minecraft.hpp>
#include <level/storage/LevelStorageSource.hpp>
#include <util/Util.hpp>

RenameMPLevelScreen::RenameMPLevelScreen(const std::string& a2) : name(a2) {
}

void RenameMPLevelScreen::render(int32_t a2, int32_t a3, float a4) {
	this->renderBackground(0);
	int inputStatus = this->minecraft->platform()->getUserInputStatus();
	if(inputStatus == 0){
		this->minecraft->screenChooser.setScreen(START_MENU_SCREEN);
	}else if(inputStatus == 1){
		std::vector<std::string> v14 = this->minecraft->platform()->getUserInput();
		if(v14.begin() != v14.end()) {
			std::string dest = v14[0];
			for(int v8 = 0; v8 != 15; ++v8){
				dest = *Util::stringReplace(dest, std::string(1, "\x2f\x0a\x0d\x09\x00\x0c\x60\x3f\x2a\x5c\x3c\x3e\x7c\x22\x3a"[v8]), "", -1);
			}
			if(dest.size() == 0) {
				dest = "saved_world";
			}
			this->minecraft->getLevelSource()->renameLevel(this->name, dest);
		}
	}
}
void RenameMPLevelScreen::init() {
	AppPlatform* v1 = this->minecraft->platform();

	v1->showDialog(4);
	v1->createUserInput();
}
