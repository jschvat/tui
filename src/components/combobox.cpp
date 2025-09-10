#include "moderntui/components/combobox.h"
#include "moderntui/core/screen.h"
#include <algorithm>

namespace ModernTUI::Components {

ComboBox::ComboBox(const Core::Rect& bounds) : Component(bounds) {
    canFocus_ = true;
}

void ComboBox::addItem(const std::string& item) {
    items_.push_back(item);
    if (selectedIndex_ == -1 && !items_.empty()) {
        selectedIndex_ = 0;
    }
    invalidate();
}

void ComboBox::insertItem(int index, const std::string& item) {
    if (index >= 0 && index <= static_cast<int>(items_.size())) {
        items_.insert(items_.begin() + index, item);
        if (selectedIndex_ >= index) {
            selectedIndex_++;
        }
        if (selectedIndex_ == -1 && !items_.empty()) {
            selectedIndex_ = 0;
        }
        invalidate();
    }
}

void ComboBox::removeItem(int index) {
    if (index >= 0 && index < static_cast<int>(items_.size())) {
        items_.erase(items_.begin() + index);
        if (selectedIndex_ >= index) {
            selectedIndex_--;
        }
        if (selectedIndex_ >= static_cast<int>(items_.size())) {
            selectedIndex_ = static_cast<int>(items_.size()) - 1;
        }
        if (items_.empty()) {
            selectedIndex_ = -1;
        }
        invalidate();
    }
}

void ComboBox::clearItems() {
    items_.clear();
    selectedIndex_ = -1;
    highlightedIndex_ = -1;
    setDroppedDown(false);
    invalidate();
}

void ComboBox::setSelectedIndex(int index) {
    int newIndex = -1;
    if (!items_.empty()) {
        newIndex = std::clamp(index, -1, static_cast<int>(items_.size()) - 1);
    }
    
    if (selectedIndex_ != newIndex) {
        selectedIndex_ = newIndex;
        invalidate();
        
        if (selectionChangedHandler_) {
            std::string text = (selectedIndex_ >= 0) ? items_[selectedIndex_] : "";
            selectionChangedHandler_(selectedIndex_, text);
        }
    }
}

std::string ComboBox::getSelectedText() const {
    return (selectedIndex_ >= 0 && selectedIndex_ < static_cast<int>(items_.size())) 
           ? items_[selectedIndex_] : "";
}

void ComboBox::setSelectionChangedHandler(SelectionChangedHandler handler) {
    selectionChangedHandler_ = handler;
}

void ComboBox::setDroppedDown(bool dropped) {
    if (droppedDown_ != dropped) {
        droppedDown_ = dropped;
        if (droppedDown_) {
            highlightedIndex_ = selectedIndex_;
        } else {
            highlightedIndex_ = -1;
        }
        invalidate();
    }
}

void ComboBox::onPaint(Core::Screen& screen) {
    Core::Style comboStyle = style_;
    if (focused_) {
        comboStyle.bold = true;
    }
    
    screen.drawRect(bounds_, comboStyle, ' ');
    screen.drawBorder(bounds_, comboStyle);
    
    if (bounds_.size.width > 2) {
        std::string displayText = getSelectedText();
        if (displayText.empty() && !items_.empty()) {
            displayText = "";
        }
        
        int textWidth = bounds_.size.width - 3;
        if (displayText.length() > static_cast<size_t>(textWidth)) {
            displayText = displayText.substr(0, textWidth);
        }
        
        screen.setText(bounds_.position.x + 1, bounds_.position.y + bounds_.size.height / 2, 
                      displayText, comboStyle);
        
        screen.setCell(bounds_.position.x + bounds_.size.width - 2, 
                      bounds_.position.y + bounds_.size.height / 2, 'v', comboStyle);
    }
    
    if (droppedDown_) {
        drawDropdown(screen);
    }
}

bool ComboBox::onKeyPress(const Core::KeyEvent& event) {
    switch (event.key) {
        case Core::Key::ArrowDown:
            if (!droppedDown_) {
                setDroppedDown(true);
            } else {
                selectNext();
            }
            return true;
            
        case Core::Key::ArrowUp:
            if (droppedDown_) {
                selectPrevious();
            }
            return true;
            
        case Core::Key::Enter:
        case Core::Key::Space:
            if (droppedDown_) {
                if (highlightedIndex_ >= 0) {
                    setSelectedIndex(highlightedIndex_);
                }
                setDroppedDown(false);
            } else {
                setDroppedDown(true);
            }
            return true;
            
        case Core::Key::Escape:
            if (droppedDown_) {
                setDroppedDown(false);
                return true;
            }
            break;
            
        default:
            break;
    }
    
    return false;
}

bool ComboBox::onMousePress(const Core::MouseEvent& event) {
    if (event.button == Core::MouseButton::Left) {
        if (bounds_.contains(event.position)) {
            setDroppedDown(!droppedDown_);
            return true;
        } else if (droppedDown_ && isInDropdown(event.position)) {
            int itemIndex = getDropdownItemAt(event.position);
            if (itemIndex >= 0) {
                setSelectedIndex(itemIndex);
                setDroppedDown(false);
            }
            return true;
        } else if (droppedDown_) {
            setDroppedDown(false);
            return true;
        }
    }
    return false;
}

void ComboBox::onFocus() {
    invalidate();
}

void ComboBox::onUnfocus() {
    setDroppedDown(false);
    invalidate();
}

void ComboBox::drawDropdown(Core::Screen& screen) {
    Core::Rect dropdownRect = getDropdownRect();
    Core::Style dropdownStyle = style_;
    
    screen.drawRect(dropdownRect, dropdownStyle, ' ');
    screen.drawBorder(dropdownRect, dropdownStyle);
    
    int visibleItems = std::min(static_cast<int>(items_.size()), maxDropdownHeight_);
    for (int i = 0; i < visibleItems; ++i) {
        int itemIndex = i;
        if (itemIndex < static_cast<int>(items_.size())) {
            Core::Style itemStyle = dropdownStyle;
            if (itemIndex == highlightedIndex_) {
                itemStyle.reverse = true;
            }
            
            int y = dropdownRect.position.y + 1 + i;
            int maxItemWidth = dropdownRect.size.width - 2;
            std::string itemText = items_[itemIndex];
            if (static_cast<int>(itemText.length()) > maxItemWidth) {
                itemText = itemText.substr(0, maxItemWidth);
            }
            
            screen.setText(dropdownRect.position.x + 1, y, itemText, itemStyle);
        }
    }
}

void ComboBox::selectNext() {
    if (!items_.empty()) {
        highlightedIndex_ = (highlightedIndex_ + 1) % static_cast<int>(items_.size());
        invalidate();
    }
}

void ComboBox::selectPrevious() {
    if (!items_.empty()) {
        highlightedIndex_ = (highlightedIndex_ - 1 + static_cast<int>(items_.size())) % static_cast<int>(items_.size());
        invalidate();
    }
}

Core::Rect ComboBox::getDropdownRect() const {
    int height = std::min(static_cast<int>(items_.size()), maxDropdownHeight_) + 2;
    return {bounds_.position.x, bounds_.position.y + bounds_.size.height, 
            bounds_.size.width, height};
}

bool ComboBox::isInDropdown(const Core::Point& point) const {
    return getDropdownRect().contains(point);
}

int ComboBox::getDropdownItemAt(const Core::Point& point) const {
    Core::Rect dropdownRect = getDropdownRect();
    if (!dropdownRect.contains(point)) return -1;
    
    int itemY = point.y - dropdownRect.position.y - 1;
    if (itemY >= 0 && itemY < static_cast<int>(items_.size()) && itemY < maxDropdownHeight_) {
        return itemY;
    }
    return -1;
}

}