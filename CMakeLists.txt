cmake_minimum_required(VERSION 3.16)

project(QuickForge VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(QT_QML_OUTPUT_DIRECTORY  ${CMAKE_BINARY_DIR})

find_package(Qt6 6.2 COMPONENTS Quick Gui QuickPrivate GuiPrivate ShaderTools REQUIRED)

qt_add_library(QuickForge STATIC)
qt_add_qml_module(QuickForge
    URI QuickForge
    VERSION 1.0
    QML_FILES RadiusEffectItemControls.qml
    SOURCES
        radiuseffectitem_p.h
        radiuseffectitem.cpp
        radiuseffectitem.h
        lameeffectitem_p.h
        lameeffectitem.cpp
        lameeffectitem.h
        lameimageitem.cpp
        lameimageitem.h
        lametexturematerial.cpp
        lametexturematerial.h
        lametexturenode.cpp
        lametexturenode.h
        radiusimageitem.cpp
        radiusimageitem.h
        radiustexturematerial.h
        radiustexturematerial.cpp
        radiustexturenode.h
        radiustexturenode.cpp
)

# Compile GLSL shaders to QSB format at build time.
# Resource paths: :/quickforge/shaders/<name>.qsb
qt_add_shaders(QuickForge "quickforge_shaders"
    BATCHABLE
    PREFIX "/quickforge"
    FILES
        shaders/radiustexture.vert
        shaders/radiusopaquetexture.frag
        shaders/radiustexture.frag
        shaders/lametexture.vert
        shaders/lametexture.frag
)

set_target_properties(QuickForge PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_compile_definitions(QuickForge
    PRIVATE $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:QT_QML_DEBUG>)
target_link_libraries(QuickForge PRIVATE
    Qt6::Quick
    Qt6::GuiPrivate
    Qt6::QuickPrivate
)

target_include_directories(QuickForge PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Example Project
qt_add_executable(ExampleProject example/example.cpp)
qt_add_qml_module(ExampleProject
    URI ExampleProjectApp
    VERSION 1.0
    QML_FILES example/example.qml
    example/NaviDelegate.qml
    example/NaviModel.qml
    example/NaviSectionDelegate.qml
    example/NaviView.qml
    example/Effects/RadiusEffect.qml
    example/Effects/RadiusImage.qml
    example/Effects/LameEffect.qml
    example/Effects/LameImage.qml
)
target_link_libraries(ExampleProject PRIVATE Qt6::Quick QuickForgeplugin)
target_compile_definitions(ExampleProject PRIVATE $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:QT_QML_DEBUG>)
