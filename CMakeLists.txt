cmake_minimum_required(VERSION 3.24)
project(Gatebound)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Default Qt installation path for local builds (can be overridden via -DCMAKE_PREFIX_PATH=...)
if (NOT DEFINED CMAKE_PREFIX_PATH OR CMAKE_PREFIX_PATH STREQUAL "")
    set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/mingw_64")
endif ()

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(Gatebound
        src/main.cpp

        # Core - Battle
        src/core/battle/BattleManager.cpp
        src/core/battle/BattleManager.h

        # Core - Config
        src/core/config/GameConfig.cpp
        src/core/config/GameConfig.h

        # Core - Cards
        src/core/cards/Card.h
        src/core/cards/Deck.cpp
        src/core/cards/Deck.h

        # Core - Ships (Base)
        src/core/ships/Ship.cpp
        src/core/ships/Ship.h

        # Core - Ships (Player)
        src/core/ships/player/Katana.cpp
        src/core/ships/player/Katana.h
        src/core/ships/player/Syn.cpp
        src/core/ships/player/Syn.h
        src/core/ships/player/Asgard.cpp
        src/core/ships/player/Asgard.h

        # Core - Ships (Enemies)
        src/core/ships/enemies/EnemyShip.cpp
        src/core/ships/enemies/EnemyShip.h
        src/core/ships/enemies/XenonP.cpp
        src/core/ships/enemies/XenonP.h
        src/core/ships/enemies/XenonK.cpp
        src/core/ships/enemies/XenonK.h
        src/core/ships/enemies/XenonI.cpp
        src/core/ships/enemies/XenonI.h

        # UI - Main Window
        src/ui/mainwindow.cpp
        src/ui/mainwindow.h
        src/ui/mainwindow.ui

        # UI - Screens
        src/ui/screens/shipselectwidget.cpp
        src/ui/screens/shipselectwidget.h
        src/ui/screens/shipselectwidget.ui
        src/ui/screens/battlewidget.cpp
        src/ui/screens/battlewidget.h
        src/ui/screens/scoreboardwidget.cpp
        src/ui/screens/scoreboardwidget.h
        src/ui/screens/scoreboardwidget.ui

        # UI - Components
        src/ui/components/cardwidget.cpp
        src/ui/components/cardwidget.h

        # Assets (Pixel-Art Sprites, UI, cards.csv & config.ini)
        assets/resources.qrc
)

target_include_directories(Gatebound PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(Gatebound
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

if (WIN32)
    set_target_properties(Gatebound PROPERTIES
            WIN32_EXECUTABLE $<$<CONFIG:Release>:TRUE>
            RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/dist"
    )
endif ()

if (WIN32 AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(DEBUG_SUFFIX)
    if (MSVC AND CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
    endif ()
    set(QT_INSTALL_PATH "${CMAKE_PREFIX_PATH}")
    if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
        set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
            set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        endif ()
    endif ()

    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${QT_INSTALL_PATH}/bin")

    if (WINDEPLOYQT_EXECUTABLE AND CMAKE_BUILD_TYPE MATCHES "Release")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                --release
                --no-translations
                --no-system-d3d-compiler
                --no-opengl-sw
                --no-compiler-runtime
                "$<TARGET_FILE:${PROJECT_NAME}>"
                COMMENT "Deploying Qt runtime for standalone Release build..."
        )
        if (MINGW)
            get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
            foreach (MINGW_DLL libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll)
                if (EXISTS "${MINGW_BIN_DIR}/${MINGW_DLL}")
                    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                            "${MINGW_BIN_DIR}/${MINGW_DLL}"
                            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
                    )
                endif ()
            endforeach ()
        endif ()
    else ()
        if (EXISTS "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll")
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E make_directory
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/")
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll"
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/")
        endif ()
        foreach (QT_LIB Core Gui Widgets)
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${QT_INSTALL_PATH}/bin/Qt6${QT_LIB}${DEBUG_SUFFIX}.dll"
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
        endforeach (QT_LIB)
    endif ()
endif ()
