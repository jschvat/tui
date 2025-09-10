#include "moderntui/core/terminal.h"
#include <cstring>
#include <algorithm>
#include <string>
#include <csignal>

namespace ModernTUI::Core {

static Terminal* g_terminal_instance = nullptr;

static void cleanup_handler(int sig) {
    if (g_terminal_instance) {
        g_terminal_instance->shutdown();
    }
    exit(sig);
}

Terminal::Terminal() {
    running_ = false;
    std::memset(colorPairMap_, -1, sizeof(colorPairMap_));
    g_terminal_instance = this;
}

Terminal::~Terminal() {
    shutdown();
    if (g_terminal_instance == this) {
        g_terminal_instance = nullptr;
    }
}

bool Terminal::initialize() {
    if (initialized_) return true;
    
    // Initialize ncurses
    initscr();
    
    // Check if terminal supports colors
    if (has_colors()) {
        hasColors_ = true;
        start_color();
        initializeColors();
        setupColorPairs();
    }
    
    // Configure ncurses
    cbreak();           // Disable line buffering
    noecho();           // Don't echo keys
    keypad(stdscr, TRUE); // Enable function keys
    nonl();             // Don't translate return key
    intrflush(stdscr, FALSE); // Don't flush on interrupt
    
    // Enable mouse reporting
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, nullptr);
    
    // Hide cursor initially
    curs_set(0);
    
    // Install signal handlers for clean exit
    signal(SIGINT, cleanup_handler);
    signal(SIGTERM, cleanup_handler);
    signal(SIGSEGV, cleanup_handler);
    
    initialized_ = true;
    return true;
}

void Terminal::shutdown() {
    if (!initialized_) return;
    
    stopEventLoop();
    
    // Disable mouse reporting before cleanup
    mousemask(0, nullptr);
    
    // Restore terminal
    echo();
    nocbreak();
    curs_set(1);
    endwin();
    
    initialized_ = false;
}

Size Terminal::getSize() {
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    return {cols, rows};
}

void Terminal::clear() {
    ::clear();
}

void Terminal::refresh() {
    ::refresh();
}

void Terminal::moveCursor(int x, int y) {
    move(y, x);
}

void Terminal::hideCursor() {
    curs_set(0);
}

void Terminal::showCursor() {
    curs_set(1);
}

Point Terminal::getCursor() {
    int y, x;
    getyx(stdscr, y, x);
    return {x, y};
}

void Terminal::setColor(TVColor fg, TVColor bg) {
    if (hasColors_) {
        int pair = getColorPair(fg, bg);
        if (pair >= 0) {
            attron(COLOR_PAIR(pair));
        }
    }
}

void Terminal::setColorPair(const TVColorPair& colorPair) {
    setColor(colorPair.foreground, colorPair.background);
}

void Terminal::setAttributes(int attrs) {
    attron(attrs);
}

void Terminal::resetAttributes() {
    attrset(A_NORMAL);
}

void Terminal::putChar(int x, int y, char ch) {
    mvaddch(y, x, ch);
}

void Terminal::putChar(int x, int y, char ch, const TVColorPair& colors) {
    if (hasColors_) {
        int pair = getColorPair(colors.foreground, colors.background);
        if (pair >= 0) {
            mvaddch(y, x, ch | COLOR_PAIR(pair));
        } else {
            mvaddch(y, x, ch);
        }
    } else {
        mvaddch(y, x, ch);
    }
}

void Terminal::putString(int x, int y, const std::string& text) {
    mvaddstr(y, x, text.c_str());
}

void Terminal::putString(int x, int y, const std::string& text, const TVColorPair& colors) {
    if (hasColors_) {
        int pair = getColorPair(colors.foreground, colors.background);
        if (pair >= 0) {
            attron(COLOR_PAIR(pair));
            mvaddstr(y, x, text.c_str());
            attroff(COLOR_PAIR(pair));
        } else {
            mvaddstr(y, x, text.c_str());
        }
    } else {
        mvaddstr(y, x, text.c_str());
    }
}

