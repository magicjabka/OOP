#include "Game.h"

#include <fstream>
#include <iostream>
#include <limits>

#include "AttackOutOfBoundsException.h"
#include "FileIOException.h"
#include "GameException.h"
#include "ShipPlacementException.h"

// Статические константы
const int Game::kFieldWidth = 10;
const int Game::kFieldHeight = 10;
const std::vector<int> Game::kDefaultShipLengths = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
const char* Game::kDefaultSaveFileName = "savegame.txt";

Game::Game()
    : _playerShips(),
      _enemyShips(),
      _playerField(kFieldWidth, kFieldHeight),
      _enemyField(kFieldWidth, kFieldHeight),
      _abilityManager(),
      _rng(std::random_device{}()),
      _isPlayerTurn(true),
      _isNextPlayerAttackDoubleDamage(false),
      _currentRound(1) {
    _playerShips.Reset(kDefaultShipLengths);
    _enemyShips.Reset(kDefaultShipLengths);
}

void Game::Run() {
    bool exitRequested = false;

    // При запуске — новая игра с выбором: загрузить поле / расставить
    StartNewGame();

    while (!exitRequested) {
        // Проверка поражения
        if (_playerShips.AreAllShipsDestroyed()) {
            std::cout << "Вы проиграли. Начинаем новую игру." << std::endl;
            StartNewGame();
            continue;
        }

        // Проверка победы в раунде
        if (_enemyShips.AreAllShipsDestroyed()) {
            std::cout << "Вы выиграли раунд " << _currentRound << "!" << std::endl;
            StartNextRound();
            continue;
        }

        if (_isPlayerTurn) {
            PlayerTurn(exitRequested);
        } else {
            EnemyTurn();
        }
    }
}

// ========================
// Жизненный цикл игры
// ========================

void Game::StartNewGame() {
    std::cout << "=== Новая игра (поле 10x10) ===" << std::endl;

    _currentRound = 1;
    _isPlayerTurn = true;
    _isNextPlayerAttackDoubleDamage = false;
    _abilityManager.ResetToInitial();

    SetupPlayerFieldWithMenu();
}

void Game::StartNextRound() {
    ++_currentRound;
    _isPlayerTurn = true;
    _isNextPlayerAttackDoubleDamage = false;

    // Поле и способности игрока сохраняются,
    // обновляем только флот врага и его поле.
    _enemyShips.Reset(kDefaultShipLengths);
    _enemyField = GameField(kFieldWidth, kFieldHeight);
    PlaceFleetRandomly(_enemyField, _enemyShips);

    std::cout << "Начался новый раунд: " << _currentRound << std::endl;
}

// ========================
// Настройка поля и флота игрока
// ========================

void Game::SetupPlayerFieldWithMenu() {
    int menuChoice = 0;
    while (true) {
        std::cout << "1. Загрузить поле из файла\n"
                  << "2. Расставить корабли вручную\n";
        std::cin >> menuChoice;
        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (menuChoice == 1 || menuChoice == 2) {
            break;
        }
        std::cout << "Некорректный выбор. Попробуйте ещё раз.\n";
    }

    // Поле всегда 10x10
    _playerField = GameField(kFieldWidth, kFieldHeight);
    _enemyField = GameField(kFieldWidth, kFieldHeight);
    _playerShips.Reset(kDefaultShipLengths);
    _enemyShips.Reset(kDefaultShipLengths);

    bool placedOk = false;

    if (menuChoice == 1) {
        // Загрузка из файла, при ошибке — можно перейти к ручному размещению
        while (!placedOk) {
            placedOk = SetupPlayerFleetFromFile();
            if (!placedOk) {
                std::cout << "Не удалось загрузить поле. Попробовать снова? (y/n): ";
                char answer = 'n';
                std::cin >> answer;
                if (answer != 'y' && answer != 'Y') {
                    std::cout << "Переход к ручному размещению.\n";
                    SetupPlayerFleetFromConsole();
                    placedOk = true;
                }
            }
        }
    } else {
        SetupPlayerFleetFromConsole();
        placedOk = true;
    }

    // Флот врага всегда расставляем случайно
    PlaceFleetRandomly(_enemyField, _enemyShips);
}

