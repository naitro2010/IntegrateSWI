#include "GameEventHandler.h"
#include "Hooks.h"

namespace plugin {
    void GameEventHandler::onLoad() {
        logger::info("onLoad()");
        Hooks::install();
    }

    void GameEventHandler::onPostLoad() {
        logger::info("onPostLoad()");
    }

    void GameEventHandler::onPostPostLoad() {
        logger::info("onPostPostLoad()");
    }

    void GameEventHandler::onInputLoaded() {
        logger::info("onInputLoaded()");
    }

    typedef struct RawProp {
            RE::BSFixedString name;
            uint64_t prop_type;
            uint64_t raw_value;
            uint64_t array_value;
    } RawProp;
    typedef struct RawScript {
            uint64_t unk_one;               // 00
            RE::BSFixedString script_name;  // 08
            uint64_t prop_dword_count;      // 10
            RawProp props[];                // 18
    } RawScript;
        
    void GameEventHandler::onDataLoaded() {
        auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
        if (!vm) {
            return;
        }
        auto policy = vm->GetObjectHandlePolicy();
        if (!policy) {
            return;
        }
        auto dataHandler = RE::TESDataHandler::GetSingleton();
        if (!dataHandler) {
            return;
        }
        auto webeffect = dataHandler->LookupForm(0x12c8, "Devious Arachnophobia.esp");
        if (!webeffect || !webeffect->As<RE::EffectSetting>()) {
            return;
        }
        

        if (auto Slow = dataHandler->LookupForm(0x000801, "SLOPPY Webs - Interactive.esp")) {
            if (auto SlowSpell = Slow->As<RE::SpellItem>()) {
                if (SlowSpell->effects.size() == 1) {
                    logger::info("Added new web effect");
                    SlowSpell->effects[0]->baseEffect = webeffect->As<RE::EffectSetting>();
                    SlowSpell->effects[0]->SetDuration(120);
                }
            }
        }              
        logger::info("onDataLoaded()");
    }

    void GameEventHandler::onNewGame() {
        logger::info("onNewGame()");
    }

    void GameEventHandler::onPreLoadGame() {
        logger::info("onPreLoadGame()");
    }

    void GameEventHandler::onPostLoadGame() {
        logger::info("onPostLoadGame()");
    }

    void GameEventHandler::onSaveGame() {
        logger::info("onSaveGame()");
    }

    void GameEventHandler::onDeleteGame() {
        logger::info("onDeleteGame()");
    }
}  // namespace plugin
