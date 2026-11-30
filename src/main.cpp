#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <vector>

using namespace geode::prelude;

namespace ib {

struct Entry {
    int stepsLeft;
    int button;
    bool player1;
};

struct State {
    std::vector<Entry> queue;
    bool reentry = false;

    // settings cache (refreshed on load and on change)
    bool enabled = true;
    int bufferSteps = 3;
    bool onlyPractice = false;
    bool bufferP2 = true;
    bool jumpOnly = false;
    bool clearOnDeath = true;

    void refresh() {
        auto m = Mod::get();
        enabled       = m->getSettingValue<bool>("enabled");
        bufferSteps   = static_cast<int>(m->getSettingValue<int64_t>("buffer-steps"));
        onlyPractice  = m->getSettingValue<bool>("only-practice");
        bufferP2      = m->getSettingValue<bool>("player-2");
        jumpOnly      = m->getSettingValue<bool>("jump-only");
        clearOnDeath  = m->getSettingValue<bool>("clear-on-death");
    }

    bool shouldBuffer(GJBaseGameLayer* gl, int button, bool p1) const {
        if (!enabled) return false;
        if (bufferSteps <= 0) return false;
        if (!p1 && !bufferP2) return false;
        // button 1 = jump, 2 = left, 3 = right in GD 2.2
        if (jumpOnly && button != 1) return false;
        if (onlyPractice) {
            auto pl = typeinfo_cast<PlayLayer*>(gl);
            if (!pl || !pl->m_isPracticeMode) return false;
        }
        return true;
    }

    void clear() { queue.clear(); }
};

inline State& S() {
    static State s;
    return s;
}

} // namespace ib

class $modify(IBGameLayer, GJBaseGameLayer) {
    void handleButton(bool push, int button, bool p1) {
        GJBaseGameLayer::handleButton(push, button, p1);

        auto& s = ib::S();
        if (s.reentry) return;

        // Release immediately cancels any pending re-emissions of that button.
        // Without this the original mod keeps re-firing after you release,
        // which produces phantom jumps on cube and misread swings.
        if (!push) {
            s.queue.erase(std::remove_if(s.queue.begin(), s.queue.end(),
                [&](const ib::Entry& e) {
                    return e.button == button && e.player1 == p1;
                }),
                s.queue.end());
            return;
        }

        if (!s.shouldBuffer(this, button, p1)) return;

        // Cap queue length to prevent runaway on button spam.
        if (s.queue.size() < 64) {
            s.queue.push_back({s.bufferSteps, button, p1});
        }
    }

    void update(float dt) {
        GJBaseGameLayer::update(dt);

        auto& s = ib::S();
        if (s.queue.empty()) return;

        s.reentry = true;
        for (auto it = s.queue.begin(); it != s.queue.end();) {
            if (--it->stepsLeft <= 0) {
                it = s.queue.erase(it);
            } else {
                // Re-emit a fresh press edge: release then press.
                // Orb/pad/ring triggers consume press edges, not held state,
                // so this is what gives the "early click still works" effect.
                GJBaseGameLayer::handleButton(false, it->button, it->player1);
                GJBaseGameLayer::handleButton(true, it->button, it->player1);
                ++it;
            }
        }
        s.reentry = false;
    }

    void resetLevel() {
        GJBaseGameLayer::resetLevel();
        ib::S().clear();
    }
};

class $modify(IBPlayLayer, PlayLayer) {
    bool init(GJGameLevel* lvl, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(lvl, useReplay, dontCreateObjects)) return false;
        ib::S().refresh();
        ib::S().clear();
        return true;
    }

    void destroyPlayer(PlayerObject* p, GameObject* obj) {
        PlayLayer::destroyPlayer(p, obj);
        if (ib::S().clearOnDeath) ib::S().clear();
    }

    void resetLevelFromStart() {
        PlayLayer::resetLevelFromStart();
        ib::S().clear();
    }
};

$on_mod(Loaded) {
    ib::S().refresh();

    // Live settings refresh — menu changes apply on the next frame.
    listenForSettingChanges<bool>("enabled",        [](bool) { ib::S().refresh(); });
    listenForSettingChanges<int64_t>("buffer-steps",[](int64_t) { ib::S().refresh(); });
    listenForSettingChanges<bool>("only-practice",  [](bool) { ib::S().refresh(); });
    listenForSettingChanges<bool>("player-2",       [](bool) { ib::S().refresh(); });
    listenForSettingChanges<bool>("jump-only",      [](bool) { ib::S().refresh(); });
    listenForSettingChanges<bool>("clear-on-death", [](bool) { ib::S().refresh(); });

    log::info("Input Buffer loaded. Buffer = {} frames.", ib::S().bufferSteps);
}
