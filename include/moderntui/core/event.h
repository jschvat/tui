#pragma once

#include <memory>

namespace ModernTUI::Core {

enum class EventType {
    KeyPress,
    MousePress,
    MouseRelease,
    MouseMove,
    MouseWheel,
    Resize,
    Focus,
    Unfocus,
    Paint,
    Custom
};

enum class MouseButton {
    Left = 0,
    Right = 1,
    Middle = 2,
    WheelUp = 3,
    WheelDown = 4
};

enum class Key {
    None = 0,
    Tab = 9,
    Enter = 13,
    Escape = 27,
    Space = 32,
    Backspace = 127,
    ArrowUp = 256,
    ArrowDown,
    ArrowLeft,
    ArrowRight,
    Home,
    End,
    PageUp,
    PageDown,
    Delete,
    Insert,
    F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12
};

struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    Point operator+(const Point& other) const { return {x + other.x, y + other.y}; }
    Point operator-(const Point& other) const { return {x - other.x, y - other.y}; }
    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
    bool operator!=(const Point& other) const { return !(*this == other); }
};

struct Size {
    int width, height;
    Size(int w = 0, int h = 0) : width(w), height(h) {}
    bool operator==(const Size& other) const { return width == other.width && height == other.height; }
    bool operator!=(const Size& other) const { return !(*this == other); }
};

struct Rect {
    Point position;
    Size size;
    
    Rect(int x = 0, int y = 0, int w = 0, int h = 0) : position(x, y), size(w, h) {}
    Rect(const Point& pos, const Size& sz) : position(pos), size(sz) {}
    
    int left() const { return position.x; }
    int top() const { return position.y; }
    int right() const { return position.x + size.width - 1; }
    int bottom() const { return position.y + size.height - 1; }
    
    bool contains(const Point& point) const {
        return point.x >= position.x && point.x < position.x + size.width &&
               point.y >= position.y && point.y < position.y + size.height;
    }
    
    bool operator==(const Rect& other) const {
        return position == other.position && size == other.size;
    }
    
    bool operator!=(const Rect& other) const {
        return !(*this == other);
    }
};

class Event {
public:
    EventType type;
    bool handled = false;
    
    Event(EventType t) : type(t) {}
    virtual ~Event() = default;
};

class KeyEvent : public Event {
public:
    Key key;
    char character;
    bool ctrl, alt, shift;
    
    KeyEvent(Key k, char c = 0, bool ctrl = false, bool alt = false, bool shift = false)
        : Event(EventType::KeyPress), key(k), character(c), ctrl(ctrl), alt(alt), shift(shift) {}
};

class MouseEvent : public Event {
public:
    Point position;
    MouseButton button;
    bool ctrl, alt, shift;
    
    MouseEvent(EventType type, const Point& pos, MouseButton btn = MouseButton::Left,
               bool ctrl = false, bool alt = false, bool shift = false)
        : Event(type), position(pos), button(btn), ctrl(ctrl), alt(alt), shift(shift) {}
};

class ResizeEvent : public Event {
public:
    Size newSize;
    
    ResizeEvent(const Size& size) : Event(EventType::Resize), newSize(size) {}
};

using EventPtr = std::unique_ptr<Event>;

}