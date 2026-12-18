#include "game.h"

namespace {
constexpr uint32_t debounceMs = 25;
constexpr uint32_t startHoldMs = 2000;
constexpr uint32_t alarmMs = 3000;
constexpr uint32_t ledHalfPeriodMs = 100;
constexpr uint32_t tickMs = 10;
constexpr float dt = tickMs / 1000.0f;
constexpr float gravity = 1400;
constexpr float jumpSpeed = 510;
// The drawn dinosaur spans x=84..154. Its body and feet use a forgiving hitbox.
constexpr float dinoLeft = 101;
constexpr float dinoRight = 145;
constexpr float rockWidth = 36;
constexpr uint8_t heights[] = {32, 40, 28, 38, 34};
constexpr uint16_t nextPositions[] = {810, 905, 828, 864, 935};
}

void Game::update(uint32_t now, bool buttonDown) {
    if (buttonDown != rawDown_) {
        rawDown_ = buttonDown;
        rawChangedAt_ = now;
    }
    if (stableDown_ != rawDown_ && now - rawChangedAt_ >= debounceMs) {
        stableDown_ = rawDown_;
        startArmed_ = stableDown_ && scene_.phase == Phase::Ready;
        if (stableDown_) {
            pressedAt_ = rawChangedAt_;
            if (scene_.phase == Phase::Running && scene_.lift == 0) {
                scene_.velocityY = jumpSpeed;
            }
        }
    }

    if (scene_.phase == Phase::Ready) {
        if (startArmed_ && rawDown_ && now - pressedAt_ >= startHoldMs) {
            scene_ = Scene{};
            scene_.phase = Phase::Running;
            tickAt_ = now;
            startArmed_ = false;
            passedRock_ = false;
        }
    } else if (scene_.phase == Phase::Finished) {
        if (now - crashedAt_ >= alarmMs) {
            const uint32_t lastScore = scene_.score;
            scene_ = Scene{};
            scene_.score = lastScore;
        }
    } else {
        while (now - tickAt_ >= tickMs && scene_.phase == Phase::Running) {
            tickAt_ += tickMs;
            step(now);
        }
    }
}

void Game::step(uint32_t now) {
    if (scene_.lift > 0 || scene_.velocityY > 0) {
        scene_.lift += scene_.velocityY * dt - 0.5f * gravity * dt * dt;
        scene_.velocityY -= gravity * dt;
        if (scene_.lift <= 0) {
            scene_.lift = 0;
            scene_.velocityY = 0;
        }
    }
    scene_.rockX -= scene_.speed * dt;
    scene_.distance += scene_.speed * dt;

    const float rockLeft = scene_.rockX + 4;
    const float rockRight = scene_.rockX + rockWidth - 4;
    if (rockLeft < dinoRight && rockRight > dinoLeft && scene_.lift < scene_.rockHeight - 3) {
        scene_.phase = Phase::Finished;
        crashedAt_ = now;
        return;
    }
    if (!passedRock_ && rockRight <= dinoLeft) {
        passedRock_ = true;
        ++scene_.score;
    }
    if (scene_.rockX + rockWidth < 0) {
        const auto index = scene_.score % (sizeof(heights) / sizeof(heights[0]));
        scene_.rockX = nextPositions[index];
        scene_.rockHeight = heights[index];
        if (scene_.speed < 375) {
            scene_.speed += 6;
        }
        passedRock_ = false;
    }
}

bool Game::ledOn(uint32_t now) const {
    const uint32_t elapsed = now - crashedAt_;
    return scene_.phase == Phase::Finished && elapsed < alarmMs &&
           (elapsed / ledHalfPeriodMs) % 2 == 0;
}
