#include "moderntui/core/component.h"
#include "moderntui/core/screen.h"

namespace ModernTUI::Core {

Component::Component(const Rect& bounds) : bounds_(bounds) {
    style_.foreground = Color::Default;
    style_.background = Color::Default;
}

void Component::paint(Screen& screen) {
    if (!visible_) return;
    
    screen.setClipRect(bounds_);
    onPaint(screen);
    
    for (auto& child : children_) {
        if (child->isVisible()) {
            child->paint(screen);
        }
    }
    
    needsRepaint_ = false;
    screen.clearClipRect();
}

bool Component::handleEvent(const Event& event) {
    if (!visible_ || !enabled_) return false;
    
    if (eventHandler_ && eventHandler_(event)) {
        return true;
    }
    
    switch (event.type) {
        case EventType::KeyPress:
            if (focused_ && onKeyPress(static_cast<const KeyEvent&>(event))) {
                return true;
            }
            break;
        case EventType::MousePress:
            if (onMousePress(static_cast<const MouseEvent&>(event))) {
                return true;
            }
            break;
        case EventType::MouseRelease:
            if (onMouseRelease(static_cast<const MouseEvent&>(event))) {
                return true;
            }
            break;
        case EventType::MouseMove:
            if (onMouseMove(static_cast<const MouseEvent&>(event))) {
                return true;
            }
            break;
        case EventType::Resize:
            onResize(static_cast<const ResizeEvent&>(event));
            break;
        case EventType::Focus:
            focused_ = true;
            onFocus();
            break;
        case EventType::Unfocus:
            focused_ = false;
            onUnfocus();
            break;
        default:
            break;
    }
    
    for (auto it = children_.rbegin(); it != children_.rend(); ++it) {
        if ((*it)->handleEvent(event)) {
            return true;
        }
    }
    
    return false;
}

void Component::layout() {
    for (auto& child : children_) {
        child->layout();
    }
}

void Component::setPosition(const Point& pos) {
    if (bounds_.position != pos) {
        bounds_.position = pos;
        invalidate();
    }
}

void Component::setSize(const Size& size) {
    if (bounds_.size != size) {
        bounds_.size = size;
        invalidate();
        layout();
    }
}

void Component::setBounds(const Rect& bounds) {
    if (bounds_ != bounds) {
        bounds_ = bounds;
        invalidate();
        layout();
    }
}

void Component::setVisible(bool visible) {
    if (visible_ != visible) {
        visible_ = visible;
        invalidate();
    }
}

void Component::setEnabled(bool enabled) {
    enabled_ = enabled;
}

void Component::setFocused(bool focused) {
    if (focused_ != focused && canFocus_) {
        focused_ = focused;
        if (focused_) {
            onFocus();
        } else {
            onUnfocus();
        }
        invalidate();
    }
}

void Component::setStyle(const Style& style) {
    style_ = style;
    invalidate();
}

void Component::addChild(ComponentPtr child) {
    child->setParent(shared_from_this());
    children_.push_back(child);
    invalidate();
}

void Component::removeChild(ComponentPtr child) {
    auto it = std::find(children_.begin(), children_.end(), child);
    if (it != children_.end()) {
        (*it)->setParent(nullptr);
        children_.erase(it);
        invalidate();
    }
}

void Component::invalidate() {
    needsRepaint_ = true;
    if (auto parent = parent_.lock()) {
        parent->invalidate();
    }
}

Point Component::localToGlobal(const Point& local) const {
    Point global = local + bounds_.position;
    if (auto parent = parent_.lock()) {
        global = parent->localToGlobal(global);
    }
    return global;
}

Point Component::globalToLocal(const Point& global) const {
    Point local = global;
    if (auto parent = parent_.lock()) {
        local = parent->globalToLocal(local);
    }
    return local - bounds_.position;
}

}