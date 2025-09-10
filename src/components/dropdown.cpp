#include "moderntui/components/dropdown.h"
#include "moderntui/core/screen.h"
#include <algorithm>

namespace ModernTUI::Components {

Dropdown::Dropdown(const Core::Rect& bounds) : Component(bounds) {
    canFocus_ = true;
}

void Dropdown::addItem(const DropdownItem& item) {
    items_.push_back(item);
    if (!shown_) {
        Core::Size newSize = calculateSize();
        setBounds({bounds_.position, newSize});
    }
}

void Dropdown::insertItem(int index, const DropdownItem& item) {
    if (index >= 0 && index <= static_cast<int>(items_.size())) {
        items_.insert(items_.begin() + index, item);
        if (selectedIndex_ >= index) {
            selectedIndex_++;
        }
        if (!shown_) {
            Core::Size newSize = calculateSize();
            setBounds({bounds_.position, newSize});
        }
    }
}

void Dropdown::removeItem(int index) {
    if (index >= 0 && index < static_cast<int>(items_.size())) {
        items_.erase(items_.begin() + index);
        if (selectedIndex_ >= index) {
            selectedIndex_--;
        }
        if (selectedIndex_ >= static_cast<int>(items_.size())) {
            selectedIndex_ = static_cast<int>(items_.size()) - 1;
        }
        if (!shown_) {
            Core::Size newSize = calculateSize();
            setBounds({bounds_.position, newSize});
        }
    }
}

void Dropdown::clearItems() {
    items_.clear();
    selectedIndex_ = -1;
    if (!shown_) {
        Core::Size newSize = calculateSize();
        setBounds({bounds_.position, newSize});
    }
}

void Dropdown::show(const Core::Point& position) {
    setPosition(position);
    Core::Size newSize = calculateSize();
    setBounds({position, newSize});
    shown_ = true;
    selectedIndex_ = -1;
    setVisible(true);
    invalidate();
}

void Dropdown::hide() {
    shown_ = false;
    setVisible(false);
    selectedIndex_ = -1;
}

void Dropdown::onPaint(Core::Screen& screen) {
    if (!shown_ || items_.empty()) return;
    
    Core::Style dropdownStyle = style_;
    screen.drawRect(bounds_, dropdownStyle, ' ');
    screen.drawBorder(bounds_, dropdownStyle);
    
    int y = bounds_.position.y + 1;
    for (size_t i = 0; i < items_.size(); ++i) {
        const DropdownItem& item = items_[i];
        
        if (item.isSeparator) {
            screen.drawHLine(bounds_.position.x + 1, y, bounds_.size.width - 2, dropdownStyle, Core::BorderStyle::Single);
        } else {
            Core::Style itemStyle = dropdownStyle;
            if (static_cast<int>(i) == selectedIndex_) {
                itemStyle.reverse = true;
            } else if (!item.enabled) {
                itemStyle.foreground = Core::Color::BrightBlack;
            }
            
            int maxTextWidth = bounds_.size.width - 4;
            std::string displayText = item.text;
            if (static_cast<int>(displayText.length()) > maxTextWidth) {
                displayText = displayText.substr(0, maxTextWidth);
            }
            
            screen.setText(bounds_.position.x + 2, y, displayText, itemStyle);
            
            if (!item.shortcut.empty()) {
                int shortcutX = bounds_.position.x + bounds_.size.width - 2 - static_cast<int>(item.shortcut.length());
                if (shortcutX > bounds_.position.x + 2 + static_cast<int>(displayText.length()) + 1) {
                    screen.setText(shortcutX, y, item.shortcut, itemStyle);
                }
            }
        }
        
        ++y;
    }
}

bool Dropdown::onKeyPress(const Core::KeyEvent& event) {
    if (!shown_) return false;
    
    switch (event.key) {
        case Core::Key::ArrowDown:
            selectNext();
            return true;
            
        case Core::Key::ArrowUp:
            selectPrevious();
            return true;
            
        case Core::Key::Enter:
        case Core::Key::Space:
            executeSelectedItem();
            return true;
            
        case Core::Key::Escape:
            hide();
            return true;
            
        default:
            break;
    }
    
    return false;
}

bool Dropdown::onMousePress(const Core::MouseEvent& event) {
    if (!shown_) return false;
    
    if (event.button == Core::MouseButton::Left) {
        if (bounds_.contains(event.position)) {
            int itemIndex = getItemAt(event.position);
            if (itemIndex >= 0 && !items_[itemIndex].isSeparator && items_[itemIndex].enabled) {
                selectedIndex_ = itemIndex;
                executeSelectedItem();
                return true;
            }
        } else {
            hide();
            return true;
        }
    }
    
    return false;
}

void Dropdown::onFocus() {
    if (shown_) {
        invalidate();
    }
}

void Dropdown::onUnfocus() {
    hide();
}

void Dropdown::selectNext() {
    if (items_.empty()) return;
    
    int start = selectedIndex_ + 1;
    for (int i = 0; i < static_cast<int>(items_.size()); ++i) {
        int index = (start + i) % static_cast<int>(items_.size());
        if (!items_[index].isSeparator && items_[index].enabled) {
            selectedIndex_ = index;
            invalidate();
            return;
        }
    }
}

void Dropdown::selectPrevious() {
    if (items_.empty()) return;
    
    int start = selectedIndex_ - 1;
    if (start < 0) start = static_cast<int>(items_.size()) - 1;
    
    for (int i = 0; i < static_cast<int>(items_.size()); ++i) {
        int index = (start - i + static_cast<int>(items_.size())) % static_cast<int>(items_.size());
        if (!items_[index].isSeparator && items_[index].enabled) {
            selectedIndex_ = index;
            invalidate();
            return;
        }
    }
}

void Dropdown::executeSelectedItem() {
    if (selectedIndex_ >= 0 && selectedIndex_ < static_cast<int>(items_.size())) {
        const DropdownItem& item = items_[selectedIndex_];
        if (!item.isSeparator && item.enabled && item.action) {
            hide();
            item.action();
        }
    }
}

int Dropdown::getItemAt(const Core::Point& point) const {
    if (!bounds_.contains(point)) return -1;
    
    int y = point.y - bounds_.position.y - 1;
    if (y >= 0 && y < static_cast<int>(items_.size())) {
        return y;
    }
    return -1;
}

Core::Size Dropdown::calculateSize() const {
    if (items_.empty()) return {10, 3};
    
    int maxWidth = 10;
    for (const auto& item : items_) {
        if (!item.isSeparator) {
            int itemWidth = static_cast<int>(item.text.length()) + 4;
            if (!item.shortcut.empty()) {
                itemWidth += static_cast<int>(item.shortcut.length()) + 2;
            }
            maxWidth = std::max(maxWidth, itemWidth);
        }
    }
    
    int height = static_cast<int>(items_.size()) + 2;
    return {maxWidth, height};
}

}