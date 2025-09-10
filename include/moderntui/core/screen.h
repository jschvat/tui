#pragma once

#include "event.h"
#include "tvision_style.h"
#include <string>
#include <vector>

namespace ModernTUI::Core {

class Terminal;

struct TVCell {
    char character = ' ';
    TVColorPair colors = TVColors::WINDOW_INTERIOR;
    bool dirty = true;
};

class Screen {
public:
    Screen(Terminal& terminal);
    ~Screen() = default;
    
    void resize(const Size& newSize);
    Size getSize() const;
    
    void clear();
    void refresh();
    
    // Basic drawing operations
    void setCell(int x, int y, char ch, const TVColorPair& colors = TVColors::WINDOW_INTERIOR);
    void setText(int x, int y, const std::string& text, const TVColorPair& colors = TVColors::WINDOW_INTERIOR);
    
    // Turbo Vision style drawing
    void drawRect(const Rect& rect, const TVColorPair& colors = TVColors::WINDOW_INTERIOR, char fillChar = ' ');
    void drawBorder(const Rect& rect, const TVColorPair& colors = TVColors::WINDOW_FRAME, BorderStyle style = BorderStyle::Single);
    void drawShadowedRect(const Rect& rect, const TVColorPair& colors = TVColors::WINDOW_INTERIOR, char fillChar = ' ');
    void drawWindow(const Rect& rect, const std::string& title = "", bool active = true);
    void drawButton(const Rect& rect, const std::string& text, bool focused = false, bool pressed = false);
    void drawDialog(const Rect& rect, const std::string& title = "");
    
    // Line drawing
    void drawHLine(int x, int y, int width, const TVColorPair& colors = TVColors::WINDOW_FRAME, BorderStyle style = BorderStyle::Single);
    void drawVLine(int x, int y, int height, const TVColorPair& colors = TVColors::WINDOW_FRAME, BorderStyle style = BorderStyle::Single);
    
    // Clipping
    void setClipRect(const Rect& rect);
    void clearClipRect();
    Rect getClipRect() const { return clipRect_; }
    
    // Cursor management
    void setCursor(const Point& pos);
    void showCursor(bool show);
    
    // Utility functions
    TVCell getCell(int x, int y) const;
    bool isValidPosition(int x, int y) const;
    
    // Fill desktop with pattern
    void drawDesktop();
    
private:
    bool isClipped(int x, int y) const;
    
    Terminal& terminal_;
    Size size_;
    Rect clipRect_;
    bool hasClipRect_ = false;
};

}