void Terminal::drawBox(int x, int y, int width, int height, BorderStyle style) {
    drawBoxWithColors(x, y, width, height, TVColors::WINDOW_FRAME, style);
}

void Terminal::drawBoxWithColors(int x, int y, int width, int height, const TVColorPair& colors, BorderStyle style) {
    if (width < 2 || height < 2) return;
    
    int pair = hasColors_ ? getColorPair(colors.foreground, colors.background) : 0;
    if (hasColors_ && pair >= 0) {
        attron(COLOR_PAIR(pair));
    }
    
    char corners[4], horizontal, vertical;
    
    switch (style) {
        case BorderStyle::Double:
            corners[0] = BoxChars::DOUBLE_TOP_LEFT;
            corners[1] = BoxChars::DOUBLE_TOP_RIGHT;
            corners[2] = BoxChars::DOUBLE_BOTTOM_LEFT;
            corners[3] = BoxChars::DOUBLE_BOTTOM_RIGHT;
            horizontal = BoxChars::DOUBLE_HORIZONTAL;
            vertical = BoxChars::DOUBLE_VERTICAL;
            break;
        case BorderStyle::Single:
        default:
            corners[0] = BoxChars::SINGLE_TOP_LEFT;
            corners[1] = BoxChars::SINGLE_TOP_RIGHT;
            corners[2] = BoxChars::SINGLE_BOTTOM_LEFT;
            corners[3] = BoxChars::SINGLE_BOTTOM_RIGHT;
            horizontal = BoxChars::SINGLE_HORIZONTAL;
            vertical = BoxChars::SINGLE_VERTICAL;
            break;
    }
    
    // Draw corners
    mvaddch(y, x, corners[0]);                           // Top-left
    mvaddch(y, x + width - 1, corners[1]);               // Top-right
    mvaddch(y + height - 1, x, corners[2]);              // Bottom-left
    mvaddch(y + height - 1, x + width - 1, corners[3]);  // Bottom-right
    
    // Draw horizontal lines
    for (int i = 1; i < width - 1; i++) {
        mvaddch(y, x + i, horizontal);                   // Top
        mvaddch(y + height - 1, x + i, horizontal);      // Bottom
    }
    
    // Draw vertical lines
    for (int i = 1; i < height - 1; i++) {
        mvaddch(y + i, x, vertical);                     // Left
        mvaddch(y + i, x + width - 1, vertical);         // Right
    }
    
    if (hasColors_ && pair >= 0) {
        attroff(COLOR_PAIR(pair));
    }
}

void Terminal::drawHorizontalLine(int x, int y, int length, BorderStyle style) {
    char ch = (style == BorderStyle::Double) ? BoxChars::DOUBLE_HORIZONTAL : BoxChars::SINGLE_HORIZONTAL;
    for (int i = 0; i < length; i++) {
        mvaddch(y, x + i, ch);
    }
}

void Terminal::drawVerticalLine(int x, int y, int length, BorderStyle style) {
    char ch = (style == BorderStyle::Double) ? BoxChars::DOUBLE_VERTICAL : BoxChars::SINGLE_VERTICAL;
    for (int i = 0; i < length; i++) {
        mvaddch(y + i, x, ch);
    }
}

void Terminal::drawShadow(int x, int y, int width, int height) {
    if (!hasColors_) return;
    
    int pair = getColorPair(TVColors::SHADOW.foreground, TVColors::SHADOW.background);
    if (pair < 0) return;
    
    attron(COLOR_PAIR(pair));
    
    // Draw right shadow
    for (int i = 1; i < height; i++) {
        mvaddch(y + i, x + width, BoxChars::SHADOW_MEDIUM);
        mvaddch(y + i, x + width + 1, BoxChars::SHADOW_LIGHT);
    }
    
    // Draw bottom shadow
    for (int i = 2; i < width + 2; i++) {
        mvaddch(y + height, x + i, BoxChars::SHADOW_MEDIUM);
    }
    
    attroff(COLOR_PAIR(pair));
}

void Terminal::fillRect(int x, int y, int width, int height, char fillChar) {
    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            mvaddch(y + row, x + col, fillChar);
        }
    }
}

