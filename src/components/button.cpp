#include "moderntui/components/button.h"
#include "moderntui/core/screen.h"

namespace ModernTUI::Components {

Button::Button(const std::string& text, const Core::Rect& bounds) 
    : Component(bounds), text_(text) {
    canFocus_ = true;
}

void Button::setText(const std::string& text) {
    if (text_ != text) {
        text_ = text;
        invalidate();
    }
}

void Button::setClickHandler(ClickHandler handler) {
    clickHandler_ = handler;
}

void Button::setPressed(bool pressed) {
    if (pressed_ != pressed) {
        pressed_ = pressed;
        invalidate();
    }
}

void Button::onPaint(Core::Screen& screen) {
    Core::Style buttonStyle = getButtonStyle();
    
    screen.drawRect(bounds_, buttonStyle);
    
    if (bounds_.size.width > 2 && bounds_.size.height > 0) {
        screen.drawBorder(bounds_, buttonStyle);
    }
    
    if (!text_.empty() && bounds_.size.width > 2 && bounds_.size.height > 2) {
        int textWidth = static_cast<int>(text_.length());
        int x = bounds_.position.x + (bounds_.size.width - textWidth) / 2;
        int y = bounds_.position.y + bounds_.size.height / 2;
        
        if (x >= bounds_.position.x + 1 && x + textWidth <= bounds_.position.x + bounds_.size.width - 1) {
            screen.setText(x, y, text_, buttonStyle);
        }
    }
}

bool Button::onKeyPress(const Core::KeyEvent& event) {
    if (event.key == Core::Key::Enter || event.key == Core::Key::Space) {
        click();
        return true;
    }
    return false;
}

bool Button::onMousePress(const Core::MouseEvent& event) {
    if (event.button == Core::MouseButton::Left && bounds_.contains(event.position)) {
        mousePressed_ = true;
        setPressed(true);
        return true;
    }
    return false;
}

bool Button::onMouseRelease(const Core::MouseEvent& event) {
    if (mousePressed_ && event.button == Core::MouseButton::Left) {
        mousePressed_ = false;
        setPressed(false);
        
        if (bounds_.contains(event.position)) {
            click();
        }
        return true;
    }
    return false;
}

void Button::onFocus() {
    invalidate();
}

void Button::onUnfocus() {
    setPressed(false);
    mousePressed_ = false;
    invalidate();
}

void Button::click() {
    if (clickHandler_) {
        clickHandler_();
    }
}

Core::Style Button::getButtonStyle() const {
    Core::Style style = style_;
    
    if (pressed_) {
        style.reverse = true;
    } else if (focused_) {
        style.bold = true;
    }
    
    return style;
}

}