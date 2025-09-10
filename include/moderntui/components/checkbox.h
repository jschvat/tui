#pragma once

#include "../core/component.h"
#include <string>
#include <functional>

namespace ModernTUI::Components {

class CheckBox : public Core::Component {
public:
    using CheckedChangedHandler = std::function<void(bool)>;
    
    CheckBox(const std::string& text = "", bool checked = false, const Core::Rect& bounds = {});
    
    void setText(const std::string& text);
    std::string getText() const { return text_; }
    
    void setChecked(bool checked);
    bool isChecked() const { return checked_; }
    
    void setCheckedChangedHandler(CheckedChangedHandler handler);
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    void onFocus() override;
    void onUnfocus() override;
    
private:
    void toggleChecked();
    
    std::string text_;
    bool checked_ = false;
    CheckedChangedHandler checkedChangedHandler_;
};

}