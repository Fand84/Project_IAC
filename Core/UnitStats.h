#pragma once
#include "Enums.h"

struct UnitStats {
    int maxHp{ 100 };
    int damage{ 10 };
    double speed{ 80.0 };
    int cost{ 3 };
    double range{ 25.0 };
    double attackCooldown{ 1.0 };

    [[nodiscard]] static constexpr UnitStats getDefaultsFor(UnitType type) noexcept {
        switch (type) {
        case UnitType::Soldat:   return { 120, 15,  90.0, 3,  60.0, 1.0 };
        case UnitType::Tanc:     return { 260, 20,  50.0, 5,  60.0, 1.5 };
        case UnitType::Arcas:    return { 70, 18,  80.0, 3, 260.0, 1.2 };
        case UnitType::Cercetas: return { 60, 10, 140.0, 2,  55.0, 0.8 };
        case UnitType::Mag:      return { 80, 30,  70.0, 4, 220.0, 1.4 };
        }
        return {};
    }

    constexpr bool operator==(const UnitStats& other) const noexcept = default;
};