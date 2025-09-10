#include "moderntui/components/panel.h"
#include "moderntui/core/screen.h"

namespace ModernTUI::Components {

Panel::Panel(const Core::Rect& bounds) : Component(bounds) {
    canFocus_ = false;
}

void Panel::setBorder(bool border) {
    if (border_ != border) {
        border_ = border;
        invalidate();
    }
}

void Panel::setTitle(const std::string& title) {
    if (title_ != title) {
        title_ = title;
        invalidate();
    }
}

void Panel::onPaint(Core::Screen& screen) {
    screen.drawRect(bounds_, style_);
    
    if (border_ && bounds_.size.width > 1 && bounds_.size.height > 1) {
        screen.drawBorder(bounds_, style_);
        
        if (!title_.empty() && bounds_.size.width > 4) {
            int titleWidth = static_cast<int>(title_.length());
            int maxTitleWidth = bounds_.size.width - 4;
            
            if (titleWidth > maxTitleWidth) {
                titleWidth = maxTitleWidth;
            }
            
            int x = bounds_.position.x + 2;
            int y = bounds_.position.y;
            
            std::string displayTitle = title_.substr(0, titleWidth);
            screen.setText(x, y, " " + displayTitle + " ", style_);
        }
    }
}

}