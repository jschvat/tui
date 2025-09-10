#include "moderntui/layouts/layout.h"
#include <algorithm>

namespace ModernTUI::Layouts {

LinearLayout::LinearLayout(LayoutDirection direction) : direction_(direction) {
}

void LinearLayout::arrange(Core::Component* parent) {
    if (!parent) return;
    
    const auto& children = parent->getChildren();
    if (children.empty()) return;
    
    Core::Rect parentBounds = parent->getBounds();
    int contentX = parentBounds.position.x + padding_;
    int contentY = parentBounds.position.y + padding_;
    int contentWidth = parentBounds.size.width - 2 * padding_;
    int contentHeight = parentBounds.size.height - 2 * padding_;
    
    if (direction_ == LayoutDirection::Vertical) {
        int totalSpacing = (static_cast<int>(children.size()) - 1) * spacing_;
        int availableHeight = contentHeight - totalSpacing;
        int itemHeight = availableHeight / static_cast<int>(children.size());
        
        int y = contentY;
        for (const auto& child : children) {
            int x = contentX;
            int width = contentWidth;
            int height = itemHeight;
            
            switch (alignment_) {
                case Alignment::Center:
                    x = contentX + (contentWidth - width) / 2;
                    break;
                case Alignment::End:
                    x = contentX + contentWidth - width;
                    break;
                case Alignment::Fill:
                    width = contentWidth;
                    break;
                case Alignment::Start:
                default:
                    break;
            }
            
            child->setBounds({x, y, width, height});
            y += height + spacing_;
        }
    } else {
        int totalSpacing = (static_cast<int>(children.size()) - 1) * spacing_;
        int availableWidth = contentWidth - totalSpacing;
        int itemWidth = availableWidth / static_cast<int>(children.size());
        
        int x = contentX;
        for (const auto& child : children) {
            int y = contentY;
            int width = itemWidth;
            int height = contentHeight;
            
            switch (alignment_) {
                case Alignment::Center:
                    y = contentY + (contentHeight - height) / 2;
                    break;
                case Alignment::End:
                    y = contentY + contentHeight - height;
                    break;
                case Alignment::Fill:
                    height = contentHeight;
                    break;
                case Alignment::Start:
                default:
                    break;
            }
            
            child->setBounds({x, y, width, height});
            x += width + spacing_;
        }
    }
}

GridLayout::GridLayout(int rows, int columns) : rows_(rows), columns_(columns) {
}

void GridLayout::arrange(Core::Component* parent) {
    if (!parent) return;
    
    const auto& children = parent->getChildren();
    if (children.empty()) return;
    
    Core::Rect parentBounds = parent->getBounds();
    int contentX = parentBounds.position.x + padding_;
    int contentY = parentBounds.position.y + padding_;
    int contentWidth = parentBounds.size.width - 2 * padding_;
    int contentHeight = parentBounds.size.height - 2 * padding_;
    
    int totalHSpacing = (columns_ - 1) * spacing_;
    int totalVSpacing = (rows_ - 1) * spacing_;
    int cellWidth = (contentWidth - totalHSpacing) / columns_;
    int cellHeight = (contentHeight - totalVSpacing) / rows_;
    
    int childIndex = 0;
    for (int row = 0; row < rows_ && childIndex < static_cast<int>(children.size()); ++row) {
        for (int col = 0; col < columns_ && childIndex < static_cast<int>(children.size()); ++col) {
            int x = contentX + col * (cellWidth + spacing_);
            int y = contentY + row * (cellHeight + spacing_);
            
            children[childIndex]->setBounds({x, y, cellWidth, cellHeight});
            ++childIndex;
        }
    }
}

BorderLayout::BorderLayout() {
    for (int i = 0; i < 5; ++i) {
        components_[i] = nullptr;
    }
}

void BorderLayout::arrange(Core::Component* parent) {
    if (!parent) return;
    
    Core::Rect parentBounds = parent->getBounds();
    int contentX = parentBounds.position.x + padding_;
    int contentY = parentBounds.position.y + padding_;
    int contentWidth = parentBounds.size.width - 2 * padding_;
    int contentHeight = parentBounds.size.height - 2 * padding_;
    
    int northHeight = 0, southHeight = 0, eastWidth = 0, westWidth = 0;
    
    if (components_[static_cast<int>(Region::North)]) {
        northHeight = components_[static_cast<int>(Region::North)]->getBounds().size.height;
        components_[static_cast<int>(Region::North)]->setBounds({contentX, contentY, contentWidth, northHeight});
    }
    
    if (components_[static_cast<int>(Region::South)]) {
        southHeight = components_[static_cast<int>(Region::South)]->getBounds().size.height;
        components_[static_cast<int>(Region::South)]->setBounds({contentX, contentY + contentHeight - southHeight, contentWidth, southHeight});
    }
    
    if (components_[static_cast<int>(Region::West)]) {
        westWidth = components_[static_cast<int>(Region::West)]->getBounds().size.width;
        components_[static_cast<int>(Region::West)]->setBounds({contentX, contentY + northHeight, westWidth, contentHeight - northHeight - southHeight});
    }
    
    if (components_[static_cast<int>(Region::East)]) {
        eastWidth = components_[static_cast<int>(Region::East)]->getBounds().size.width;
        components_[static_cast<int>(Region::East)]->setBounds({contentX + contentWidth - eastWidth, contentY + northHeight, eastWidth, contentHeight - northHeight - southHeight});
    }
    
    if (components_[static_cast<int>(Region::Center)]) {
        int centerX = contentX + westWidth;
        int centerY = contentY + northHeight;
        int centerWidth = contentWidth - westWidth - eastWidth;
        int centerHeight = contentHeight - northHeight - southHeight;
        components_[static_cast<int>(Region::Center)]->setBounds({centerX, centerY, centerWidth, centerHeight});
    }
}

void BorderLayout::setComponent(Region region, std::shared_ptr<Core::Component> component) {
    components_[static_cast<int>(region)] = component;
}

void BorderLayout::removeComponent(Region region) {
    components_[static_cast<int>(region)] = nullptr;
}

FlowLayout::FlowLayout(LayoutDirection direction) : direction_(direction), wrap_(true) {
}

void FlowLayout::arrange(Core::Component* parent) {
    if (!parent) return;
    
    const auto& children = parent->getChildren();
    if (children.empty()) return;
    
    Core::Rect parentBounds = parent->getBounds();
    int contentX = parentBounds.position.x + padding_;
    int contentY = parentBounds.position.y + padding_;
    int contentWidth = parentBounds.size.width - 2 * padding_;
    int contentHeight = parentBounds.size.height - 2 * padding_;
    
    if (direction_ == LayoutDirection::Horizontal) {
        int x = contentX;
        int y = contentY;
        int maxRowHeight = 0;
        
        for (const auto& child : children) {
            Core::Size childSize = child->getBounds().size;
            
            if (wrap_ && x + childSize.width > contentX + contentWidth && x > contentX) {
                x = contentX;
                y += maxRowHeight + spacing_;
                maxRowHeight = 0;
            }
            
            child->setBounds({x, y, childSize.width, childSize.height});
            x += childSize.width + spacing_;
            maxRowHeight = std::max(maxRowHeight, childSize.height);
        }
    } else {
        int x = contentX;
        int y = contentY;
        int maxColWidth = 0;
        
        for (const auto& child : children) {
            Core::Size childSize = child->getBounds().size;
            
            if (wrap_ && y + childSize.height > contentY + contentHeight && y > contentY) {
                y = contentY;
                x += maxColWidth + spacing_;
                maxColWidth = 0;
            }
            
            child->setBounds({x, y, childSize.width, childSize.height});
            y += childSize.height + spacing_;
            maxColWidth = std::max(maxColWidth, childSize.width);
        }
    }
}

}