bool Game::SetupPlayerFleetFromFile() {
    std::cout << "Введите имя файла с расстановкой кораблей (формат x y h/v): ";
    std::string filename;
    std::cin >> filename;

    std::ifstream file(filename);
    if (!file) {
        std::cout << "Не удалось открыть файл: " << filename << std::endl;
        return false;
    }

    _playerField = GameField(kFieldWidth, kFieldHeight);
    _playerShips.Reset(kDefaultShipLengths);

    for (std::size_t shipId = 0; shipId < kDefaultShipLengths.size(); ++shipId) {
        int x = 0;
        int y = 0;
        char dir = 'h';
        if (!(file >> x >> y >> dir)) {
            std::cout << "Недостаточно данных в файле для корабля #"
                      << (shipId + 1) << std::endl;
            return false;
        }

        Orientation orientation;
        if (dir == 'h' || dir == 'H') {
            orientation = Orientation::Horizontal;
        } else if (dir == 'v' || dir == 'V') {
            orientation = Orientation::Vertical;
        } else {
            std::cout << "Некорректное направление '" << dir << "' в файле." << std::endl;
            return false;
        }

        // Файл задаёт координаты 1..10, в программе они 0..9
        int gridX = x - 1;
        int gridY = y - 1;

        try {
            _playerField.PlaceShip(_playerShips, shipId, gridX, gridY, orientation);
        } catch (const ShipPlacementException& ex) {
            std::cout << "Ошибка размещения корабля #" << (shipId + 1)
                      << ": " << ex.what() << std::endl;
            return false;
        } catch (const GameException& ex) {
            std::cout << "Ошибка: " << ex.what() << std::endl;
            return false;
        }
    }

    std::cout << "Корабли успешно загружены из файла.\nВаше поле:\n";
    PrintPlayerPlacementField();
    return true;
}

void Game::SetupPlayerFleetFromConsole() {
    _playerField = GameField(kFieldWidth, kFieldHeight);
    _playerShips.Reset(kDefaultShipLengths);

    std::cout << "Пустое поле (10x10):\n";
    PrintPlayerPlacementField();

    for (std::size_t shipId = 0; shipId < kDefaultShipLengths.size(); ++shipId) {
        int length = kDefaultShipLengths[shipId];
        bool placed = false;

        while (!placed) {
            std::cout << "Разместите корабль длиной " << length
                      << " (формат: x y направление[h/v]): ";
            int x = 0;
            int y = 0;
            char dir = 'h';
            std::cin >> x >> y >> dir;

            if (!std::cin) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка ввода. Попробуйте снова.\n";
                continue;
            }

            Orientation orientation;
            if (dir == 'h' || dir == 'H') {
                orientation = Orientation::Horizontal;
            } else if (dir == 'v' || dir == 'V') {
                orientation = Orientation::Vertical;
            } else {
                std::cout << "Некорректное направление. Используйте 'h' или 'v'.\n";
                continue;
            }

            int gridX = x - 1;
            int gridY = y - 1;

            try {
                _playerField.PlaceShip(_playerShips, shipId, gridX, gridY, orientation);
                std::cout << "Корабль размещён успешно.\n";
                PrintPlayerPlacementField();
                placed = true;
            } catch (const ShipPlacementException& ex) {
                std::cout << "Невозможно разместить корабль: " << ex.what() << '\n';
            } catch (const GameException& ex) {
                std::cout << "Ошибка: " << ex.what() << '\n';
            }
        }
    }

    std::cout << "Все корабли размещены. Ваше поле:\n";
    PrintPlayerPlacementField();
}

// ========================
// Отображение полей
// ========================

void Game::PrintPlayerPlacementField() const {
    const int height = _playerField.GetHeight();
    const int width = _playerField.GetWidth();

    std::vector<GameField::Cell> cells;
    _playerField.ExportCells(cells);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const auto& cell = cells[static_cast<std::size_t>(y * width + x)];

            if (cell.shipIndex < 0) {
                // Пустая клетка
                std::cout << '#';
            } else {
                // Есть сегмент корабля – смотрим его состояние
                const Ship& ship = _playerShips.GetShip(
                    static_cast<std::size_t>(cell.shipIndex));
                SegmentState state = ship.GetSegmentState(cell.segmentIndex);

                char symbol = '@';
                if (state == SegmentState::Intact) {
                    symbol = '@';
                } else if (state == SegmentState::Damaged) {
                    symbol = '*';
                } else { // SegmentState::Destroyed
                    symbol = '=';
                }

                std::cout << symbol;
            }
        }
        std::cout << '\n';
    }
}

