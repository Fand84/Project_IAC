module;
#include <fstream>
#include <iomanip>
#include <string>
#include <string_view>

export module Core.MatchLogger;

export struct MatchRecord {
    std::string result;
    double durationSeconds{ 0.0 };
    int unitsPlaced{ 0 };
    int playerCastleHp{ 0 };
    int enemyCastleHp{ 0 };
};

export class MatchLogger {
public:
    static bool saveMatch(const MatchRecord& record, std::string_view filePath) {
        std::ofstream out(std::string(filePath), std::ios::app);
        if (!out.is_open()) {
            return false;
        }

        out << "Rezultat: " << record.result
            << " | Durata: " << std::fixed << std::setprecision(1) << record.durationSeconds << "s"
            << " | Unitati plasate: " << record.unitsPlaced
            << " | HP Rosu: " << record.playerCastleHp
            << " | HP Albastru: " << record.enemyCastleHp << '\n';
        return true;
    }
};