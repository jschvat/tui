#pragma once

#include "../core/component.h"
#include <string>

namespace ModernTUI::Components {

class Panel : public Core::Component {
public:
    Panel(const Core::Rect& bounds = {});
    
    void setBorder(bool border);
    bool hasBorder() const { return border_; }
    
    void setTitle(const std::string& title);
    std::string getTitle() const { return title_; }
    
protected:
    void onPaint(Core::Screen& screen) override;
    
private:
    bool border_ = false;
    std::string title_;
};

}