void Terminal::fillRect(int x, int y, int width, int height, char fillChar, const TVColorPair& colors) {
    if (hasColors_) {
        int pair = getColorPair(colors.foreground, colors.background);
        if (pair >= 0) {
            attron(COLOR_PAIR(pair));
        }
    }
    
    fillRect(x, y, width, height, fillChar);
    
    if (hasColors_) {
        attroff(COLOR_PAIR(getColorPair(colors.foreground, colors.background)));
    }
}

void Terminal::setEventCallback(EventCallback callback) {
    eventCallback_ = callback;
}

void Terminal::startEventLoop() {
    if (running_) return;
    
    running_ = true;
    eventThread_ = std::thread(&Terminal::eventLoop, this);
}

void Terminal::stopEventLoop() {
    if (!running_) return;
    
    running_ = false;
    if (eventThread_.joinable()) {
        eventThread_.join();
    }
}

void Terminal::initializeColors() {
    // Map Turbo Vision colors to ncurses colors
    if (COLORS >= 16) {
        // We have enough colors for full TV palette
        init_color(static_cast<int>(TVColor::BLACK), 0, 0, 0);
        init_color(static_cast<int>(TVColor::BLUE), 0, 0, 700);
        init_color(static_cast<int>(TVColor::GREEN), 0, 700, 0);
        init_color(static_cast<int>(TVColor::CYAN), 0, 700, 700);
        init_color(static_cast<int>(TVColor::RED), 700, 0, 0);
        init_color(static_cast<int>(TVColor::MAGENTA), 700, 0, 700);
        init_color(static_cast<int>(TVColor::BROWN), 700, 350, 0);
        init_color(static_cast<int>(TVColor::LIGHT_GRAY), 700, 700, 700);
        init_color(static_cast<int>(TVColor::DARK_GRAY), 350, 350, 350);
        init_color(static_cast<int>(TVColor::LIGHT_BLUE), 350, 350, 1000);
        init_color(static_cast<int>(TVColor::LIGHT_GREEN), 350, 1000, 350);
        init_color(static_cast<int>(TVColor::LIGHT_CYAN), 350, 1000, 1000);
        init_color(static_cast<int>(TVColor::LIGHT_RED), 1000, 350, 350);
        init_color(static_cast<int>(TVColor::LIGHT_MAGENTA), 1000, 350, 1000);
        init_color(static_cast<int>(TVColor::YELLOW), 1000, 1000, 0);
        init_color(static_cast<int>(TVColor::WHITE), 1000, 1000, 1000);
    }
}

void Terminal::setupColorPairs() {
    // Initialize common color pairs
    init_pair(1, static_cast<int>(TVColor::BLACK), static_cast<int>(TVColor::LIGHT_GRAY));
    colorPairMap_[TVColors::WINDOW_FRAME.toAttribute()] = 1;
    
    init_pair(2, static_cast<int>(TVColor::WHITE), static_cast<int>(TVColor::BLUE));
    colorPairMap_[TVColors::WINDOW_TITLE.toAttribute()] = 2;
    
    init_pair(3, static_cast<int>(TVColor::WHITE), static_cast<int>(TVColor::GREEN));
    colorPairMap_[TVColors::BUTTON_FOCUSED.toAttribute()] = 3;
    
    nextColorPair_ = 4;
}

int Terminal::getColorPair(TVColor fg, TVColor bg) {
    if (!hasColors_) return -1;
    
    uint8_t attr = static_cast<uint8_t>(fg) | (static_cast<uint8_t>(bg) << 4);
    
    // Check if we already have this color pair
    if (colorPairMap_[attr] >= 0) {
        return colorPairMap_[attr];
    }
    
    // Create new color pair if we have slots available
    if (nextColorPair_ < COLOR_PAIRS) {
        init_pair(nextColorPair_, static_cast<int>(fg), static_cast<int>(bg));
        colorPairMap_[attr] = nextColorPair_;
        return nextColorPair_++;
    }
    
    return -1; // No more color pairs available
}

