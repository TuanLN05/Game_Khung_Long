#pragma once

#include <stdint.h>

enum class Phase { Ready, Running, Finished };

struct Scene {
    Phase phase = Phase::Ready;
    uint32_t score = 0;
    float lift = 0;           // Height of the dinosaur's feet above the ground, in pixels.
    float velocityY = 0;      // Positive is up.
    float rockX = 748;
    uint8_t rockHeight = 32;
    float speed = 255;        // Horizontal speed in pixels per second.
    float distance = 0;
};

class Game {
public:
    void update(uint32_t now, bool buttonDown);
    bool ledOn(uint32_t now) const;
    const Scene& scene() const { return scene_; }

private:
    void step(uint32_t now);
    Scene scene_;
    bool rawDown_ = false;
    bool stableDown_ = false;
    bool startArmed_ = false;
    bool passedRock_ = false;
    uint32_t rawChangedAt_ = 0;
    uint32_t pressedAt_ = 0;
    uint32_t tickAt_ = 0;
    uint32_t crashedAt_ = 0;
};
