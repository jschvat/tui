#pragma once

#include "../core/component.h"
#include <string>
#include <vector>
#include <functional>

namespace ModernTUI::Components {

class ComboBox : public Core::Component {
public:
    using SelectionChangedHandler = std::function<void(int, const std::string&)>;
    
    ComboBox(const Core::Rect& bounds = {});
    
    void addItem(const std::string& item);
    void insertItem(int index, const std::string& item);
    void removeItem(int index);
    void clearItems();
    
    void setSelectedIndex(int index);
    int getSelectedIndex() const { return selectedIndex_; }
    
    std::string getSelectedText() const;
    std::vector<std::string> getItems() const { return items_; }
    
    void setSelectionChangedHandler(SelectionChangedHandler handler);
    
    void setDroppedDown(bool dropped);
    bool isDroppedDown() const { return droppedDown_; }
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    void onFocus() override;
    void onUnfocus() override;
    
private:
    void drawDropdown(Core::Screen& screen);
    void selectNext();
    void selectPrevious();
    Core::Rect getDropdownRect() const;
    bool isInDropdown(const Core::Point& point) const;
    int getDropdownItemAt(const Core::Point& point) const;
    
    std::vector<std::string> items_;
    int selectedIndex_ = -1;
    int highlightedIndex_ = -1;
    bool droppedDown_ = false;
    SelectionChangedHandler selectionChangedHandler_;
    int maxDropdownHeight_ = 10;
};

}