#include "moderntui/core/screen.h"
#include "moderntui/core/terminal.h"
#include <algorithm>

namespace ModernTUI::Core {

Screen::Screen(Terminal& terminal) : terminal_(terminal) {
    size_ = terminal_.getSize();
    clipRect_ = Rect(0, 0, size_.width, size_.height);
}

void Screen::resize(const Size& newSize) {
    size_ = newSize;
    clipRect_ = Rect(0, 0, size_.width, size_.height);
    hasClipRect_ = false;
}

Size Screen::getSize() const {
    return size_;
}

void Screen::clear() {
    terminal_.clear();
}

void Screen::refresh() {
    terminal_.refresh();
}

void Screen::setCell(int x, int y, char ch, const TVColorPair& colors) {
    if (!isValidPosition(x, y) || isClipped(x, y)) return;
    
    terminal_.putChar(x, y, ch, colors);
}

void Screen::setText(int x, int y, const std::string& text, const TVColorPair& colors) {
    if (!isValidPosition(x, y) || isClipped(x, y)) return;
    
    // Clip text to screen and clip rectangle boundaries
    int maxLength = size_.width - x;
    if (hasClipRect_) {
        maxLength = std::min(maxLength, clipRect_.position.x + clipRect_.size.width - x);
    }
    
    if (maxLength > 0) {
        std::string clippedText = text.substr(0, std::min(static_cast<int>(text.length()), maxLength));
        terminal_.putString(x, y, clippedText, colors);
    }
}

void Screen::drawRect(const Rect& rect, const TVColorPair& colors, char fillChar) {
    for (int row = 0; row < rect.size.height; row++) {
        for (int col = 0; col < rect.size.width; col++) {
            int x = rect.position.x + col;
            int y = rect.position.y + row;
            
            if (isValidPosition(x, y) && !isClipped(x, y)) {
                terminal_.putChar(x, y, fillChar, colors);
            }
        }
    }
}

void Screen::drawBorder(const Rect& rect, const TVColorPair& colors, BorderStyle style) {
    if (rect.size.width < 2 || rect.size.height < 2) return;
    
    terminal_.drawBoxWithColors(rect.position.x, rect.position.y, 
                               rect.size.width, rect.size.height, 
                               colors, style);
}

void Screen::drawShadowedRect(const Rect& rect, const TVColorPair& colors, char fillChar) {
    // Draw the main rectangle
    drawRect(rect, colors, fillChar);
    
    // Draw shadow
    terminal_.drawShadow(rect.position.x, rect.position.y, 
                        rect.size.width, rect.size.height);
}

void Screen::drawWindow(const Rect& rect, const std::string& title, bool active) {
    if (rect.size.width < 3 || rect.size.height < 3) return;
    
    // Fill interior
    Rect interior(rect.position.x + 1, rect.position.y + 1, 
                  rect.size.width - 2, rect.size.height - 2);
    drawRect(interior, TVColors::WINDOW_INTERIOR);
    
    // Draw border
    drawBorder(rect, TVColors::WINDOW_FRAME, BorderStyle::Single);
    
    // Draw title bar if there's a title
    if (!title.empty() && rect.size.height >= 3) {
        TVColorPair titleColors = active ? TVColors::WINDOW_TITLE : TVColors::WINDOW_TITLE_INACTIVE;
        
        // Clear title bar area
        Rect titleBar(rect.position.x + 1, rect.position.y, rect.size.width - 2, 1);
        drawRect(titleBar, titleColors);
        
        // Center the title text
        int maxTitleWidth = rect.size.width - 4;
        std::string displayTitle = title.substr(0, std::min(static_cast<int>(title.length()), maxTitleWidth));
        int titleX = rect.position.x + (rect.size.width - static_cast<int>(displayTitle.length())) / 2;
        
        setText(titleX, rect.position.y, displayTitle, titleColors);
    }
    
    // Draw shadow
    terminal_.drawShadow(rect.position.x, rect.position.y, 
                        rect.size.width, rect.size.height);
}

void Screen::drawButton(const Rect& rect, const std::string& text, bool focused, bool pressed) {
    if (rect.size.width < 3 || rect.size.height < 1) return;
    
    TVColorPair buttonColors = TVColors::BUTTON_NORMAL;
    if (pressed) {
        buttonColors = TVColors::BUTTON_PRESSED;
    } else if (focused) {
        buttonColors = TVColors::BUTTON_FOCUSED;
    } else {
        buttonColors = TVColors::BUTTON_NORMAL;
    }
    
    // Fill button background
    drawRect(rect, buttonColors);
    
    // Add button brackets
    if (rect.size.width >= 3) {
        char leftBracket = pressed ? BoxChars::BUTTON_PRESSED_LEFT : BoxChars::BUTTON_LEFT;
        char rightBracket = pressed ? BoxChars::BUTTON_PRESSED_RIGHT : BoxChars::BUTTON_RIGHT;
        
        setCell(rect.position.x, rect.position.y + rect.size.height / 2, leftBracket, buttonColors);
        setCell(rect.position.x + rect.size.width - 1, rect.position.y + rect.size.height / 2, rightBracket, buttonColors);
        
        // Center button text
        if (!text.empty() && rect.size.width > 2) {
            int maxTextWidth = rect.size.width - 2;
            std::string displayText = text.substr(0, std::min(static_cast<int>(text.length()), maxTextWidth));
            int textX = rect.position.x + (rect.size.width - static_cast<int>(displayText.length())) / 2;
            int textY = rect.position.y + rect.size.height / 2;
            
            setText(textX, textY, displayText, buttonColors);
        }
    }
}

void Screen::drawDialog(const Rect& rect, const std::string& title) {
    // Draw dialog similar to window but with double border
    if (rect.size.width < 4 || rect.size.height < 4) return;
    
    // Fill interior
    Rect interior(rect.position.x + 1, rect.position.y + 1, 
                  rect.size.width - 2, rect.size.height - 2);
    drawRect(interior, TVColors::DIALOG_INTERIOR);
    
    // Draw double border
    drawBorder(rect, TVColors::DIALOG_FRAME, BorderStyle::Double);
    
    // Draw title if provided
    if (!title.empty()) {
        int maxTitleWidth = rect.size.width - 6;
        std::string displayTitle = title.substr(0, std::min(static_cast<int>(title.length()), maxTitleWidth));
        int titleX = rect.position.x + (rect.size.width - static_cast<int>(displayTitle.length())) / 2;
        
        // Draw title with spaces around it
        setText(titleX - 1, rect.position.y, " " + displayTitle + " ", TVColors::DIALOG_TITLE);
    }
    
    // Draw shadow
    terminal_.drawShadow(rect.position.x, rect.position.y, 
                        rect.size.width, rect.size.height);
}

void Screen::drawHLine(int x, int y, int width, const TVColorPair& colors, BorderStyle style) {
    terminal_.drawHorizontalLine(x, y, width, style);
}

void Screen::drawVLine(int x, int y, int height, const TVColorPair& colors, BorderStyle style) {
    terminal_.drawVerticalLine(x, y, height, style);
}

void Screen::setClipRect(const Rect& rect) {
    clipRect_ = rect;
    hasClipRect_ = true;
}

void Screen::clearClipRect() {
    clipRect_ = Rect(0, 0, size_.width, size_.height);
    hasClipRect_ = false;
}

void Screen::setCursor(const Point& pos) {
    if (isValidPosition(pos.x, pos.y) && !isClipped(pos.x, pos.y)) {
        terminal_.moveCursor(pos.x, pos.y);
    }
}

void Screen::showCursor(bool show) {
    if (show) {
        terminal_.showCursor();
    } else {
        terminal_.hideCursor();
    }
}

TVCell Screen::getCell(int x, int y) const {
    // This would require maintaining a screen buffer, which we're not doing
    // with direct terminal access. Return default cell.
    return TVCell{};
}

bool Screen::isValidPosition(int x, int y) const {
    return x >= 0 && x < size_.width && y >= 0 && y < size_.height;
}

void Screen::drawDesktop() {
    // Fill entire screen with desktop pattern
    terminal_.fillRect(0, 0, size_.width, size_.height, BoxChars::SHADOW_LIGHT, TVColors::DESKTOP);
}

bool Screen::isClipped(int x, int y) const {
    if (!hasClipRect_) return false;
    
    return x < clipRect_.position.x || x >= clipRect_.position.x + clipRect_.size.width ||
           y < clipRect_.position.y || y >= clipRect_.position.y + clipRect_.size.height;
}

}