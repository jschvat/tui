#pragma once

#include "event.h"
#include "types.h"
#include <vector>
#include <memory>
#include <functional>
#include <algorithm>

namespace ModernTUI::Core {

// Forward declarations
class Screen;
class Component;
using ComponentPtr = std::shared_ptr<Component>;

class Component : public std::enable_shared_from_this<Component> {
public:
    Component(const Rect& bounds = {});
    virtual ~Component() = default;
    
    virtual void paint(Screen& screen);
    virtual bool handleEvent(const Event& event);
    virtual void layout();
    
    void setPosition(const Point& pos);
    void setSize(const Size& size);
    void setBounds(const Rect& bounds);
    void setVisible(bool visible);
    void setEnabled(bool enabled);
    void setFocused(bool focused);
    void setStyle(const Style& style);
    
    Point getPosition() const { return bounds_.position; }
    Size getSize() const { return bounds_.size; }
    Rect getBounds() const { return bounds_; }
    bool isVisible() const { return visible_; }
    bool isEnabled() const { return enabled_; }
    bool isFocused() const { return focused_; }
    bool canFocus() const { return canFocus_; }
    const Style& getStyle() const { return style_; }
    
    void addChild(ComponentPtr child);
    void removeChild(ComponentPtr child);
    const std::vector<ComponentPtr>& getChildren() const { return children_; }
    
    ComponentPtr getParent() const { return parent_.lock(); }
    void setParent(ComponentPtr parent) { parent_ = parent; }
    
    virtual void invalidate();
    bool needsRepaint() const { return needsRepaint_; }
    void setNeedsRepaint(bool needs) { needsRepaint_ = needs; }
    
    using EventHandler = std::function<bool(const Event&)>;
    void setEventHandler(EventHandler handler) { eventHandler_ = handler; }
    
    Point localToGlobal(const Point& local) const;
    Point globalToLocal(const Point& global) const;
    
protected:
    virtual void onPaint(Screen& /*screen*/) {}
    virtual bool onKeyPress(const KeyEvent& /*event*/) { return false; }
    virtual bool onMousePress(const MouseEvent& /*event*/) { return false; }
    virtual bool onMouseRelease(const MouseEvent& /*event*/) { return false; }
    virtual bool onMouseMove(const MouseEvent& /*event*/) { return false; }
    virtual void onResize(const ResizeEvent& /*event*/) {}
    virtual void onFocus() {}
    virtual void onUnfocus() {}
    
    Rect bounds_;
    Style style_;
    bool visible_ = true;
    bool enabled_ = true;
    bool focused_ = false;
    bool canFocus_ = false;
    bool needsRepaint_ = true;
    
    std::vector<ComponentPtr> children_;
    std::weak_ptr<Component> parent_;
    EventHandler eventHandler_;
};

}