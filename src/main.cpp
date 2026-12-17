#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <cmath>
#include "Search.hpp"

using namespace geode::prelude;

namespace {

constexpr float TICK = 1.f / 240.f;

enum class Mode { Idle, Searching, Playing };

struct Bot {
    Mode mode = Mode::Idle;
    pf::Search search;
    std::vector<int> toggles;
    size_t next = 0;
    int tick = 0;
    int stride = 4;
    int attempts = 0;
    float best = 0.f;
    float accumulator = 0.f;
    bool held = false;
    bool dead = false;
    bool needsReset = false;
    bool injecting = false;

    static Bot& get() {
        static Bot instance;
        return instance;
    }

    bool active() const { return mode != Mode::Idle; }

    void stop() {
        mode = Mode::Idle;
        dead = needsReset = false;
        if (auto pl = PlayLayer::get()) pl->removeChildByID("hud"_spr);
