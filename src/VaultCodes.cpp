#include "VaultCodes.hpp"
#include <Geode/ui/Popup.hpp>
#include <Geode/binding/ButtonSprite.hpp>

using namespace geode::prelude;

namespace {

struct CodeEntry {
    std::string_view code;
    std::string_view reward;
};

constexpr CodeEntry kTheVault[] = {
    { "lenny",        "Lenny face icon"                       },
    { "spooky",       "The Spooky icon"                       },
    { "neverending",  "Unlocks a permanent hint icon"         },
    { "gimmiethecolor","Unlocks a new color"                  },
    { "sparky",       "Unlocks the Sparky icon"               },
    { "blockbite",    "Unlocks a new icon"                    },
    { "8",            "Unlocks a color"                       },
    { "the challenge","Sends you to The Challenge level"      },
    { "mule",         "Unlocks 'The Mule' comment"            },
    { "com.robtop...","Long code - unlocks a UFO"             },
};

constexpr CodeEntry kVaultOfSecrets[] = {
    { "brain power",  "Unlocks a new icon"                    },
    { "seven",        "Unlocks the number 7 icon"             },
    { "gimmie",       "Unlocks a color"                       },
    { "cod3breaker",  "Unlocks the Code Breaker achievement"  },
    { "glubfub",      "Unlocks the Yellow UFO"                },
    { "you shall not pass","Cheeky rejection message"         },
    { "ahead",        "Unlocks the Demon Guardian icon"       },
    { "gandalfpotter","Unlocks a new icon"                    },
    { "volcano",      "Unlocks 500 orbs"                      },
    { "hate mail",    "Reference gag from Robtop"             },
};

constexpr CodeEntry kChamberOfTime[] = {
    { "volcano",      "Unlocks a new color"                   },
    { "cthulhu",      "Unlocks the Cthulhu-themed icon"       },
    { "seeker",       "Unlocks a new icon"                    },
    { "vertigo",      "Sends you to the Vertigo level"        },
    { "gimmegold",    "Unlocks an orb reward"                 },
    { "sevenfour",    "Reference gag"                         },
};

constexpr CodeEntry kWraithVault[] = {
    { "the last secret", "Unlocks the Wraith icon"            },
    { "wraith",          "Unlocks a spooky color pair"        },
    { "boo",             "Unlocks a hint dialogue"            },
    { "ghost",           "Unlocks the Ghost trail"            },
    { "the tomb",        "Reference to the Tomb of Technology"},
};

constexpr CodeEntry kChestRoom[] = {
    { "(no codes)", "Chests are unlocked with keys." },
};

std::string_view vaultTitle(VaultKind kind) {
    switch (kind) {
        case VaultKind::TheVault:       return "The Vault";
        case VaultKind::VaultOfSecrets: return "Vault of Secrets";
        case VaultKind::ChamberOfTime:  return "Chamber of Time";
        case VaultKind::WraithVault:    return "Vault of the Dead";
        case VaultKind::ChestRoom:      return "Chest Room";
    }
    return "Vault";
}

std::span<const CodeEntry> vaultCodes(VaultKind kind) {
    switch (kind) {
        case VaultKind::TheVault:       return kTheVault;
        case VaultKind::VaultOfSecrets: return kVaultOfSecrets;
        case VaultKind::ChamberOfTime:  return kChamberOfTime;
        case VaultKind::WraithVault:    return kWraithVault;
        case VaultKind::ChestRoom:      return kChestRoom;
    }
    return {};
}

// ---------------------------------------------------------------------------
//  Исправленный Popup с правильной генерацией UI
// ---------------------------------------------------------------------------
class VaultCodesPopup : public Popup {
protected:
    VaultKind m_kind{ VaultKind::TheVault };

