#include "../layers/ImportPopup.h"

#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/EditButtonBar.hpp>
#include <Geode/binding/GameManager.hpp>

using namespace geode::prelude;

// This hook adds a custom button
class $modify(MyEditorUI, EditorUI) {

	// Checks does there are selected objects. If so, creates ImportPopup
	void onImgToGD(CCObject*) {
	    auto selectedObjs = CCArrayExt<GameObject*>(this->getSelectedObjects());

		if (selectedObjs.size() != 1) {
			return FLAlertLayer::create(
    			"Info",
                "You have to choose <cg>exactly one</c> object to be the down-left corner of the image!",
    			"OK"
			)->show();
		}

		auto importPopup = ImportPopup::create(selectedObjs[0]->getPosition());
		CCScene::get()->addChild(importPopup);
	}

	// had to rebuild this because the ui changed so much (and im lazy)
	// and the old code was... curious
	bool init(LevelEditorLayer* editorLayer) {
		if (!EditorUI::init(editorLayer)) return false;
			auto btn = this->getSpriteButton("geometrize2gd.png"_spr, menu_selector(MyEditorUI::onImgToGD), nullptr, 0.5f);
			auto menu = this->getChildByIDRecursive("undo-menu");

			menu->addChild(btn);
			menu->updateLayout();

		return true;
	}	
};
