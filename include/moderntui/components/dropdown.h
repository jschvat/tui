#pragma once

#include "../core/component.h"
#include <string>
#include <vector>
#include <functional>

namespace ModernTUI::Components {

struct DropdownItem {
    std::string text;
    std::string shortcut;
    bool enabled = true;
    bool isSeparator = false;
    std::function<void()> action;
    
    DropdownItem(const std::string& text = "", std::function<void()> action = nullptr)
        : text(text), action(action) {}
    
    DropdownItem(const std::string& text, const std::string& shortcut, std::function<void()> action = nullptr)
        : text(text), shortcut(shortcut), action(action) {}
    
    static DropdownItem separator() {
        DropdownItem item;
        item.isSeparator = true;
        return item;
    }
};

class Dropdown : public Core::Component {
public:
    Dropdown(const Core::Rect& bounds = {});
    
    void addItem(const DropdownItem& item);
    void insertItem(int index, const DropdownItem& item);
    void removeItem(int index);
    void clearItems();
    
    void show(const Core::Point& position);
    void hide();
    bool isVisible() const { return visible_ && shown_; }
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    void onFocus() override;
    void onUnfocus() override;
    
private:
    void selectNext();
    void selectPrevious();
    void executeSelectedItem();
    int getItemAt(const Core::Point& point) const;
    Core::Size calculateSize() const;
    
    std::vector<DropdownItem> items_;
    int selectedIndex_ = -1;
    bool shown_ = false;
};

}