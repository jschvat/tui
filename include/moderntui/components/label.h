#pragma once

#include "../core/component.h"
#include <string>

namespace ModernTUI::Components {

enum class TextAlign {
    Left,
    Center,
    Right
};

class Label : public Core::Component {
public:
    Label(const std::string& text = "", const Core::Rect& bounds = {});
    
    void setText(const std::string& text);
    std::string getText() const { return text_; }
    
    void setTextAlign(TextAlign align);
    TextAlign getTextAlign() const { return textAlign_; }
    
    void setWordWrap(bool wrap);
    bool getWordWrap() const { return wordWrap_; }
    
protected:
    void onPaint(Core::Screen& screen) override;
    
private:
    void wrapText(int width);
    int getAlignedX(int lineWidth, int containerWidth) const;
    
    std::string text_;
    std::vector<std::string> lines_;
    TextAlign textAlign_ = TextAlign::Left;
    bool wordWrap_ = false;
    bool textChanged_ = true;
};

}