void Game::PrintEnemyBattleField() const {
    const int height = _enemyField.GetHeight();
    const int width = _enemyField.GetWidth();

    std::vector<GameField::Cell> cells;
    _enemyField.ExportCells(cells);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const auto& cell = cells[static_cast<std::size_t>(y * width + x)];

            char symbol = '#';

            // Показываем только те корабельные клетки, по которым уже попадали
            if (cell.visibleStatus == CellStatus::Ship && cell.shipIndex >= 0) {
                const Ship& ship = _enemyShips.GetShip(
                    static_cast<std::size_t>(cell.shipIndex));
                SegmentState state = ship.GetSegmentState(cell.segmentIndex);

                if (state == SegmentState::Intact) {
                    symbol = '@';
                } else if (state == SegmentState::Damaged) {
                    symbol = '*';
                } else { // Destroyed
                    symbol = '=';
                }
            } else {
                // Unknown или Empty — отображаем как пустую воду
                symbol = '#';
            }

            std::cout << symbol;
        }
        std::cout << '\n';
    }
}

// ========================
// Расстановка флота врага
// ========================

void Game::PlaceFleetRandomly(GameField& field, ShipManager& manager) {
    std::uniform_int_distribution<int> orientationDist(0, 1);

    for (std::size_t shipId = 0; shipId < manager.GetShipCount(); ++shipId) {
        const Ship& ship = manager.GetShip(shipId);
        int length = ship.GetLength();
        bool placed = false;
        int attempts = 0;

        while (!placed) {
            Orientation orientation =
                orientationDist(_rng) == 0 ? Orientation::Horizontal
                                           : Orientation::Vertical;

            int maxX = field.GetWidth() -
                       (orientation == Orientation::Horizontal ? length : 1);
            int maxY = field.GetHeight() -
                       (orientation == Orientation::Vertical ? length : 1);
            if (maxX < 0 || maxY < 0) {
                throw GameException("Ship cannot be placed on field");
            }

            std::uniform_int_distribution<int> xDist(0, maxX);
            std::uniform_int_distribution<int> yDist(0, maxY);
            int x = xDist(_rng);
            int y = yDist(_rng);

            try {
                field.PlaceShip(manager, shipId, x, y, orientation);
                placed = true;
            } catch (const ShipPlacementException&) {
                ++attempts;
                if (attempts > 1000) {
                    throw GameException("Too many attempts to place ships randomly");
                }
            }
        }
    }
}

// ========================
// Методы для способностей
// ========================

void Game::EnableDoubleDamageForNextAttack() {
    _isNextPlayerAttackDoubleDamage = true;
    std::cout << "Double damage будет применён к следующей атаке!" << std::endl;
}

void Game::UseScanner() {
    int x = 0;
    int y = 0;
    std::cout << "Scanner: введите левый верхний угол области 2x2 (x y, 1..10): ";
    std::cin >> x >> y;

    int gridX = x - 1;
    int gridY = y - 1;

    bool found = _enemyField.HasShipInArea(gridX, gridY, 2, 2);
    std::cout << (found ? "Scanner: обнаружен сегмент корабля"
                        : "Scanner: кораблей нет")
              << std::endl;
}

void Game::ApplyRandomBombardment() {
    try {
        std::size_t shipId = _enemyShips.GetRandomAliveShipIndex(_rng);
        Ship& ship = _enemyShips.GetShip(shipId);
        int length = ship.GetLength();

        std::vector<int> aliveSegments;
        for (int i = 0; i < length; ++i) {
            if (ship.GetSegmentState(i) != SegmentState::Destroyed) {
                aliveSegments.push_back(i);
            }
        }
        if (aliveSegments.empty()) {
            return;
        }

        std::uniform_int_distribution<std::size_t> dist(0, aliveSegments.size() - 1);
        int segmentIndex = aliveSegments[dist(_rng)];

        _enemyShips.ApplyDamage(shipId, segmentIndex, 1);
        std::cout << "Bombardment: корабль противника получил урон!" << std::endl;
    } catch (const GameException&) {
    }
}