    bool init(VaultKind kind) {
        m_kind = kind;
        
        // ИСПРАВЛЕНИЕ 1: Используем стандартный спрайт вместо nullptr
        if (!Popup::init(380.f, 240.f, "GJ_square01.png", CCRect(0, 0, 0, 0)))
            return false;

        this->setTitle(std::string(vaultTitle(kind)) + " Codes");

        auto const contentSize = m_mainLayer->getContentSize();
        const CCSize scrollSize{ contentSize.width - 40.f, contentSize.height - 70.f };

        // ИСПРАВЛЕНИЕ 2: Нормальный полупрозрачный фон для списка (как в самой игре)
        auto listBg = cocos2d::extension::CCScale9Sprite::create("square02_small.png");
        listBg->setContentSize(scrollSize);
        listBg->setOpacity(120);
        listBg->setPosition(contentSize.width / 2.f, (contentSize.height / 2.f) - 10.f);
        m_mainLayer->addChild(listBg);

        auto scroll = ScrollLayer::create(scrollSize);
        scroll->setPosition(
            listBg->getPositionX() - scrollSize.width / 2.f,
            listBg->getPositionY() - scrollSize.height / 2.f
        );

        // Безопасная проверка настройки spoilers
        bool spoilers = true;
        if (Mod::get()->hasSetting("spoilers")) {
            spoilers = Mod::get()->getSettingValue<bool>("spoilers");
        }

        auto codes = vaultCodes(kind);
        const float rowHeight = 25.f;
        const float contentHeight = std::max(scrollSize.height, codes.size() * rowHeight);
        float currentY = contentHeight;

        // ИСПРАВЛЕНИЕ 3: Выводим коды в виде аккуратных колонок вместо одного текста
        int index = 0;
        for (auto const& e : codes) {
            currentY -= rowHeight;

            // Чередование фона строк для читабельности
            if (index % 2 == 0) {
                auto rowBg = CCLayerColor::create({0, 0, 0, 60}, scrollSize.width, rowHeight);
                rowBg->setPosition(0, currentY);
                scroll->m_contentLayer->addChild(rowBg);
            }
            index++;

            std::string codeStr = spoilers ? std::string(e.code) : std::string(e.code.size(), '*');
            
            // Колонка 1: Код (Желтый цвет, выровнен по правому краю)
            auto codeLabel = CCLabelBMFont::create(codeStr.c_str(), "chatFont.fnt");
            codeLabel->setAnchorPoint({ 1.f, 0.5f }); 
            codeLabel->setPosition(scrollSize.width * 0.42f, currentY + rowHeight / 2.f);
            codeLabel->setScale(0.65f);
            codeLabel->setColor({255, 235, 100}); // Желтоватый оттенок
            scroll->m_contentLayer->addChild(codeLabel);

            // Разделитель (Двоеточие)
            auto sep = CCLabelBMFont::create(":", "chatFont.fnt");
            sep->setPosition(scrollSize.width * 0.44f, currentY + rowHeight / 2.f);
            sep->setScale(0.65f);
            scroll->m_contentLayer->addChild(sep);

            // Колонка 2: Награда (Белый цвет, выровнен по левому краю)
            auto rewardLabel = CCLabelBMFont::create(std::string(e.reward).c_str(), "chatFont.fnt");
            rewardLabel->setAnchorPoint({ 0.f, 0.5f });
            rewardLabel->setPosition(scrollSize.width * 0.46f, currentY + rowHeight / 2.f);
            rewardLabel->setScale(0.55f);
            scroll->m_contentLayer->addChild(rewardLabel);
        }

        scroll->m_contentLayer->setContentSize({scrollSize.width, contentHeight});
        scroll->moveToTop();
        m_mainLayer->addChild(scroll);

        return true;
    }

public:
    static VaultCodesPopup* create(VaultKind kind) {
        auto ret = new VaultCodesPopup();
        if (ret->init(kind)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class InfoHandler : public CCObject {
public:
    VaultKind kind;
    static InfoHandler* create(VaultKind k) {
        auto h = new InfoHandler();
        h->kind = k;
        h->autorelease();
        return h;
    }
    void onInfo(CCObject*) {
        vaultcodes::showInfoPopup(kind);
    }
};

} // namespace

namespace vaultcodes {

void showInfoPopup(VaultKind kind) {
    if (auto pop = VaultCodesPopup::create(kind)) pop->show();
}

void injectInfoButton(CCNode* layer, VaultKind kind) {
    if (!layer) return;

    if (layer->getChildByID("arena.vault-codes/info-menu")) return;

    auto winSize = CCDirector::get()->getWinSize();
    auto handler = InfoHandler::create(kind);
    
    auto sprite  = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
    auto button  = CCMenuItemSpriteExtra::create(
        sprite, handler, menu_selector(InfoHandler::onInfo)
    );
    button->setID("info-button"_spr);

    auto menu = CCMenu::create();
    menu->addChild(button);
    menu->setID("arena.vault-codes/info-menu");

    constexpr float inset = 25.f;
    menu->setPosition(winSize.width - inset, winSize.height - inset);

    layer->addChild(menu, 1000);
}

} // namespace vaultcodes