#pragma once

#include "../core/component.h"
#include <string>
#include <functional>

namespace ModernTUI::Components {

class TextField : public Core::Component {
public:
    using TextChangedHandler = std::function<void(const std::string&)>;
    
    TextField(const std::string& text = "", const Core::Rect& bounds = {});
    
    void setText(const std::string& text);
    std::string getText() const { return text_; }
    
    void setPlaceholder(const std::string& placeholder);
    std::string getPlaceholder() const { return placeholder_; }
    
    void setPasswordMode(bool password);
    bool isPasswordMode() const { return passwordMode_; }
    
    void setMaxLength(int maxLength);
    int getMaxLength() const { return maxLength_; }
    
    void setReadOnly(bool readOnly);
    bool isReadOnly() const { return readOnly_; }
    
    void setTextChangedHandler(TextChangedHandler handler);
    
    void setCursorPosition(int position);
    int getCursorPosition() const { return cursorPos_; }
    
    void selectAll();
    void clearSelection();
    bool hasSelection() const { return selectionStart_ != selectionEnd_; }
    std::string getSelectedText() const;
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    bool onMouseMove(const Core::MouseEvent& event) override;
    void onFocus() override;
    void onUnfocus() override;
    
private:
    void insertText(const std::string& text);
    void deleteSelection();
    void moveCursor(int delta);
    void updateScrollOffset();
    int getVisibleCursorPosition() const;
    std::string getDisplayText() const;
    void normalizeSelection();
    
    std::string text_;
    std::string placeholder_;
    bool passwordMode_ = false;
    int maxLength_ = -1;
    bool readOnly_ = false;
    
    int cursorPos_ = 0;
    int scrollOffset_ = 0;
    int selectionStart_ = 0;
    int selectionEnd_ = 0;
    
    TextChangedHandler textChangedHandler_;
};

}