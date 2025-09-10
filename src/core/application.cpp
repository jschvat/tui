#include "moderntui/core/application.h"
#include <algorithm>
#include <thread>
#include <chrono>

namespace ModernTUI::Core {

Application* Application::instance_ = nullptr;

Application::Application() : screen_(terminal_) {
    instance_ = this;
}

Application::~Application() {
    shutdown();
    if (instance_ == this) {
        instance_ = nullptr;
    }
}

bool Application::initialize() {
    if (initialized_) return true;
    
    if (!terminal_.initialize()) {
        return false;
    }
    
    Size termSize = terminal_.getSize();
    screen_.resize(termSize);
    
    terminal_.hideCursor();
    
    terminal_.setEventCallback([this](EventPtr event) {
        handleEvent(std::move(event));
    });
    
    terminal_.startEventLoop();
    
    initialized_ = true;
    invalidateAll();  // Ensure initial paint
    return true;
}

void Application::shutdown() {
    if (!initialized_) return;
    
    terminal_.shutdown();
    initialized_ = false;
}

int Application::run() {
    if (!initialize()) {
        return -1;
    }
    
    running_ = true;
    
    while (running_) {
        processEvents();
        paint();
        
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    
    return exitCode_;
}

void Application::quit(int exitCode) {
    exitCode_ = exitCode;
    running_ = false;
}

void Application::setMainComponent(ComponentPtr component) {
    mainComponent_ = component;
    if (component) {
        component->setBounds({0, 0, screen_.getSize().width, screen_.getSize().height});
    }
    invalidateAll();
}

void Application::pushModal(ComponentPtr modal) {
    modalStack_.push(modal);
    invalidateAll();
}

void Application::popModal() {
    if (!modalStack_.empty()) {
        modalStack_.pop();
        invalidateAll();
    }
}

ComponentPtr Application::getCurrentModal() const {
    return modalStack_.empty() ? nullptr : modalStack_.top();
}

void Application::invalidateRect(const Rect& rect) {
    invalidRects_.push_back(rect);
}

void Application::invalidateAll() {
    fullRepaint_ = true;
    invalidRects_.clear();
}

void Application::processEvents() {
}

void Application::paint() {
    if (fullRepaint_ || !invalidRects_.empty()) {
        screen_.clear();
        screen_.drawDesktop();
        
        if (mainComponent_) {
            mainComponent_->paint(screen_);
        }
        
        if (!modalStack_.empty()) {
            modalStack_.top()->paint(screen_);
        }
        
        fullRepaint_ = false;
        invalidRects_.clear();
    }
    
    screen_.refresh();
}

void Application::handleEvent(EventPtr event) {
    if (!event) return;
    
    if (event->type == EventType::Resize) {
        handleResize(static_cast<const ResizeEvent&>(*event));
        return;
    }
    
    // Handle global keyboard shortcuts
    if (event->type == EventType::KeyPress) {
        const KeyEvent& keyEvent = static_cast<const KeyEvent&>(*event);
        if (keyEvent.key == Key::Escape || 
            (keyEvent.character == 'c' && keyEvent.key == Key::None)) { // Ctrl+C approximation
            quit();
            return;
        }
    }
    
    ComponentPtr targetComponent = nullptr;
    
    if (!modalStack_.empty()) {
        targetComponent = modalStack_.top();
    } else if (mainComponent_) {
        targetComponent = mainComponent_;
    }
    
    if (event->type == EventType::MousePress || event->type == EventType::MouseRelease || event->type == EventType::MouseMove) {
        const MouseEvent& mouseEvent = static_cast<const MouseEvent&>(*event);
        ComponentPtr component = findComponentAt(mouseEvent.position, targetComponent);
        
        if (component && event->type == EventType::MousePress) {
            setFocusedComponent(component);
        }
        
        if (component) {
            component->handleEvent(*event);
        }
    } else if (event->type == EventType::KeyPress) {
        if (focusedComponent_) {
            focusedComponent_->handleEvent(*event);
        } else if (targetComponent) {
            targetComponent->handleEvent(*event);
        }
    }
}

void Application::handleResize(const ResizeEvent& event) {
    screen_.resize(event.newSize);
    
    if (mainComponent_) {
        mainComponent_->setBounds({0, 0, event.newSize.width, event.newSize.height});
    }
    
    invalidateAll();
}

ComponentPtr Application::findComponentAt(const Point& point, ComponentPtr root) {
    if (!root || !root->isVisible() || !root->getBounds().contains(point)) {
        return nullptr;
    }
    
    Point localPoint = root->globalToLocal(point);
    
    for (auto it = root->getChildren().rbegin(); it != root->getChildren().rend(); ++it) {
        if (auto child = findComponentAt(point, *it)) {
            return child;
        }
    }
    
    return root;
}


void Application::setFocusedComponent(ComponentPtr component) {
    if (focusedComponent_ == component) return;
    
    if (focusedComponent_) {
        focusedComponent_->setFocused(false);
    }
    
    focusedComponent_ = component;
    
    if (focusedComponent_ && focusedComponent_->canFocus()) {
        focusedComponent_->setFocused(true);
    }
}

void Application::focusNext() {
    std::vector<ComponentPtr> focusable;
    ComponentPtr root = getCurrentModal();
    if (!root) root = mainComponent_;
    
    if (root) {
        collectFocusableComponents(root, focusable);
    }
    
    if (focusable.empty()) return;
    
    auto it = std::find(focusable.begin(), focusable.end(), focusedComponent_);
    if (it != focusable.end()) {
        ++it;
        if (it == focusable.end()) {
            it = focusable.begin();
        }
    } else {
        it = focusable.begin();
    }
    
    setFocusedComponent(*it);
}

void Application::focusPrevious() {
    std::vector<ComponentPtr> focusable;
    ComponentPtr root = getCurrentModal();
    if (!root) root = mainComponent_;
    
    if (root) {
        collectFocusableComponents(root, focusable);
    }
    
    if (focusable.empty()) return;
    
    auto it = std::find(focusable.begin(), focusable.end(), focusedComponent_);
    if (it != focusable.end()) {
        if (it == focusable.begin()) {
            it = focusable.end();
        }
        --it;
    } else {
        it = focusable.begin();
    }
    
    setFocusedComponent(*it);
}

void Application::collectFocusableComponents(ComponentPtr component, std::vector<ComponentPtr>& focusable) {
    if (!component || !component->isVisible() || !component->isEnabled()) {
        return;
    }
    
    if (component->canFocus()) {
        focusable.push_back(component);
    }
    
    for (const auto& child : component->getChildren()) {
        collectFocusableComponents(child, focusable);
    }
}

}