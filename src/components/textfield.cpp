#include "moderntui/components/textfield.h"
#include "moderntui/core/screen.h"
#include <algorithm>

namespace ModernTUI::Components {

TextField::TextField(const std::string& text, const Core::Rect& bounds) 
    : Component(bounds), text_(text) {
    canFocus_ = true;
    cursorPos_ = static_cast<int>(text_.length());
    selectionStart_ = selectionEnd_ = cursorPos_;
}

void TextField::setText(const std::string& text) {
    if (text_ != text) {
        text_ = text;
        cursorPos_ = std::min(cursorPos_, static_cast<int>(text_.length()));
        selectionStart_ = selectionEnd_ = cursorPos_;
        updateScrollOffset();
        invalidate();
        
        if (textChangedHandler_) {
            textChangedHandler_(text_);
        }
    }
}

void TextField::setPlaceholder(const std::string& placeholder) {
    if (placeholder_ != placeholder) {
        placeholder_ = placeholder;
        invalidate();
    }
}

void TextField::setPasswordMode(bool password) {
    if (passwordMode_ != password) {
        passwordMode_ = password;
        invalidate();
    }
}

void TextField::setMaxLength(int maxLength) {
    maxLength_ = maxLength;
}

void TextField::setReadOnly(bool readOnly) {
    readOnly_ = readOnly;
}

void TextField::setTextChangedHandler(TextChangedHandler handler) {
    textChangedHandler_ = handler;
}

void TextField::setCursorPosition(int position) {
    cursorPos_ = std::clamp(position, 0, static_cast<int>(text_.length()));
    selectionStart_ = selectionEnd_ = cursorPos_;
    updateScrollOffset();
    invalidate();
}

void TextField::selectAll() {
    selectionStart_ = 0;
    selectionEnd_ = static_cast<int>(text_.length());
    cursorPos_ = selectionEnd_;
    updateScrollOffset();
    invalidate();
}

void TextField::clearSelection() {
    selectionStart_ = selectionEnd_ = cursorPos_;
    invalidate();
}

std::string TextField::getSelectedText() const {
    if (!hasSelection()) return "";
    
    int start = std::min(selectionStart_, selectionEnd_);
    int end = std::max(selectionStart_, selectionEnd_);
    return text_.substr(start, end - start);
}

void TextField::onPaint(Core::Screen& screen) {
    Core::Style fieldStyle = style_;
    if (focused_) {
        fieldStyle.reverse = true;
    }
    
    screen.drawRect(bounds_, fieldStyle, ' ');
    
    if (bounds_.size.width < 1 || bounds_.size.height < 1) return;
    
    std::string displayText = getDisplayText();
    bool showPlaceholder = text_.empty() && !placeholder_.empty() && !focused_;
    
    if (showPlaceholder) {
        displayText = placeholder_;
        fieldStyle.foreground = Core::Color::BrightBlack;
    }
    
    int textWidth = bounds_.size.width;
    int visibleStart = scrollOffset_;
    int visibleEnd = std::min(static_cast<int>(displayText.length()), visibleStart + textWidth);
    
    if (visibleEnd > visibleStart) {
        std::string visibleText = displayText.substr(visibleStart, visibleEnd - visibleStart);
        screen.setText(bounds_.position.x, bounds_.position.y, visibleText, fieldStyle);
    }
    
    if (focused_ && !showPlaceholder) {
        int cursorX = getVisibleCursorPosition();
        if (cursorX >= 0 && cursorX < textWidth) {
            screen.setCursor({bounds_.position.x + cursorX, bounds_.position.y});
            screen.showCursor(true);
        }
    } else {
        screen.showCursor(false);
    }
}

bool TextField::onKeyPress(const Core::KeyEvent& event) {
    if (readOnly_ && event.character != 0) {
        return false;
    }
    
    switch (event.key) {
        case Core::Key::ArrowLeft:
            if (event.shift) {
                selectionEnd_ = cursorPos_;
                if (selectionStart_ == selectionEnd_) {
                    selectionStart_ = cursorPos_;
                }
            } else {
                clearSelection();
            }
            moveCursor(-1);
            if (event.shift) {
                selectionEnd_ = cursorPos_;
            }
            break;
            
        case Core::Key::ArrowRight:
            if (event.shift) {
                selectionEnd_ = cursorPos_;
                if (selectionStart_ == selectionEnd_) {
                    selectionStart_ = cursorPos_;
                }
            } else {
                clearSelection();
            }
            moveCursor(1);
            if (event.shift) {
                selectionEnd_ = cursorPos_;
            }
            break;
            
        case Core::Key::Home:
            if (event.shift) {
                if (selectionStart_ == selectionEnd_) {
                    selectionStart_ = cursorPos_;
                }
                selectionEnd_ = 0;
            } else {
                clearSelection();
            }
            setCursorPosition(0);
            break;
            
        case Core::Key::End:
            if (event.shift) {
                if (selectionStart_ == selectionEnd_) {
                    selectionStart_ = cursorPos_;
                }
                selectionEnd_ = static_cast<int>(text_.length());
            } else {
                clearSelection();
            }
            setCursorPosition(static_cast<int>(text_.length()));
            break;
            
        case Core::Key::Backspace:
            if (hasSelection()) {
                deleteSelection();
            } else if (cursorPos_ > 0) {
                text_.erase(cursorPos_ - 1, 1);
                moveCursor(-1);
                if (textChangedHandler_) {
                    textChangedHandler_(text_);
                }
            }
            break;
            
        case Core::Key::Delete:
            if (hasSelection()) {
                deleteSelection();
            } else if (cursorPos_ < static_cast<int>(text_.length())) {
                text_.erase(cursorPos_, 1);
                if (textChangedHandler_) {
                    textChangedHandler_(text_);
                }
            }
            invalidate();
            break;
            
        default:
            if (event.character >= 32 && event.character <= 126) {
                insertText(std::string(1, event.character));
            }
            break;
    }
    
    return true;
}

bool TextField::onMousePress(const Core::MouseEvent& event) {
    if (bounds_.contains(event.position)) {
        int x = event.position.x - bounds_.position.x + scrollOffset_;
        setCursorPosition(std::min(x, static_cast<int>(text_.length())));
        return true;
    }
    return false;
}

bool TextField::onMouseMove(const Core::MouseEvent& event) {
    return false;
}

void TextField::onFocus() {
    invalidate();
}

void TextField::onUnfocus() {
    clearSelection();
    invalidate();
}

void TextField::insertText(const std::string& text) {
    if (readOnly_) return;
    
    if (hasSelection()) {
        deleteSelection();
    }
    
    std::string newText = text_;
    newText.insert(cursorPos_, text);
    
    if (maxLength_ >= 0 && static_cast<int>(newText.length()) > maxLength_) {
        return;
    }
    
    text_ = newText;
    cursorPos_ += static_cast<int>(text.length());
    updateScrollOffset();
    invalidate();
    
    if (textChangedHandler_) {
        textChangedHandler_(text_);
    }
}

void TextField::deleteSelection() {
    if (!hasSelection()) return;
    
    normalizeSelection();
    text_.erase(selectionStart_, selectionEnd_ - selectionStart_);
    cursorPos_ = selectionStart_;
    clearSelection();
    updateScrollOffset();
    invalidate();
    
    if (textChangedHandler_) {
        textChangedHandler_(text_);
    }
}

void TextField::moveCursor(int delta) {
    setCursorPosition(cursorPos_ + delta);
}

void TextField::updateScrollOffset() {
    int fieldWidth = bounds_.size.width;
    if (fieldWidth <= 0) return;
    
    int cursorX = cursorPos_ - scrollOffset_;
    
    if (cursorX < 0) {
        scrollOffset_ = cursorPos_;
    } else if (cursorX >= fieldWidth) {
        scrollOffset_ = cursorPos_ - fieldWidth + 1;
    }
    
    scrollOffset_ = std::max(0, scrollOffset_);
}

int TextField::getVisibleCursorPosition() const {
    return cursorPos_ - scrollOffset_;
}

std::string TextField::getDisplayText() const {
    if (passwordMode_) {
        return std::string(text_.length(), '*');
    }
    return text_;
}

void TextField::normalizeSelection() {
    if (selectionStart_ > selectionEnd_) {
        std::swap(selectionStart_, selectionEnd_);
    }
}

}