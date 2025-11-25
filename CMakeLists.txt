cmake_minimum_required(VERSION 3.14)

project(BattleshipGame LANGUAGES CXX)

# Требуем C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BattleshipGame
    main.cpp

    # Базовые типы и исключения
    GameException.cpp
    NoAbilitiesException.cpp
    ShipPlacementException.cpp
    AttackOutOfBoundsException.cpp
    FileIOException.cpp

    # Корабли и поле
    Ship.cpp
    ShipManager.cpp
    GameField.cpp

    # Состояние игры
    GameState.cpp

    # Способности
    DoubleDamageAbility.cpp
    ScannerAbility.cpp
    BombardmentAbility.cpp
    AbilityManager.cpp

    # Игра
    Game.cpp
)

# Можно добавить предупреждения (по желанию)
if (MSVC)
    target_compile_options(BattleshipGame PRIVATE /W4 /permissive-)
else()
    target_compile_options(BattleshipGame PRIVATE -Wall -Wextra -pedantic)
endif()
