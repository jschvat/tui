#pragma once

#include <cstdint>

namespace ModernTUI::Core {

// Forward declarations
enum class TVColor : uint8_t;
struct TVColorPair;

enum class Color {
    Black = 0,
    Red = 1,
    Green = 2,
    Yellow = 3,
    Blue = 4,
    Magenta = 5,
    Cyan = 6,
    White = 7,
    BrightBlack = 8,
    BrightRed = 9,
    BrightGreen = 10,
    BrightYellow = 11,
    BrightBlue = 12,
    BrightMagenta = 13,
    BrightCyan = 14,
    BrightWhite = 15,
    Default = 16
};

struct Style {
    Color foreground = Color::Default;
    Color background = Color::Default;
    bool bold = false;
    bool italic = false;
    bool underline = false;
    bool reverse = false;
    
    // Convert old Color enum to TVColor - declaration only
    TVColor convertColor(Color color) const;
    
    // Implicit conversion to TVColorPair - declaration only
    operator TVColorPair() const;
};

}

// Include the full definitions after declaring our types
#include "tvision_style.h"

namespace ModernTUI::Core {

// Implementation of Style conversion methods
inline TVColor Style::convertColor(Color color) const {
    switch(color) {
        case Color::Black: return TVColor::BLACK;
        case Color::Red: return TVColor::RED;
        case Color::Green: return TVColor::GREEN;
        case Color::Yellow: return TVColor::YELLOW;
        case Color::Blue: return TVColor::BLUE;
        case Color::Magenta: return TVColor::MAGENTA;
        case Color::Cyan: return TVColor::CYAN;
        case Color::White: return TVColor::WHITE;
        case Color::BrightBlack: return TVColor::DARK_GRAY;
        case Color::BrightRed: return TVColor::LIGHT_RED;
        case Color::BrightGreen: return TVColor::LIGHT_GREEN;
        case Color::BrightYellow: return TVColor::YELLOW;
        case Color::BrightBlue: return TVColor::LIGHT_BLUE;
        case Color::BrightMagenta: return TVColor::LIGHT_MAGENTA;
        case Color::BrightCyan: return TVColor::LIGHT_CYAN;
        case Color::BrightWhite: return TVColor::WHITE;
        case Color::Default: 
        default: return TVColor::BLACK;
    }
}

inline Style::operator TVColorPair() const {
    // Handle default colors specially for Turbo Vision compatibility
    TVColor fg = (foreground == Color::Default) ? TVColor::BLACK : convertColor(foreground);
    TVColor bg = (background == Color::Default) ? TVColor::LIGHT_GRAY : convertColor(background);
    return TVColorPair(fg, bg);
}

}