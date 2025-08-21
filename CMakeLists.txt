cmake_minimum_required(VERSION 3.10)

project(wieza)

find_package(SFML COMPONENTS Network Graphics Window Audio System CONFIG REQUIRED)

set(PROJECT_SOURCES
    "src/baza.cpp"
    "src/dialogue.cpp"
    "src/enemies.cpp"
    "src/event5_fight.cpp"
    "src/event10_fight.cpp"
    "src/events.cpp"
    "src/item_generation.cpp"
    "src/main_menu.cpp"
    "src/music.cpp"
    "src/polowanie.cpp"
    "src/pots.cpp"
    "src/sandbox.cpp"
    "src/shop.cpp"
    "src/start_menu.cpp"
    "src/status.cpp"
    "src/title.cpp"
    "src/utils.cpp"
    "src/workshop.cpp"
)

add_executable(wieza ${PROJECT_SOURCES} "src/main.cpp" Resource.rc)

target_link_libraries(wieza PRIVATE
 SFML::Graphics
    SFML::Window
    SFML::Audio
    SFML::System
    SFML::Network
)