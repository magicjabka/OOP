#ifndef GAME_H
#define GAME_H

#include <random>
#include <string>
#include <vector>

#include "AbilityManager.h"
#include "GameField.h"
#include "GameState.h"
#include "ShipManager.h"
#include "Types.h"

class Game {
public:
    Game();

    void Run();

    // Методы, которые вызывают способности
    void EnableDoubleDamageForNextAttack();
    void UseScanner();
    void ApplyRandomBombardment();

    // Сохранение / загрузка игры (GameState)
    void SaveGame(const std::string& filename);
    void LoadGame(const std::string& filename);

    void PlayerAttack();

private:
    // Константы
    static const int kFieldWidth;
    static const int kFieldHeight;
    static const std::vector<int> kDefaultShipLengths;
    static const char* kDefaultSaveFileName;

    // Игровые сущности
    ShipManager _playerShips;
    ShipManager _enemyShips;
    GameField _playerField;
    GameField _enemyField;
    AbilityManager _abilityManager;
    std::mt19937 _rng;
    bool _isPlayerTurn;
    bool _isNextPlayerAttackDoubleDamage;
    int _currentRound;

    // Жизненный цикл игры
    void StartNewGame();   // новая игра (выбор: загрузить / расставить)
    void StartNextRound(); // новый раунд (поле и способности игрока сохраняются)

    // Настройка поля и флота игрока
    void SetupPlayerFieldWithMenu();
    bool SetupPlayerFleetFromFile();
    void SetupPlayerFleetFromConsole();

    // Отображение
    void PrintPlayerPlacementField() const;   // поле игрока
    void PrintEnemyBattleField() const;       // поле врага (известная часть)

    // Расстановка флота врага
    void PlaceFleetRandomly(GameField& field, ShipManager& manager);

    // Работа с GameState (сейв/лоад)
    void BuildState(GameState& state);
    void ApplyState(const GameState& state);
    void ExtractShipData(const ShipManager& manager,
                         std::vector<int>& lengths,
                         std::vector<std::vector<SegmentState>>& segments);

    // Игровой цикл
    void PlayerTurn(bool& exitRequested);
    void EnemyTurn();
};

#endif // GAME_H