void Terminal::eventLoop() {
    while (running_) {
        if (auto event = parseInput()) {
            if (eventCallback_) {
                eventCallback_(std::move(event));
            }
        }
    }
}

EventPtr Terminal::parseInput() {
    int ch = getch();
    
    if (ch == ERR) {
        return nullptr;
    }
    
    // Handle mouse events
    if (ch == KEY_MOUSE) {
        return convertMouseToEvent();
    }
    
    // Handle keyboard events
    return convertKeyToEvent(ch);
}

EventPtr Terminal::convertKeyToEvent(int key) {
    Key eventKey = Key::None;
    char character = 0;
    
    switch (key) {
        case KEY_UP: eventKey = Key::ArrowUp; break;
        case KEY_DOWN: eventKey = Key::ArrowDown; break;
        case KEY_LEFT: eventKey = Key::ArrowLeft; break;
        case KEY_RIGHT: eventKey = Key::ArrowRight; break;
        case KEY_HOME: eventKey = Key::Home; break;
        case KEY_END: eventKey = Key::End; break;
        case KEY_PPAGE: eventKey = Key::PageUp; break;
        case KEY_NPAGE: eventKey = Key::PageDown; break;
        case KEY_DC: eventKey = Key::Delete; break;
        case KEY_IC: eventKey = Key::Insert; break;
        case KEY_BACKSPACE:
        case 127:
        case 8: eventKey = Key::Backspace; break;
        case '\t': eventKey = Key::Tab; break;
        case '\r':
        case '\n': eventKey = Key::Enter; break;
        case 27: eventKey = Key::Escape; break;
        case ' ': eventKey = Key::Space; break;
        case KEY_F(1): eventKey = Key::F1; break;
        case KEY_F(2): eventKey = Key::F2; break;
        case KEY_F(3): eventKey = Key::F3; break;
        case KEY_F(4): eventKey = Key::F4; break;
        case KEY_F(5): eventKey = Key::F5; break;
        case KEY_F(6): eventKey = Key::F6; break;
        case KEY_F(7): eventKey = Key::F7; break;
        case KEY_F(8): eventKey = Key::F8; break;
        case KEY_F(9): eventKey = Key::F9; break;
        case KEY_F(10): eventKey = Key::F10; break;
        case KEY_F(11): eventKey = Key::F11; break;
        case KEY_F(12): eventKey = Key::F12; break;
        default:
            if (key >= 32 && key <= 126) {
                character = static_cast<char>(key);
            }
            break;
    }
    
    return std::make_unique<KeyEvent>(eventKey, character);
}

EventPtr Terminal::convertMouseToEvent() {
    MEVENT mouseEvent;
    if (getmouse(&mouseEvent) == OK) {
        Point pos(mouseEvent.x, mouseEvent.y);
        
        MouseButton button = MouseButton::Left;
        EventType eventType = EventType::MousePress;
        
        if (mouseEvent.bstate & BUTTON1_PRESSED) {
            button = MouseButton::Left;
            eventType = EventType::MousePress;
        } else if (mouseEvent.bstate & BUTTON1_RELEASED) {
            button = MouseButton::Left;
            eventType = EventType::MouseRelease;
        } else if (mouseEvent.bstate & BUTTON2_PRESSED) {
            button = MouseButton::Middle;
            eventType = EventType::MousePress;
        } else if (mouseEvent.bstate & BUTTON2_RELEASED) {
            button = MouseButton::Middle;
            eventType = EventType::MouseRelease;
        } else if (mouseEvent.bstate & BUTTON3_PRESSED) {
            button = MouseButton::Right;
            eventType = EventType::MousePress;
        } else if (mouseEvent.bstate & BUTTON3_RELEASED) {
            button = MouseButton::Right;
            eventType = EventType::MouseRelease;
        } else if (mouseEvent.bstate & REPORT_MOUSE_POSITION) {
            eventType = EventType::MouseMove;
        }
        
        return std::make_unique<MouseEvent>(eventType, pos, button);
    }
    
    return nullptr;
}

}