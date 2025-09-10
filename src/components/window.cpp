#include "moderntui/components/window.h"
#include "moderntui/core/screen.h"
#include <algorithm>

namespace ModernTUI::Components {

Window::Window(const std::string& title, const Core::Rect& bounds) 
    : Component(bounds), title_(title) {
    canFocus_ = true;
    contentSize_ = bounds.size;
}

void Window::setTitle(const std::string& title) {
    if (title_ != title) {
        title_ = title;
        invalidate();
    }
}

void Window::setMovable(bool movable) {
    movable_ = movable;
}

void Window::setResizable(bool resizable) {
    resizable_ = resizable;
}

void Window::setModal(bool modal) {
    modal_ = modal;
}

void Window::setHorizontalScrollBar(bool enabled) {
    if (hScrollBar_ != enabled) {
        hScrollBar_ = enabled;
        updateScrollBars();
        invalidate();
    }
}

void Window::setVerticalScrollBar(bool enabled) {
    if (vScrollBar_ != enabled) {
        vScrollBar_ = enabled;
        updateScrollBars();
        invalidate();
    }
}

void Window::setScrollPosition(const Core::Point& pos) {
    Core::Point newPos = pos;
    
    Core::Rect clientArea = getClientArea();
    int maxScrollX = std::max(0, contentSize_.width - clientArea.size.width);
    int maxScrollY = std::max(0, contentSize_.height - clientArea.size.height);
    
    newPos.x = std::clamp(newPos.x, 0, maxScrollX);
    newPos.y = std::clamp(newPos.y, 0, maxScrollY);
    
    if (scrollPos_ != newPos) {
        scrollPos_ = newPos;
        updateScrollBars();
        invalidate();
    }
}

void Window::setContentSize(const Core::Size& size) {
    if (contentSize_ != size) {
        contentSize_ = size;
        updateScrollBars();
        invalidate();
    }
}

Core::Rect Window::getClientArea() const {
    int x = bounds_.position.x + 1;
    int y = bounds_.position.y + (title_.empty() ? 1 : 2);
    int width = bounds_.size.width - 2;
    int height = bounds_.size.height - (title_.empty() ? 2 : 3);
    
    if (vScrollBar_) width--;
    if (hScrollBar_) height--;
    
    return {x, y, std::max(0, width), std::max(0, height)};
}

Core::Rect Window::getContentArea() const {
    Core::Rect clientArea = getClientArea();
    return {scrollPos_.x, scrollPos_.y, contentSize_.width, contentSize_.height};
}

void Window::onPaint(Core::Screen& screen) {
    screen.drawRect(bounds_, style_);
    screen.drawBorder(bounds_, style_);
    
    if (!title_.empty()) {
        drawTitleBar(screen);
    }
    
    if (hScrollBar_ || vScrollBar_) {
        drawScrollBars(screen);
    }
    
    Core::Rect clientArea = getClientArea();
    screen.setClipRect(clientArea);
    
    for (auto& child : children_) {
        if (child->isVisible()) {
            Core::Rect childBounds = child->getBounds();
            childBounds.position = childBounds.position - scrollPos_;
            child->setBounds(childBounds);
            child->paint(screen);
        }
    }
    
    screen.clearClipRect();
}

bool Window::onKeyPress(const Core::KeyEvent& event) {
    if (event.key == Core::Key::ArrowUp && vScrollBar_) {
        setScrollPosition({scrollPos_.x, scrollPos_.y - 1});
        return true;
    } else if (event.key == Core::Key::ArrowDown && vScrollBar_) {
        setScrollPosition({scrollPos_.x, scrollPos_.y + 1});
        return true;
    } else if (event.key == Core::Key::ArrowLeft && hScrollBar_) {
        setScrollPosition({scrollPos_.x - 1, scrollPos_.y});
        return true;
    } else if (event.key == Core::Key::ArrowRight && hScrollBar_) {
        setScrollPosition({scrollPos_.x + 1, scrollPos_.y});
        return true;
    } else if (event.key == Core::Key::PageUp && vScrollBar_) {
        Core::Rect clientArea = getClientArea();
        setScrollPosition({scrollPos_.x, scrollPos_.y - clientArea.size.height});
        return true;
    } else if (event.key == Core::Key::PageDown && vScrollBar_) {
        Core::Rect clientArea = getClientArea();
        setScrollPosition({scrollPos_.x, scrollPos_.y + clientArea.size.height});
        return true;
    }
    
    return false;
}

bool Window::onMousePress(const Core::MouseEvent& event) {
    if (event.button == Core::MouseButton::Left) {
        if (isInTitleBar(event.position) && movable_) {
            dragging_ = true;
            dragStart_ = event.position;
            dragOffset_ = event.position - bounds_.position;
            return true;
        } else if (isInHScrollBar(event.position) || isInVScrollBar(event.position)) {
            handleScrollBarClick(event.position);
            return true;
        }
    }
    
    return false;
}

bool Window::onMouseRelease(const Core::MouseEvent& event) {
    if (dragging_ && event.button == Core::MouseButton::Left) {
        dragging_ = false;
        return true;
    }
    
    return false;
}

bool Window::onMouseMove(const Core::MouseEvent& event) {
    if (dragging_) {
        Core::Point newPos = event.position - dragOffset_;
        setPosition(newPos);
        return true;
    }
    
    return false;
}

void Window::onResize(const Core::ResizeEvent& event) {
    updateScrollBars();
}

void Window::drawTitleBar(Core::Screen& screen) {
    if (title_.empty()) return;
    
    Core::Rect titleRect(bounds_.position.x + 1, bounds_.position.y, bounds_.size.width - 2, 1);
    
    Core::Style titleStyle = style_;
    if (focused_) {
        titleStyle.reverse = true;
    }
    
    screen.drawRect(titleRect, titleStyle, ' ');
    
    if (!title_.empty() && titleRect.size.width > 2) {
        int titleWidth = std::min(static_cast<int>(title_.length()), titleRect.size.width - 2);
        int x = titleRect.position.x + 1;
        std::string displayTitle = title_.substr(0, titleWidth);
        screen.setText(x, titleRect.position.y, displayTitle, titleStyle);
    }
}

void Window::drawScrollBars(Core::Screen& screen) {
    if (vScrollBar_) {
        int x = bounds_.position.x + bounds_.size.width - 1;
        int y = bounds_.position.y + (title_.empty() ? 1 : 2);
        int height = bounds_.size.height - (title_.empty() ? 2 : 3) - (hScrollBar_ ? 1 : 0);
        
        for (int i = 0; i < height; ++i) {
            char ch = (i == vScrollThumb_) ? '#' : '|';
            screen.setCell(x, y + i, ch, style_);
        }
    }
    
    if (hScrollBar_) {
        int x = bounds_.position.x + 1;
        int y = bounds_.position.y + bounds_.size.height - 1;
        int width = bounds_.size.width - 2 - (vScrollBar_ ? 1 : 0);
        
        for (int i = 0; i < width; ++i) {
            char ch = (i == hScrollThumb_) ? '#' : '-';
            screen.setCell(x + i, y, ch, style_);
        }
    }
}

void Window::updateScrollBars() {
    Core::Rect clientArea = getClientArea();
    
    if (vScrollBar_ && contentSize_.height > 0) {
        int trackHeight = clientArea.size.height;
        if (trackHeight > 0) {
            vScrollTrack_ = trackHeight;
            int thumbPos = (scrollPos_.y * trackHeight) / contentSize_.height;
            vScrollThumb_ = std::clamp(thumbPos, 0, trackHeight - 1);
        }
    }
    
    if (hScrollBar_ && contentSize_.width > 0) {
        int trackWidth = clientArea.size.width;
        if (trackWidth > 0) {
            hScrollTrack_ = trackWidth;
            int thumbPos = (scrollPos_.x * trackWidth) / contentSize_.width;
            hScrollThumb_ = std::clamp(thumbPos, 0, trackWidth - 1);
        }
    }
}

bool Window::isInTitleBar(const Core::Point& point) const {
    if (title_.empty()) return false;
    
    Core::Rect titleRect(bounds_.position.x + 1, bounds_.position.y, bounds_.size.width - 2, 1);
    return titleRect.contains(point);
}

bool Window::isInHScrollBar(const Core::Point& point) const {
    if (!hScrollBar_) return false;
    
    int x = bounds_.position.x + 1;
    int y = bounds_.position.y + bounds_.size.height - 1;
    int width = bounds_.size.width - 2 - (vScrollBar_ ? 1 : 0);
    
    Core::Rect scrollRect(x, y, width, 1);
    return scrollRect.contains(point);
}

bool Window::isInVScrollBar(const Core::Point& point) const {
    if (!vScrollBar_) return false;
    
    int x = bounds_.position.x + bounds_.size.width - 1;
    int y = bounds_.position.y + (title_.empty() ? 1 : 2);
    int height = bounds_.size.height - (title_.empty() ? 2 : 3) - (hScrollBar_ ? 1 : 0);
    
    Core::Rect scrollRect(x, y, 1, height);
    return scrollRect.contains(point);
}

void Window::handleScrollBarClick(const Core::Point& point) {
    if (isInVScrollBar(point)) {
        int y = point.y - bounds_.position.y - (title_.empty() ? 1 : 2);
        if (y < vScrollThumb_) {
            setScrollPosition({scrollPos_.x, scrollPos_.y - 5});
        } else if (y > vScrollThumb_) {
            setScrollPosition({scrollPos_.x, scrollPos_.y + 5});
        }
    } else if (isInHScrollBar(point)) {
        int x = point.x - bounds_.position.x - 1;
        if (x < hScrollThumb_) {
            setScrollPosition({scrollPos_.x - 5, scrollPos_.y});
        } else if (x > hScrollThumb_) {
            setScrollPosition({scrollPos_.x + 5, scrollPos_.y});
        }
    }
}

}