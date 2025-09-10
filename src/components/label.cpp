#include "moderntui/components/label.h"
#include "moderntui/core/screen.h"
#include <sstream>

namespace ModernTUI::Components {

Label::Label(const std::string& text, const Core::Rect& bounds) 
    : Component(bounds), text_(text) {
    canFocus_ = false;
}

void Label::setText(const std::string& text) {
    if (text_ != text) {
        text_ = text;
        textChanged_ = true;
        invalidate();
    }
}

void Label::setTextAlign(TextAlign align) {
    if (textAlign_ != align) {
        textAlign_ = align;
        invalidate();
    }
}

void Label::setWordWrap(bool wrap) {
    if (wordWrap_ != wrap) {
        wordWrap_ = wrap;
        textChanged_ = true;
        invalidate();
    }
}

void Label::onPaint(Core::Screen& screen) {
    if (textChanged_) {
        if (wordWrap_) {
            wrapText(bounds_.size.width);
        } else {
            lines_.clear();
            lines_.push_back(text_);
        }
        textChanged_ = false;
    }
    
    int y = bounds_.position.y;
    for (size_t i = 0; i < lines_.size() && y < bounds_.position.y + bounds_.size.height; ++i) {
        const std::string& line = lines_[i];
        if (!line.empty()) {
            int x = getAlignedX(static_cast<int>(line.length()), bounds_.size.width);
            screen.setText(bounds_.position.x + x, y, line, style_);
        }
        ++y;
    }
}

void Label::wrapText(int width) {
    lines_.clear();
    if (text_.empty() || width <= 0) return;
    
    std::istringstream iss(text_);
    std::string word;
    std::string currentLine;
    
    while (iss >> word) {
        if (currentLine.empty()) {
            currentLine = word;
        } else if (static_cast<int>(currentLine.length()) + 1 + static_cast<int>(word.length()) <= width) {
            currentLine += " " + word;
        } else {
            lines_.push_back(currentLine);
            currentLine = word;
        }
    }
    
    if (!currentLine.empty()) {
        lines_.push_back(currentLine);
    }
}

int Label::getAlignedX(int lineWidth, int containerWidth) const {
    switch (textAlign_) {
        case TextAlign::Center:
            return (containerWidth - lineWidth) / 2;
        case TextAlign::Right:
            return containerWidth - lineWidth;
        case TextAlign::Left:
        default:
            return 0;
    }
}

}