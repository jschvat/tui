#pragma once

#include "../core/component.h"
#include <memory>

namespace ModernTUI::Layouts {

enum class LayoutDirection {
    Horizontal,
    Vertical
};

enum class Alignment {
    Start,
    Center,
    End,
    Fill
};

class Layout {
public:
    virtual ~Layout() = default;
    virtual void arrange(Core::Component* parent) = 0;
    
    void setMargin(int margin) { margin_ = margin; }
    int getMargin() const { return margin_; }
    
    void setPadding(int padding) { padding_ = padding; }
    int getPadding() const { return padding_; }
    
protected:
    int margin_ = 0;
    int padding_ = 2;
};

class LinearLayout : public Layout {
public:
    LinearLayout(LayoutDirection direction = LayoutDirection::Vertical);
    
    void arrange(Core::Component* parent) override;
    
    void setDirection(LayoutDirection direction) { direction_ = direction; }
    LayoutDirection getDirection() const { return direction_; }
    
    void setSpacing(int spacing) { spacing_ = spacing; }
    int getSpacing() const { return spacing_; }
    
    void setAlignment(Alignment alignment) { alignment_ = alignment; }
    Alignment getAlignment() const { return alignment_; }
    
private:
    LayoutDirection direction_;
    int spacing_ = 1;
    Alignment alignment_ = Alignment::Fill;
};

class GridLayout : public Layout {
public:
    GridLayout(int rows, int columns);
    
    void arrange(Core::Component* parent) override;
    
    void setRows(int rows) { rows_ = rows; }
    int getRows() const { return rows_; }
    
    void setColumns(int columns) { columns_ = columns; }
    int getColumns() const { return columns_; }
    
    void setSpacing(int spacing) { spacing_ = spacing; }
    int getSpacing() const { return spacing_; }
    
private:
    int rows_;
    int columns_;
    int spacing_ = 1;
};

class BorderLayout : public Layout {
public:
    enum class Region {
        North,
        South,
        East,
        West,
        Center
    };
    
    BorderLayout();
    
    void arrange(Core::Component* parent) override;
    
    void setComponent(Region region, std::shared_ptr<Core::Component> component);
    void removeComponent(Region region);
    
private:
    std::shared_ptr<Core::Component> components_[5];
};

class FlowLayout : public Layout {
public:
    FlowLayout(LayoutDirection direction = LayoutDirection::Horizontal);
    
    void arrange(Core::Component* parent) override;
    
    void setDirection(LayoutDirection direction) { direction_ = direction; }
    LayoutDirection getDirection() const { return direction_; }
    
    void setSpacing(int spacing) { spacing_ = spacing; }
    int getSpacing() const { return spacing_; }
    
    void setWrap(bool wrap) { wrap_ = wrap; }
    bool getWrap() const { return wrap_; }
    
private:
    LayoutDirection direction_;
    int spacing_ = 1;
    bool wrap_ = true;
};

}