#pragma once

#include <vector>
#include <memory>
#include <algorithm>
#include <string>

#include "Board.h"
#include "Unit.h"
#include "Enums.h"
#include "UnitStats.h"
#include <fstream>

class Game {
private:
    Board board_;
    std::vector<std::unique_ptr<Unit>> units_;

    double matchDuration_{ 0.0 };
    int playerUnitsSpawned_{ 0 };
    bool isRunning_{ true };
    bool resultSaved_{ false };

    void saveMatchResult();

public:
    explicit Game(double laneLength = 1000.0, int castleHp = 1000) noexcept;
    ~Game() = default;

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) noexcept = default;
    Game& operator=(Game&&) noexcept = default;

    void update(double deltaTime);

    [[nodiscard]] bool canPlaceUnit(int cost) const noexcept;
    [[nodiscard]] bool spawnUnit(UnitType type, PlayerSide side, Lane lane);
    [[nodiscard]] bool spawnUnit(UnitType type, PlayerSide side, Lane lane, const UnitStats& stats);

    template <typename Predicate>
    [[nodiscard]] int countUnitsIf(Predicate pred) const {
        return static_cast<int>(std::count_if(
            units_.begin(),
            units_.end(),
            [&pred](const std::unique_ptr<Unit>& unit) {
                return unit && unit->isAlive() && pred(*unit);
            }
        ));
    }

    [[nodiscard]] double getPlayerEnergy() const noexcept;
    [[nodiscard]] double getMaxEnergy() const noexcept;
    [[nodiscard]] Board& getBoard() noexcept { return board_; }
    [[nodiscard]] const Board& getBoard() const noexcept;
    [[nodiscard]] const std::vector<std::unique_ptr<Unit>>& getUnits() const noexcept;
    [[nodiscard]] bool isGameOver() const noexcept;
    [[nodiscard]] std::string getWinnerText() const;

    void restart() noexcept;

    [[nodiscard]] double getMatchDuration() const noexcept { return matchDuration_; }
    [[nodiscard]] int getPlayerUnitsSpawned() const noexcept { return playerUnitsSpawned_; }
};