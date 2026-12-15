#pragma once

#include <algorithm>
#include <cstdint>
#include "BoundedValue.h"
#include "Energy.h"
#include "Enums.h"

class Castle {
private:
    BoundedValue<int> hp_{ 1000, 1000 };
    PlayerSide owner_{ PlayerSide::Player };

public:
    explicit Castle(PlayerSide owner, int maxHp = 1000) noexcept
        : hp_(maxHp, maxHp), owner_(owner) {
    }

    [[nodiscard]] int getCurrentHp() const noexcept { return hp_.getCurrent(); }
    [[nodiscard]] int getMaxHp() const noexcept { return hp_.getMax(); }
    [[nodiscard]] PlayerSide getOwner() const noexcept { return owner_; }
    [[nodiscard]] bool isDestroyed() const noexcept { return hp_.isEmpty(); }

    void takeDamage(int amount) noexcept {
        if (amount > 0) {
            hp_.resetTo(hp_.getCurrent() - amount);
        }
    }

    void reset() noexcept {
        hp_.resetToMax();
    }
};

class Board {
private:
    double laneLength_{ 1000.0 };
    Castle playerCastle_;
    Castle computerCastle_;
    Energy playerEnergy_{ 6.0, 10.0, 2.0 };

public:
    explicit Board(double laneLength = 1000.0, int castleHp = 1000) noexcept;

    [[nodiscard]] double getLaneLength() const noexcept;
    [[nodiscard]] double getPlayerSpawnX() const noexcept;
    [[nodiscard]] double getComputerSpawnX() const noexcept;

    [[nodiscard]] const Castle& getPlayerCastle() const noexcept;
    [[nodiscard]] const Castle& getComputerCastle() const noexcept;
    [[nodiscard]] Castle& getPlayerCastle() noexcept;
    [[nodiscard]] Castle& getComputerCastle() noexcept;

    // Metode pentru energie
    [[nodiscard]] double getPlayerEnergy() const noexcept;
    [[nodiscard]] double getMaxEnergy() const noexcept;
    [[nodiscard]] bool canAffordEnergy(int cost) const noexcept;
    bool spendPlayerEnergy(int cost) noexcept;
    void updateEnergy(double deltaTime) noexcept;

    [[nodiscard]] bool isGameOver() const noexcept;
    [[nodiscard]] bool isPlayerWinner() const noexcept;
    [[nodiscard]] bool isComputerWinner() const noexcept;

    void reset() noexcept;
};