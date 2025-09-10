#pragma once

#include <cstdint>

namespace ModernTUI::Core {

// Turbo Vision Box Drawing Characters (using Unicode/CP437 equivalents)
namespace BoxChars {
    // ASCII fallback box drawing characters for compatibility
    constexpr char SINGLE_TOP_LEFT = '+';
    constexpr char SINGLE_TOP_RIGHT = '+';
    constexpr char SINGLE_BOTTOM_LEFT = '+';
    constexpr char SINGLE_BOTTOM_RIGHT = '+';
    constexpr char SINGLE_HORIZONTAL = '-';
    constexpr char SINGLE_VERTICAL = '|';
    constexpr char SINGLE_CROSS = '+';
    constexpr char SINGLE_T_DOWN = '+';
    constexpr char SINGLE_T_UP = '+';
    constexpr char SINGLE_T_RIGHT = '+';
    constexpr char SINGLE_T_LEFT = '+';
    
    // Double line box drawing (same as single for ASCII)
    constexpr char DOUBLE_TOP_LEFT = '+';
    constexpr char DOUBLE_TOP_RIGHT = '+';
    constexpr char DOUBLE_BOTTOM_LEFT = '+';
    constexpr char DOUBLE_BOTTOM_RIGHT = '+';
    constexpr char DOUBLE_HORIZONTAL = '=';
    constexpr char DOUBLE_VERTICAL = '|';
    
    // Shadows and fills (using ASCII fallbacks)
    constexpr char SHADOW_LIGHT = '.';
    constexpr char SHADOW_MEDIUM = ':';
    constexpr char SHADOW_DARK = '#';
    constexpr char BLOCK_FULL = '#';
    
    // Button characters
    constexpr char BUTTON_LEFT = '[';
    constexpr char BUTTON_RIGHT = ']';
    constexpr char BUTTON_PRESSED_LEFT = '<';
    constexpr char BUTTON_PRESSED_RIGHT = '>';
    
    // Scroll bar characters (ASCII fallbacks)
    constexpr char SCROLL_TRACK = '.';
    constexpr char SCROLL_THUMB = '#';
    constexpr char SCROLL_UP = '^';
    constexpr char SCROLL_DOWN = 'v';
    constexpr char SCROLL_LEFT = '<';
    constexpr char SCROLL_RIGHT = '>';
    
    // Runtime access to ncurses ACS characters (to be used in functions)
    inline int getACSChar(char fallback, int acsChar) {
        return acsChar ? acsChar : fallback;
    }
}

// Turbo Vision Color Scheme
enum class TVColor : uint8_t {
    // Standard 16 colors
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    BROWN = 6,
    LIGHT_GRAY = 7,
    DARK_GRAY = 8,
    LIGHT_BLUE = 9,
    LIGHT_GREEN = 10,
    LIGHT_CYAN = 11,
    LIGHT_RED = 12,
    LIGHT_MAGENTA = 13,
    YELLOW = 14,
    WHITE = 15
};

// Turbo Vision Color Pairs
struct TVColorPair {
    TVColor foreground;
    TVColor background;
    
    constexpr TVColorPair(TVColor fg, TVColor bg) : foreground(fg), background(bg) {}
    
    constexpr uint8_t toAttribute() const {
        return static_cast<uint8_t>(foreground) | (static_cast<uint8_t>(background) << 4);
    }
};

// Standard Turbo Vision Color Schemes
namespace TVColors {
    // Desktop background
    constexpr TVColorPair DESKTOP{TVColor::LIGHT_GRAY, TVColor::CYAN};
    
    // Window colors
    constexpr TVColorPair WINDOW_FRAME{TVColor::BLACK, TVColor::LIGHT_GRAY};
    constexpr TVColorPair WINDOW_TITLE{TVColor::WHITE, TVColor::BLUE};
    constexpr TVColorPair WINDOW_TITLE_INACTIVE{TVColor::LIGHT_GRAY, TVColor::DARK_GRAY};
    constexpr TVColorPair WINDOW_INTERIOR{TVColor::BLACK, TVColor::LIGHT_GRAY};
    
    // Button colors
    constexpr TVColorPair BUTTON_NORMAL{TVColor::BLACK, TVColor::LIGHT_GRAY};
    constexpr TVColorPair BUTTON_FOCUSED{TVColor::WHITE, TVColor::GREEN};
    constexpr TVColorPair BUTTON_PRESSED{TVColor::BLACK, TVColor::DARK_GRAY};
    constexpr TVColorPair BUTTON_DISABLED{TVColor::DARK_GRAY, TVColor::LIGHT_GRAY};
    
    // Dialog colors
    constexpr TVColorPair DIALOG_FRAME{TVColor::BLACK, TVColor::LIGHT_GRAY};
    constexpr TVColorPair DIALOG_INTERIOR{TVColor::BLACK, TVColor::LIGHT_GRAY};
    constexpr TVColorPair DIALOG_TITLE{TVColor::BLACK, TVColor::LIGHT_GRAY};
    
    // Menu colors
    constexpr TVColorPair MENU_NORMAL{TVColor::BLACK, TVColor::LIGHT_GRAY};
    constexpr TVColorPair MENU_SELECTED{TVColor::WHITE, TVColor::BLUE};
    constexpr TVColorPair MENU_HOTKEY{TVColor::RED, TVColor::LIGHT_GRAY};
    constexpr TVColorPair MENU_DISABLED{TVColor::DARK_GRAY, TVColor::LIGHT_GRAY};
    
    // Input field colors
    constexpr TVColorPair INPUT_NORMAL{TVColor::BLACK, TVColor::WHITE};
    constexpr TVColorPair INPUT_FOCUSED{TVColor::BLACK, TVColor::LIGHT_CYAN};
    constexpr TVColorPair INPUT_SELECTED{TVColor::WHITE, TVColor::BLUE};
    
    // Shadow
    constexpr TVColorPair SHADOW{TVColor::DARK_GRAY, TVColor::BLACK};
    
    // Scroll bar
    constexpr TVColorPair SCROLLBAR_PAGE{TVColor::DARK_GRAY, TVColor::LIGHT_GRAY};
    constexpr TVColorPair SCROLLBAR_THUMB{TVColor::BLACK, TVColor::DARK_GRAY};
}

enum class BorderStyle {
    None,
    Single,
    Double,
    Thick
};

struct TVStyle {
    TVColorPair colors;
    BorderStyle border = BorderStyle::None;
    bool hasShadow = false;
    bool is3D = false;
    
    TVStyle(TVColorPair colorPair) : colors(colorPair) {}
    TVStyle(TVColor fg, TVColor bg) : colors(fg, bg) {}
};

}