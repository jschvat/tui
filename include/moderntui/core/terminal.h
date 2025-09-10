#pragma once

#include "event.h"
#include "tvision_style.h"
#include <functional>
#include <thread>
#include <atomic>
#include <ncurses.h>

namespace ModernTUI::Core {

class Terminal {
public:
    Terminal();
    ~Terminal();
    
    bool initialize();
    void shutdown();
    
    Size getSize();
    void clear();
    void refresh();
    
    // Cursor management
    void moveCursor(int x, int y);
    void hideCursor();
    void showCursor();
    Point getCursor();
    
    // Color and attributes
    void setColor(TVColor fg, TVColor bg);
    void setColorPair(const TVColorPair& colorPair);
    void setAttributes(int attrs);
    void resetAttributes();
    
    // Character output
    void putChar(int x, int y, char ch);
    void putChar(int x, int y, char ch, const TVColorPair& colors);
    void putString(int x, int y, const std::string& text);
    void putString(int x, int y, const std::string& text, const TVColorPair& colors);
    
    // Box drawing
    void drawBox(int x, int y, int width, int height, BorderStyle style = BorderStyle::Single);
    void drawBoxWithColors(int x, int y, int width, int height, const TVColorPair& colors, BorderStyle style = BorderStyle::Single);
    void drawHorizontalLine(int x, int y, int length, BorderStyle style = BorderStyle::Single);
    void drawVerticalLine(int x, int y, int length, BorderStyle style = BorderStyle::Single);
    
    // Shadow effects
    void drawShadow(int x, int y, int width, int height);
    
    // Fill operations
    void fillRect(int x, int y, int width, int height, char fillChar = ' ');
    void fillRect(int x, int y, int width, int height, char fillChar, const TVColorPair& colors);
    
    // Input handling
    using EventCallback = std::function<void(EventPtr)>;
    void setEventCallback(EventCallback callback);
    void startEventLoop();
    void stopEventLoop();
    
    // Ncurses specific
    WINDOW* getMainWindow() { return stdscr; }
    bool hasColors() const { return hasColors_; }
    int getColorPairs() const { return COLOR_PAIRS; }
    
private:
    void initializeColors();
    void setupColorPairs();
    int getColorPair(TVColor fg, TVColor bg);
    char getBorderChar(BorderStyle style, int position) const;
    
    void eventLoop();
    EventPtr parseInput();
    EventPtr convertKeyToEvent(int key);
    EventPtr convertMouseToEvent();
    
    bool initialized_ = false;
    bool hasColors_ = false;
    
    EventCallback eventCallback_;
    std::thread eventThread_;
    std::atomic<bool> running_;
    
    // Color pair mapping (fg << 4 | bg) -> pair_number
    int colorPairMap_[256];
    int nextColorPair_ = 1;
};

}