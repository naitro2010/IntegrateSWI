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
        if (auto Slow = dataHandler->LookupForm(0x000800, "SLOPPY Webs - Interactive.esp")) {
            if (auto SlowEffect = Slow->As<RE::EffectSetting>()) {
                SlowEffect->formFlags|= RE::TESForm::RecordFlags::kFormRetainsID;
                auto &attached_scripts = *(RE::BSTHashMap<RE::VMHandle, RE::BSTSmallSharedArray<RawScript *>> *) (&(
                    RE::SkyrimVM::GetSingleton()->GetImpl()->GetObjectBindPolicy()->attachedScripts));
        
                RE::SkyrimVM::GetSingleton()->GetImpl()->GetObjectBindPolicy()->attachedScriptsLock.Lock();
                uint32_t property_count = 0;
                RawScript *new_script = (RawScript *) _aligned_malloc(0x18 + (0x20 * property_count) + 0x20, 0x20);
                memset(new_script, 0x0, 0x18 + (0x20 * property_count) + 0x20);
                new_script->unk_one = 1;
                new_script->script_name = RE::BSFixedString("IntegrateSWIEffect");
                new_script->prop_dword_count = 8 * property_count;
                auto script_array = (RE::BSTSmallSharedArray<RawScript *> *) _aligned_malloc(0x20, 0x20);
                memset(script_array, 0, 0x20);
                (*script_array)[0] = new_script;
                *(unsigned int *) script_array = 0x1;
                attached_scripts.insert(RE::BSTTuple(0x0000FFFF00000000|SlowEffect->formID, *script_array));
                RE::SkyrimVM::GetSingleton()->GetImpl()->GetObjectBindPolicy()->attachedScriptsLock.Unlock();    
            }
        }
        if (auto Slow = dataHandler->LookupForm(0x000801, "SLOPPY Webs - Interactive.esp")) {
            if (auto SlowSpell = Slow->As<RE::SpellItem>()) {
            
            
                if (SlowSpell->effects.size() == 1) {
                    SlowSpell->effects[0]->SetDuration(30);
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
