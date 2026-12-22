#include "Game.h"
#include <cmath>
#include <algorithm>

import Core.GameConfig;
import Core.MatchLogger;

// Minimum gap kept between two allies on the same lane (about one sprite width)
constexpr double kAllySpacing = 65.0;

// Small safety margin so units stop just inside their attack range
constexpr double kRangeTolerance = 0.5;

// Archers and mages attack from a distance
static bool isRanged(const Unit& unit) {
	return unit.getType() == UnitType::Arcas || unit.getType() == UnitType::Mag;
}

Game::Game(double laneLength, int castleHp) noexcept
	: board_(laneLength, castleHp) {}

void Game::update(double deltaTime) {
	if (!isRunning_ || board_.isGameOver()) {
		return;
	}

	matchDuration_ += deltaTime;
	board_.updateEnergy(deltaTime);

	for (const auto& unit : units_) {
		if (!unit || !unit->isAlive()) {
			continue;
		}

		unit->updateCooldown(deltaTime);

		Unit* targetEnemy = nullptr;
		double minDistance = unit->getRange() + 1.0;

		// Distance to the closest enemy in front, regardless of range.
		// Used below so the unit can't "jump over" an enemy in a single frame.
		double nearestEnemyAhead = board_.getLaneLength();

		// Distance to the closest ally in front that this unit should not walk through.
		// Used below so allies queue one behind another instead of piling up.
		double nearestAllyAhead = board_.getLaneLength();

		for (const auto& other : units_) {
			if (!other || !other->isAlive()) {
				continue;
			}
			if (unit.get() == other.get() || unit->getLane() != other->getLane()) {
				continue;
			}

			double distance = other->getPositionX() - unit->getPositionX();
			bool isInFront = (unit->getOwner() == PlayerSide::Player)
				? (distance >= 0.0)
				: (distance <= 0.0);

			if (unit->getOwner() == other->getOwner()) {
				// Ally: only ranged units (archers and mages) queue, and only behind
				// melee allies, so they stay behind the front line.
				// They don't queue behind other ranged units: each one stops at its own
				// range and attacks (otherwise the ones in the back would be out of range).
				// Melee units never queue: they all walk up to the enemy and fight together.
				bool mustQueue = isRanged(*unit) && !isRanged(*other);
				if (mustQueue && distance != 0.0 && isInFront && std::abs(distance) < nearestAllyAhead) {
					nearestAllyAhead = std::abs(distance);
				}
				continue;
			}

			double absDistance = std::abs(distance);
			if (isInFront && absDistance < nearestEnemyAhead) {
				nearestEnemyAhead = absDistance;
			}
			if (isInFront && absDistance <= unit->getRange() && absDistance < minDistance) {
				minDistance = absDistance;
				targetEnemy = other.get();
			}
		}

		if (targetEnemy != nullptr) {
			if (unit->canAttack()) {
				targetEnemy->takeDamage(unit->calculateAttackDamage());
				unit->resetAttackTimer();
			}
			continue;
		}

		double enemyCastleX = (unit->getOwner() == PlayerSide::Player)
			? board_.getComputerSpawnX()
			: board_.getPlayerSpawnX();

		double distanceToCastle = std::abs(enemyCastleX - unit->getPositionX());

		if (distanceToCastle <= unit->getRange()) {
			if (unit->canAttack()) {
				Castle& targetCastle = (unit->getOwner() == PlayerSide::Player)
					? board_.getComputerCastle()
					: board_.getPlayerCastle();

				targetCastle.takeDamage(unit->calculateAttackDamage());
				unit->resetAttackTimer();
			}
			continue;
		}

		// How far the unit may move this frame:
		// it stops just inside attack range from the enemy in front, never past it,
		// and keeps a gap behind the ally in front.
		// Why "just inside" (kRangeTolerance)? Floating-point math is not exact:
		// stopping at exactly "range" could leave the unit at range + 0.0000001,
		// too far to attack and too close to move, so it would freeze.
		double stopDistance = unit->getRange() - kRangeTolerance;
		double maxStep = std::max(0.0, nearestEnemyAhead - stopDistance);
		double maxStepAlly = std::max(0.0, nearestAllyAhead - kAllySpacing);
		maxStep = std::min(maxStep, maxStepAlly);
		double normalStep = unit->getSpeed() * deltaTime;

		if (normalStep > maxStep) {
			unit->move(maxStep / unit->getSpeed());
		}
		else {
			unit->move(deltaTime);
		}
	}

	std::erase_if(units_, [](const std::unique_ptr<Unit>& unit) {
		return !unit || !unit->isAlive();
		});

	if (board_.isGameOver()) {
		isRunning_ = false;
		if (!resultSaved_) {
			saveMatchResult();
		}
	}
}

bool Game::canPlaceUnit(int cost) const noexcept {
	return isRunning_ && board_.canAffordEnergy(cost);
}

bool Game::spawnUnit(UnitType type, PlayerSide side, Lane lane) {
	return spawnUnit(type, side, lane, UnitStats::getDefaultsFor(type));
}

bool Game::spawnUnit(UnitType type, PlayerSide side, Lane lane, const UnitStats& stats) {
	if (side == PlayerSide::Player) {
		if (!isRunning_ || !board_.spendPlayerEnergy(stats.cost)) {
			return false;
		}
		playerUnitsSpawned_++;
	}

	const double startX = (side == PlayerSide::Player)
		? board_.getPlayerSpawnX()
		: board_.getComputerSpawnX();

	const int laneIndex = static_cast<int>(lane);

	switch (type) {
	case UnitType::Soldat:
		units_.push_back(std::make_unique<Soldat>(side, laneIndex, startX, stats));
		break;
	case UnitType::Tanc:
		units_.push_back(std::make_unique<Tanc>(side, laneIndex, startX, stats));
		break;
	case UnitType::Arcas:
		units_.push_back(std::make_unique<Arcas>(side, laneIndex, startX, stats));
		break;
	case UnitType::Cercetas:
		units_.push_back(std::make_unique<Cercetas>(side, laneIndex, startX, stats));
		break;
	case UnitType::Mag:
		units_.push_back(std::make_unique<Mag>(side, laneIndex, startX, stats));
		break;
	}

	return true;
}

double Game::getPlayerEnergy() const noexcept {
	return board_.getPlayerEnergy();
}

double Game::getMaxEnergy() const noexcept {
	return board_.getMaxEnergy();
}

const Board& Game::getBoard() const noexcept {
	return board_;
}

const std::vector<std::unique_ptr<Unit>>& Game::getUnits() const noexcept {
	return units_;
}

bool Game::isGameOver() const noexcept {
	return board_.isGameOver();
}

void Game::restart() noexcept {
	units_.clear();
	matchDuration_ = 0.0;
	playerUnitsSpawned_ = 0;
	resultSaved_ = false;
	board_.reset();
	isRunning_ = true;
}

std::string Game::getWinnerText() const {
	if (board_.isPlayerWinner()) {
		return "VICTORIE!";
	}
	if (board_.isComputerWinner()) {
		return "INFRANGERE!";
	}
	if (board_.isGameOver()) {
		return "REMIZA!";
	}
	return "IN DESFASURARE";
}

void Game::saveMatchResult() {
	const bool saved = MatchLogger::saveMatch({
		getWinnerText(),
		matchDuration_,
		playerUnitsSpawned_,
		board_.getPlayerCastle().getCurrentHp(),
		board_.getComputerCastle().getCurrentHp()
		}, GameConfig::kHistoryFile);

	if (saved) {
		resultSaved_ = true;
	}
}