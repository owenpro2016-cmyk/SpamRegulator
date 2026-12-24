#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "ObjectScanner.hpp"
#include <unordered_map>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace {
struct PlayerRuntime {
    int tick = 0;
    int lastRealTick = -100000;
    int alternations = 0;
    bool lastRealButton = false;
    bool realButton = false;
    bool initialized = false;
    bool engaged = false;
    bool syntheticButton = false;
    bool logicalButton = false;
    int nextToggleTick = 0;
};

std::unordered_map<PlayerObject*, PlayerRuntime> s_players;
thread_local bool s_injectedInput = false;

bool settingEnabled() {
    return Mod::get()->getSettingValue<bool>("enabled");
}
int settingPeriod() {
    return std::clamp(static_cast<int>(Mod::get()->getSettingValue<int64_t>("period-ticks")), 2, 12);
}
int settingExitTicks() {
    return std::clamp(static_cast<int>(Mod::get()->getSettingValue<int64_t>("exit-ticks")), 2, 120);
}

void observeRealInput(PlayerObject* player, bool down) {
    if (s_injectedInput || !player) return;
    auto& state = s_players[player];
    if (!state.initialized) {
        state.initialized = true;
        state.realButton = down;
        state.lastRealButton = down;
        state.lastRealTick = state.tick;
        return;
    }
    if (down == state.lastRealButton) return;
    const int delta = state.tick - state.lastRealTick;
    state.alternations = (delta >= 0 && delta <= 3)
        ? std::min(state.alternations + 1, 2) : 1;
    state.lastRealButton = down;
    state.realButton = down;
    state.lastRealTick = state.tick;
}

void setActualButton(PlayerObject* player, PlayerRuntime& state, bool down) {
    if (!player) return;
    if (player->buttonDown(PlayerButton::Jump) != down) {
        s_injectedInput = true;
        if (down) player->pushButton(PlayerButton::Jump);
        else player->releaseButton(PlayerButton::Jump);
        s_injectedInput = false;
    }
    state.syntheticButton = down;
}

void setLogicalButton(PlayerObject* player, PlayerRuntime& state, bool down) {
    state.logicalButton = down;
    setActualButton(player, state, down != player->m_isUpsideDown);
}

void restoreRealButton(PlayerObject* player, PlayerRuntime& state) {
    setActualButton(player, state, state.realButton);
}

bool hasTwoWayClearance(PlayerObject* player) {
    if (!player || !player->m_gameLayer) return false;
    auto layer = typeinfo_cast<GJBaseGameLayer*>(player->m_gameLayer);
    if (!layer || !layer->m_objects) return false;

    const auto bounds = player->getBoundingBox();
    const float direction = player->m_isGoingLeft ? -1.f : 1.f;
    const float lookAhead = std::clamp(player->m_playerSpeed * 5.f, 28.f, 72.f);
    const auto clearance = spamreg::ObjectScanner::scan(
        layer->m_objects, player->getPosition(), bounds,
        direction, lookAhead, 120.f
    );
    return clearance.safeUp && clearance.safeDown && !clearance.blockedAhead;
}

void resetAll() {
    for (auto& [player, state] : s_players) {
        if (player && state.engaged) restoreRealButton(player, state);
    }
    s_players.clear();
}
}

class $modify(SpamRegulatorPlayer, PlayerObject) {
    bool pushButton(PlayerButton button) {
        if (button == PlayerButton::Jump) observeRealInput(this, true);
        return PlayerObject::pushButton(button);
    }

    bool releaseButton(PlayerButton button) {
        if (button == PlayerButton::Jump) observeRealInput(this, false);
        return PlayerObject::releaseButton(button);
    }

    void update(float dt) {
        PlayerObject::update(dt);
        auto& state = s_players[this];
        ++state.tick;

        // m_isDart is the generated binding's Wave-mode flag.
        if (!settingEnabled() || !m_isDart || m_isDead || !m_gameLayer) {
            if (state.engaged) restoreRealButton(this, state);
            state.engaged = false;
            state.alternations = 0;
            state.lastRealTick = state.tick;
            return;
        }

        if (!state.initialized) {
            state.initialized = true;
            state.realButton = buttonDown(PlayerButton::Jump);
            state.lastRealButton = state.realButton;
            state.syntheticButton = state.realButton;
            state.lastRealTick = state.tick;
        }

        if (state.engaged && state.tick - state.lastRealTick > settingExitTicks()) {
            restoreRealButton(this, state);
            state.engaged = false;
            state.alternations = 0;
            return;
        }

        if (!state.engaged && state.alternations >= 2 && hasTwoWayClearance(this)) {
            state.engaged = true;
            state.syntheticButton = buttonDown(PlayerButton::Jump);
            state.logicalButton = state.syntheticButton != m_isUpsideDown;
            state.nextToggleTick = state.tick + 1;
        }

        if (!state.engaged) return;

        // Keep the logical cadence phase stable across gravity portals.
        setLogicalButton(this, state, state.logicalButton);

        const float speed = std::max(0.5f, m_playerSpeed);
        const int cadence = std::clamp(
            static_cast<int>(std::lround(settingPeriod() / speed)), 1, 12
        );
        if (state.tick >= state.nextToggleTick) {
            if (!hasTwoWayClearance(this)) {
                restoreRealButton(this, state);
                state.engaged = false;
                state.alternations = 0;
                return;
            }
            setLogicalButton(this, state, !state.logicalButton);
            state.nextToggleTick = state.tick + cadence;
        }
    }

    void resetObject() {
        auto it = s_players.find(this);
        if (it != s_players.end()) {
            if (it->second.engaged) restoreRealButton(this, it->second);
            s_players.erase(it);
        }
        PlayerObject::resetObject();
    }
};

class $modify(SpamRegulatorPlayLayer, PlayLayer) {
    void resetLevel() {
        resetAll();
        PlayLayer::resetLevel();
    }

    void pauseGame(bool unfocused) {
        resetAll();
        PlayLayer::pauseGame(unfocused);
    }

    void onExit() {
        resetAll();
        PlayLayer::onExit();
    }
};

$on_mod(Loaded) {
    log::info("SpamRegulator experimental input cadence hook loaded (GD 2.2091 bindings).");
}
