#pragma once

#include "screen.h"
#include "terminal.h"
#include "component.h"
#include <memory>
#include <stack>

namespace ModernTUI::Core {

class Application {
public:
    Application();
    ~Application();
    
    bool initialize();
    void shutdown();
    int run();
    void quit(int exitCode = 0);
    
    void setMainComponent(ComponentPtr component);
    ComponentPtr getMainComponent() const { return mainComponent_; }
    
    void pushModal(ComponentPtr modal);
    void popModal();
    ComponentPtr getCurrentModal() const;
    
    Screen& getScreen() { return screen_; }
    Terminal& getTerminal() { return terminal_; }
    
    static Application* instance() { return instance_; }
    
    void invalidateRect(const Rect& rect);
    void invalidateAll();
    void processEvents();
    void paint();
    
    ComponentPtr getFocusedComponent() const { return focusedComponent_; }
    void setFocusedComponent(ComponentPtr component);
    void focusNext();
    void focusPrevious();
    
private:
    void handleEvent(EventPtr event);
    void handleResize(const ResizeEvent& event);
    ComponentPtr findComponentAt(const Point& point, ComponentPtr root);
    void collectFocusableComponents(ComponentPtr component, std::vector<ComponentPtr>& focusable);
    
    static Application* instance_;
    
    Screen screen_;
    Terminal terminal_;
    ComponentPtr mainComponent_;
    std::stack<ComponentPtr> modalStack_;
    ComponentPtr focusedComponent_;
    
    bool initialized_ = false;
    bool running_ = false;
    int exitCode_ = 0;
    
    std::vector<Rect> invalidRects_;
    bool fullRepaint_ = true;
};

}