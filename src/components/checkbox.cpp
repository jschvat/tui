#include "moderntui/components/checkbox.h"
#include "moderntui/core/screen.h"

namespace ModernTUI::Components {

CheckBox::CheckBox(const std::string& text, bool checked, const Core::Rect& bounds) 
    : Component(bounds), text_(text), checked_(checked) {
    canFocus_ = true;
}

void CheckBox::setText(const std::string& text) {
    if (text_ != text) {
        text_ = text;
        invalidate();
    }
}

void CheckBox::setChecked(bool checked) {
    if (checked_ != checked) {
        checked_ = checked;
        invalidate();
        
        if (checkedChangedHandler_) {
            checkedChangedHandler_(checked_);
        }
    }
}

void CheckBox::setCheckedChangedHandler(CheckedChangedHandler handler) {
    checkedChangedHandler_ = handler;
}

void CheckBox::onPaint(Core::Screen& screen) {
    Core::Style checkboxStyle = style_;
    if (focused_) {
        checkboxStyle.bold = true;
    }
    
    if (bounds_.size.width > 0 && bounds_.size.height > 0) {
        char checkChar = checked_ ? 'X' : ' ';
        screen.setText(bounds_.position.x, bounds_.position.y, std::string("[") + checkChar + "]", checkboxStyle);
        
        if (!text_.empty() && bounds_.size.width > 4) {
            int maxTextWidth = bounds_.size.width - 4;
            std::string displayText = text_.substr(0, maxTextWidth);
            screen.setText(bounds_.position.x + 4, bounds_.position.y, displayText, checkboxStyle);
        }
    }
}

bool CheckBox::onKeyPress(const Core::KeyEvent& event) {
    if (event.key == Core::Key::Space || event.key == Core::Key::Enter) {
        toggleChecked();
        return true;
    }
    return false;
}

bool CheckBox::onMousePress(const Core::MouseEvent& event) {
    if (event.button == Core::MouseButton::Left && bounds_.contains(event.position)) {
        toggleChecked();
        return true;
    }
    return false;
}

void CheckBox::onFocus() {
    invalidate();
}

void CheckBox::onUnfocus() {
    invalidate();
}

void CheckBox::toggleChecked() {
    setChecked(!checked_);
}

}