// ========================
// Сохранение / загрузка GameState
// ========================

void Game::SaveGame(const std::string& filename) {
    GameState state;
    BuildState(state);
    std::ofstream file(filename);
    if (!file) {
        throw FileIOException("Failed to open save file");
    }
    file << state;
}

void Game::LoadGame(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        throw FileIOException("Failed to open save file");
    }
    GameState state;
    file >> state;
    ApplyState(state);
}

void Game::BuildState(GameState& state) {
    std::vector<int> playerLengths;
    std::vector<std::vector<SegmentState>> playerSegments;
    ExtractShipData(_playerShips, playerLengths, playerSegments);

    std::vector<int> enemyLengths;
    std::vector<std::vector<SegmentState>> enemySegments;
    ExtractShipData(_enemyShips, enemyLengths, enemySegments);

    std::vector<GameField::Cell> playerCells;
    _playerField.ExportCells(playerCells);
    std::vector<GameField::Cell> enemyCells;
    _enemyField.ExportCells(enemyCells);

    std::vector<AbilityKind> abilityKinds;
    _abilityManager.ExportAbilityKinds(abilityKinds);

    state.SetMeta(_currentRound,
                  _isPlayerTurn,
                  _isNextPlayerAttackDoubleDamage,
                  _playerField.GetWidth(),
                  _playerField.GetHeight());
    state.SetPlayerShips(playerLengths, playerSegments);
    state.SetEnemyShips(enemyLengths, enemySegments);
    state.SetPlayerFieldCells(playerCells);
    state.SetEnemyFieldCells(enemyCells);
    state.SetAbilityKinds(abilityKinds);
}

void Game::ApplyState(const GameState& state) {
    _currentRound = state.GetRound();
    _isPlayerTurn = state.IsPlayerTurn();
    _isNextPlayerAttackDoubleDamage = state.IsNextAttackDoubleDamage();

    int width = state.GetFieldWidth();
    int height = state.GetFieldHeight();

    // Проверка, что сейв соответствует стандартному полю 10x10
    if (width != kFieldWidth || height != kFieldHeight) {
        throw GameException("Invalid field size in save file");
    }

    const auto& playerLengths = state.GetPlayerShipLengths();
    const auto& playerSegments = state.GetPlayerShipSegmentStates();
    const auto& enemyLengths = state.GetEnemyShipLengths();
    const auto& enemySegments = state.GetEnemyShipSegmentStates();

    _playerShips.Reset(playerLengths);
    _playerShips.ApplySegmentStates(playerSegments);

    _enemyShips.Reset(enemyLengths);
    _enemyShips.ApplySegmentStates(enemySegments);

    _playerField.ImportCells(width, height, state.GetPlayerFieldCells());
    _enemyField.ImportCells(width, height, state.GetEnemyFieldCells());

    _abilityManager.ImportAbilityKinds(state.GetAbilityKinds());
}

void Game::ExtractShipData(const ShipManager& manager,
                           std::vector<int>& lengths,
                           std::vector<std::vector<SegmentState>>& segments) {
    lengths.clear();
    segments.clear();
    for (std::size_t shipId = 0; shipId < manager.GetShipCount(); ++shipId) {
        const Ship& ship = manager.GetShip(shipId);
        int length = ship.GetLength();
        lengths.push_back(length);
        std::vector<SegmentState> shipSegments;
        shipSegments.reserve(static_cast<std::size_t>(length));
        for (int i = 0; i < length; ++i) {
            shipSegments.push_back(ship.GetSegmentState(i));
        }
        segments.push_back(shipSegments);
    }
}

// ========================
// Игровой цикл
// ========================

