#pragma once

#include "../core/component.h"
#include <string>

namespace ModernTUI::Components {

class Window : public Core::Component {
public:
    Window(const std::string& title = "", const Core::Rect& bounds = {});
    
    void setTitle(const std::string& title);
    std::string getTitle() const { return title_; }
    
    void setMovable(bool movable);
    bool isMovable() const { return movable_; }
    
    void setResizable(bool resizable);
    bool isResizable() const { return resizable_; }
    
    void setModal(bool modal);
    bool isModal() const { return modal_; }
    
    void setHorizontalScrollBar(bool enabled);
    bool hasHorizontalScrollBar() const { return hScrollBar_; }
    
    void setVerticalScrollBar(bool enabled);
    bool hasVerticalScrollBar() const { return vScrollBar_; }
    
    void setScrollPosition(const Core::Point& pos);
    Core::Point getScrollPosition() const { return scrollPos_; }
    
    void setContentSize(const Core::Size& size);
    Core::Size getContentSize() const { return contentSize_; }
    
    Core::Rect getClientArea() const;
    Core::Rect getContentArea() const;
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    bool onMouseRelease(const Core::MouseEvent& event) override;
    bool onMouseMove(const Core::MouseEvent& event) override;
    void onResize(const Core::ResizeEvent& event) override;
    
private:
    void drawTitleBar(Core::Screen& screen);
    void drawScrollBars(Core::Screen& screen);
    void updateScrollBars();
    bool isInTitleBar(const Core::Point& point) const;
    bool isInHScrollBar(const Core::Point& point) const;
    bool isInVScrollBar(const Core::Point& point) const;
    void handleScrollBarClick(const Core::Point& point);
    
    std::string title_;
    bool movable_ = true;
    bool resizable_ = false;
    bool modal_ = false;
    bool hScrollBar_ = false;
    bool vScrollBar_ = false;
    
    Core::Point scrollPos_{0, 0};
    Core::Size contentSize_{0, 0};
    
    bool dragging_ = false;
    Core::Point dragStart_;
    Core::Point dragOffset_;
    
    int hScrollThumb_ = 0;
    int vScrollThumb_ = 0;
    int hScrollTrack_ = 0;
    int vScrollTrack_ = 0;
};

}