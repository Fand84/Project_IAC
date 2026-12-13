export module Core.GameConfig;

export namespace GameConfig {
    inline constexpr int kDefaultCastleHp = 1000;
    inline constexpr double kDefaultMaxEnergy = 10.0;
    inline constexpr double kEnergyRegenPerSecond = 1.0;
    inline constexpr double kBoardWidth = 800.0;
    inline constexpr const char* kHistoryFile = "match_history.txt";
}