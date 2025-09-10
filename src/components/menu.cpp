#include "moderntui/components/menu.h"
#include "moderntui/core/screen.h"

namespace ModernTUI::Components {

Menu::Menu(const Core::Rect& bounds) : Component(bounds) {
    canFocus_ = true;
}

void Menu::addMenu(const MenuItem& menu) {
    menus_.push_back(menu);
    invalidate();
}

void Menu::clearMenus() {
    menus_.clear();
    hideMenu();
    selectedIndex_ = 0;
    invalidate();
}

void Menu::showMenu(int index) {
    if (index >= 0 && index < static_cast<int>(menus_.size())) {
        hideMenu();
        openMenuIndex_ = index;
        selectedIndex_ = index;
        createDropdown(menus_[index]);
        invalidate();
    }
}

void Menu::hideMenu() {
    if (dropdown_) {
        dropdown_->hide();
        dropdown_.reset();
    }
    openMenuIndex_ = -1;
    invalidate();
}

void Menu::onPaint(Core::Screen& screen) {
    screen.drawRect(bounds_, style_, ' ');
    
    int x = bounds_.position.x + 1;
    for (size_t i = 0; i < menus_.size(); ++i) {
        const MenuItem& menu = menus_[i];
        
        Core::Style menuStyle = style_;
        if (static_cast<int>(i) == selectedIndex_) {
            menuStyle.reverse = true;
        }
        
        int menuWidth = static_cast<int>(menu.text.length()) + 2;
        if (x + menuWidth <= bounds_.position.x + bounds_.size.width) {
            screen.setText(x + 1, bounds_.position.y, menu.text, menuStyle);
            x += menuWidth + 1;
        }
    }
    
    if (dropdown_ && dropdown_->isVisible()) {
        dropdown_->paint(screen);
    }
}

bool Menu::onKeyPress(const Core::KeyEvent& event) {
    if (dropdown_ && dropdown_->isVisible()) {
        if (dropdown_->handleEvent(Core::KeyEvent(event.key, event.character, event.ctrl, event.alt, event.shift))) {
            return true;
        }
    }
    
    switch (event.key) {
        case Core::Key::ArrowLeft:
            selectPrevious();
            return true;
            
        case Core::Key::ArrowRight:
            selectNext();
            return true;
            
        case Core::Key::ArrowDown:
        case Core::Key::Enter:
        case Core::Key::Space:
            openSelectedMenu();
            return true;
            
        case Core::Key::Escape:
            hideMenu();
            return true;
            
        default:
            break;
    }
    
    return false;
}

bool Menu::onMousePress(const Core::MouseEvent& event) {
    if (dropdown_ && dropdown_->isVisible() && 
        dropdown_->handleEvent(Core::MouseEvent(event.type, event.position, event.button, event.ctrl, event.alt, event.shift))) {
        return true;
    }
    
    if (event.button == Core::MouseButton::Left && bounds_.contains(event.position)) {
        int menuIndex = getMenuAt(event.position);
        if (menuIndex >= 0) {
            if (openMenuIndex_ == menuIndex) {
                hideMenu();
            } else {
                showMenu(menuIndex);
            }
            return true;
        }
    } else if (hasOpenMenu()) {
        hideMenu();
        return true;
    }
    
    return false;
}

void Menu::onFocus() {
    invalidate();
}

void Menu::onUnfocus() {
    hideMenu();
    invalidate();
}

void Menu::selectNext() {
    if (!menus_.empty()) {
        selectedIndex_ = (selectedIndex_ + 1) % static_cast<int>(menus_.size());
        if (hasOpenMenu()) {
            showMenu(selectedIndex_);
        } else {
            invalidate();
        }
    }
}

void Menu::selectPrevious() {
    if (!menus_.empty()) {
        selectedIndex_ = (selectedIndex_ - 1 + static_cast<int>(menus_.size())) % static_cast<int>(menus_.size());
        if (hasOpenMenu()) {
            showMenu(selectedIndex_);
        } else {
            invalidate();
        }
    }
}

void Menu::openSelectedMenu() {
    if (selectedIndex_ >= 0 && selectedIndex_ < static_cast<int>(menus_.size())) {
        showMenu(selectedIndex_);
    }
}

int Menu::getMenuAt(const Core::Point& point) const {
    if (!bounds_.contains(point)) return -1;
    
    int x = bounds_.position.x + 1;
    for (size_t i = 0; i < menus_.size(); ++i) {
        const MenuItem& menu = menus_[i];
        int menuWidth = static_cast<int>(menu.text.length()) + 2;
        
        if (point.x >= x && point.x < x + menuWidth) {
            return static_cast<int>(i);
        }
        
        x += menuWidth + 1;
        if (x >= bounds_.position.x + bounds_.size.width) break;
    }
    
    return -1;
}

void Menu::createDropdown(const MenuItem& menu) {
    int x = bounds_.position.x + 1;
    for (int i = 0; i < openMenuIndex_; ++i) {
        x += static_cast<int>(menus_[i].text.length()) + 3;
    }
    
    Core::Point dropdownPos(x, bounds_.position.y + 1);
    dropdown_ = std::make_shared<Dropdown>();
    dropdown_->setStyle(style_);
    
    for (const auto& item : menu.subItems) {
        DropdownItem dropItem;
        if (item.isSeparator) {
            dropItem = DropdownItem::separator();
        } else {
            dropItem = DropdownItem(item.text, item.shortcut, item.action);
            dropItem.enabled = item.enabled;
        }
        dropdown_->addItem(dropItem);
    }
    
    dropdown_->show(dropdownPos);
    addChild(dropdown_);
}

}