void Game::PlayerTurn(bool& exitRequested) {
    std::cout << "--- Ход игрока (раунд " << _currentRound << ") ---" << std::endl;
    bool turnCompleted = false;
    while (!turnCompleted && !exitRequested) {
        std::cout << "Выберите действие:\n"
                  << "1 - Атака (можно применить способность)\n"
                  << "2 - Сохранить игру\n"
                  << "3 - Загрузить игру\n"
                  << "0 - Выход\n";
        int choice = 0;
        std::cin >> choice;
        if (!std::cin) {
            exitRequested = true;
            break;
        }
        switch (choice) {
            case 1: {
                char useAbility = 'n';
                if (_abilityManager.HasAbilities()) {
                    std::cout << "Использовать следующую способность? (y/n): ";
                    std::cin >> useAbility;
                    if (useAbility == 'y' || useAbility == 'Y') {
                        try {
                            _abilityManager.UseNextAbility(*this);
                        } catch (const GameException& ex) {
                            std::cout << "Ошибка способности: " << ex.what() << std::endl;
                        }
                    }
                }

                PlayerAttack();

                std::cout << "Ваше поле:\n";
                PrintPlayerPlacementField();
                std::cout << "Поле противника (известные клетки):\n";
                PrintEnemyBattleField();

                _isPlayerTurn = false;
                turnCompleted = true;
                break;
            }
            case 2:
                try {
                    SaveGame(kDefaultSaveFileName);
                    std::cout << "Игра сохранена." << std::endl;
                } catch (const GameException& ex) {
                    std::cout << "Ошибка сохранения: " << ex.what() << std::endl;
                }
                break;
            case 3:
                try {
                    LoadGame(kDefaultSaveFileName);
                    std::cout << "Игра загружена." << std::endl;
                    std::cout << "Ваше поле:\n";
                    PrintPlayerPlacementField();
                    std::cout << "Поле противника (известные клетки):\n";
                    PrintEnemyBattleField();
                } catch (const GameException& ex) {
                    std::cout << "Ошибка загрузки: " << ex.what() << std::endl;
                }
                break;
            case 0:
                exitRequested = true;
                turnCompleted = true;
                break;
            default:
                std::cout << "Неизвестный выбор, попробуйте снова." << std::endl;
                break;
        }
    }
}

void Game::EnemyTurn() {
    std::cout << "--- Ход врага ---" << std::endl;
    std::uniform_int_distribution<int> distX(0, _playerField.GetWidth() - 1);
    std::uniform_int_distribution<int> distY(0, _playerField.GetHeight() - 1);
    int x = distX(_rng);
    int y = distY(_rng);

    bool shipJustDestroyed = false;
    bool hit = false;
    try {
        hit = _playerField.AttackCell(_playerShips, x, y, 1, shipJustDestroyed);
    } catch (const AttackOutOfBoundsException&) {
    }

    std::cout << "Враг атакует (" << (x + 1) << ", " << (y + 1) << ") и "
              << (hit ? "попадает!" : "мимо.") << std::endl;

    std::cout << "Ваше поле:\n";
    PrintPlayerPlacementField();
    std::cout << "Поле противника (известные клетки):\n";
    PrintEnemyBattleField();

    _isPlayerTurn = true;
}

void Game::PlayerAttack() {
    int x = 0;
    int y = 0;
    std::cout << "Введите координаты атаки (x y, 1..10): ";
    std::cin >> x >> y;

    if (!std::cin) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода.\n";
        return;
    }

    int gridX = x - 1;
    int gridY = y - 1;

    if (gridX < 0 || gridX >= _enemyField.GetWidth() ||
        gridY < 0 || gridY >= _enemyField.GetHeight()) {
        std::cout << "Координаты вне поля.\n";
        return;
    }

    bool shipJustDestroyed = false;
    int damage = _isNextPlayerAttackDoubleDamage ? 2 : 1;

    bool hit = false;
    try {
        hit = _enemyField.AttackCell(_enemyShips, gridX, gridY, damage, shipJustDestroyed);
    } catch (const AttackOutOfBoundsException&) {
        std::cout << "Координаты вне поля.\n";
        return;
    }

    if (_isNextPlayerAttackDoubleDamage) {
        _isNextPlayerAttackDoubleDamage = false;
    }

    std::cout << (hit ? "Попадание!" : "Промах!") << std::endl;

    if (shipJustDestroyed) {
        std::cout << "Корабль противника уничтожен! Вы получаете случайную способность."
                  << std::endl;
        _abilityManager.AddRandomAbility();
    }
}