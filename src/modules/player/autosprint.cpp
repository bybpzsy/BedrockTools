#include "autosprint.hpp"
#include <bedrocktools/events/EventBus.hpp>
#include <bedrocktools/sdk/input/MoveInput.hpp>

AutoSprintModule::AutoSprintModule()
    : Module("AutoSprint", "为你保持原版疾跑输入") {}

void AutoSprintModule::onInit() {
    bedrocktools::events::bus().subscribe<bedrocktools::events::LocalPlayerPreTickEvent>([this](auto& event) {
        if (!enabled || !event.player) return;
        auto* input = bedrocktools::sdk::moveInputComponent(event.player);
        if (!input) return;
        input->mRawInputState.set(MoveInputState::Flag::SprintDown, true);
    }, bedrocktools::events::EventPriority::First);
}
