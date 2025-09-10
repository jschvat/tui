#pragma once

#include "../core/component.h"
#include <string>
#include <functional>

namespace ModernTUI::Components {

class Button : public Core::Component {
public:
    using ClickHandler = std::function<void()>;
    
    Button(const std::string& text = "", const Core::Rect& bounds = {});
    
    void setText(const std::string& text);
    std::string getText() const { return text_; }
    
    void setClickHandler(ClickHandler handler);
    
    void setPressed(bool pressed);
    bool isPressed() const { return pressed_; }
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    bool onMouseRelease(const Core::MouseEvent& event) override;
    void onFocus() override;
    void onUnfocus() override;
    
private:
    void click();
    Core::Style getButtonStyle() const;
    
    std::string text_;
    ClickHandler clickHandler_;
    bool pressed_ = false;
    bool mousePressed_ = false;
};

}