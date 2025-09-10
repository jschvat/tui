#pragma once

#include "../core/component.h"
#include "dropdown.h"
#include <string>
#include <vector>
#include <memory>

namespace ModernTUI::Components {

struct MenuItem {
    std::string text;
    std::string shortcut;
    bool enabled = true;
    bool isSeparator = false;
    std::function<void()> action;
    std::vector<MenuItem> subItems;
    
    MenuItem(const std::string& text = "", std::function<void()> action = nullptr)
        : text(text), action(action) {}
    
    MenuItem(const std::string& text, const std::string& shortcut, std::function<void()> action = nullptr)
        : text(text), shortcut(shortcut), action(action) {}
    
    static MenuItem separator() {
        MenuItem item;
        item.isSeparator = true;
        return item;
    }
};

class Menu : public Core::Component {
public:
    Menu(const Core::Rect& bounds = {});
    
    void addMenu(const MenuItem& menu);
    void clearMenus();
    
    void showMenu(int index);
    void hideMenu();
    bool hasOpenMenu() const { return openMenuIndex_ >= 0; }
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    void onFocus() override;
    void onUnfocus() override;
    
private:
    void selectNext();
    void selectPrevious();
    void openSelectedMenu();
    int getMenuAt(const Core::Point& point) const;
    void createDropdown(const MenuItem& menu);
    
    std::vector<MenuItem> menus_;
    int selectedIndex_ = 0;
    int openMenuIndex_ = -1;
    std::shared_ptr<Dropdown> dropdown_;
};

}