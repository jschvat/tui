#include <ncurses.h>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <locale.h>

struct ScreenCell {
    chtype ch;
    short color_pair;
};

class WindowBuffer {
private:
    std::vector<std::vector<ScreenCell>> background;
    int bufX, bufY, bufW, bufH;
    bool hasBuffer = false;
    
public:
    void saveBackground(int x, int y, int w, int h) {
        bufX = x; bufY = y; bufW = w; bufH = h;
        background.resize(h);
        
        for (int row = 0; row < h; row++) {
            background[row].resize(w);
            for (int col = 0; col < w; col++) {
                // Always fill with the desktop background pattern
                background[row][col].ch = ACS_CKBOARD;
                background[row][col].color_pair = 1; // TV_DESKTOP
            }
        }
        hasBuffer = true;
    }
    
    void restoreBackground() {
        if (!hasBuffer) return;
        
        for (int row = 0; row < bufH; row++) {
            for (int col = 0; col < bufW; col++) {
                if (bufY + row >= 0 && bufY + row < LINES && 
                    bufX + col >= 0 && bufX + col < COLS) {
                    
                    ScreenCell& cell = background[row][col];
                    attron(COLOR_PAIR(cell.color_pair));
                    mvaddch(bufY + row, bufX + col, cell.ch & A_CHARTEXT);
                    attroff(COLOR_PAIR(cell.color_pair));
                }
            }
        }
        hasBuffer = false;
    }
};

// Turbo Vision Color Pairs
enum TVColors {
    TV_DESKTOP = 1,         // Light gray on cyan (desktop background)
    TV_WINDOW_FRAME,        // Black on light gray (window borders)
    TV_WINDOW_TITLE_ACTIVE, // White on blue (active window title)
    TV_WINDOW_TITLE_INACTIVE, // Light gray on dark gray (inactive title)
    TV_WINDOW_INTERIOR,     // Black on light gray (window content)
    TV_BUTTON_NORMAL,       // Black on light gray (normal button)
    TV_BUTTON_FOCUSED,      // White on green (focused button)
    TV_BUTTON_PRESSED,      // White on red (pressed button)
    TV_SHADOW,              // Dark gray on black (window shadows)
    TV_MENU_NORMAL,         // Black on light gray (menu items)
    TV_MENU_SELECTED        // White on blue (selected menu)
};

class Component {
public:
    int x, y, width, height;
    bool visible = true;
    bool dirty = true;
    bool focused = false;
    
    Component(int x, int y, int w, int h) : x(x), y(y), width(w), height(h) {}
    virtual ~Component() = default;
    virtual void draw() = 0;
    virtual bool handleMouse(int mx, int my, int button, bool pressed, bool released) { return false; }
    virtual bool handleKey(int key) { return false; }
    
    bool contains(int mx, int my) {
        return mx >= x && mx < x + width && my >= y && my < y + height;
    }
    
    void markDirty() { dirty = true; }
    void markClean() { dirty = false; }
    bool isDirty() const { return dirty; }
    void setFocused(bool f) { focused = f; markDirty(); }
    
    // Move component (for dragging)
    virtual void moveTo(int newX, int newY) {
        if (x != newX || y != newY) {
            x = newX;
            y = newY;
            markDirty();
        }
    }
};

class Window : public Component {
private:
    std::string title;
    std::vector<std::shared_ptr<Component>> children;
    bool active = true;
    
    // Dragging state
    bool isDragging = false;
    int dragStartX = 0, dragStartY = 0;
    int windowStartX = 0, windowStartY = 0;
    int dragOffsetX = 0, dragOffsetY = 0;
    
    // Track previous position for clearing
    int prevX = -1, prevY = -1;
    
    // Window buffer for efficient rendering
    WindowBuffer windowBuffer;
    
public:
    Window(int x, int y, int w, int h, const std::string& t) 
        : Component(x, y, w, h), title(t) {}
    
    void addChild(std::shared_ptr<Component> child) {
        children.push_back(child);
        markDirty();
    }
    
    void setActive(bool a) { active = a; markDirty(); }
    
    void moveTo(int newX, int newY) override {
        // Calculate offset
        int deltaX = newX - x;
        int deltaY = newY - y;
        
        // Move window
        Component::moveTo(newX, newY);
        
        // Move all children by the same offset
        for (auto& child : children) {
            child->moveTo(child->x + deltaX, child->y + deltaY);
        }
    }
    
    void draw() override {
        if (!visible) return;
        
        // If window moved, clear previous position with background pattern
        if (prevX != -1 && prevY != -1 && (prevX != x || prevY != y)) {
            clearPreviousPosition();
        }
        
        drawShadow();
        drawFrame();
        drawTitle();
        drawChildren();
        
        // Update previous position
        prevX = x;
        prevY = y;
        
        markClean();
    }
    
private:
    void clearPreviousPosition() {
        // Clear the old window area with proper background pattern
        attron(COLOR_PAIR(TV_DESKTOP));
        
        // Clear shadow area first (shadow is bottom-right offset)
        for (int i = 1; i <= height; i++) {
            if (prevY + i < LINES && prevX + width < COLS) {
                mvaddch(prevY + i, prevX + width, ACS_CKBOARD);
            }
            if (prevY + i < LINES && prevX + width + 1 < COLS) {
                mvaddch(prevY + i, prevX + width + 1, ACS_CKBOARD);
            }
        }
        for (int i = 2; i < width + 2; i++) {
            if (prevY + height < LINES && prevX + i < COLS) {
                mvaddch(prevY + height, prevX + i, ACS_CKBOARD);
            }
        }
        
        // Clear main window area
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                if (prevY + row >= 0 && prevY + row < LINES && 
                    prevX + col >= 0 && prevX + col < COLS) {
                    mvaddch(prevY + row, prevX + col, ACS_CKBOARD);
                }
            }
        }
        
        attroff(COLOR_PAIR(TV_DESKTOP));
    }
    
    void drawShadow() {
        // Draw shadow (bottom-right offset)
        attron(COLOR_PAIR(TV_SHADOW));
        
        // Right shadow
        for (int i = 1; i <= height; i++) {
            if (y + i < LINES && x + width < COLS) {
                mvaddch(y + i, x + width, ACS_CKBOARD);
            }
            if (y + i < LINES && x + width + 1 < COLS) {
                mvaddch(y + i, x + width + 1, ACS_CKBOARD);
            }
        }
        
        // Bottom shadow  
        for (int i = 2; i < width + 2; i++) {
            if (y + height < LINES && x + i < COLS) {
                mvaddch(y + height, x + i, ACS_CKBOARD);
            }
        }
        
        attroff(COLOR_PAIR(TV_SHADOW));
    }
    
    void drawFrame() {
        attron(COLOR_PAIR(TV_WINDOW_FRAME));
        
        // Draw reliable border using standard ACS characters
        if (y >= 0 && y < LINES && x >= 0 && x < COLS)
            mvaddch(y, x, ACS_ULCORNER);                    // ┌ Upper left corner
        if (y >= 0 && y < LINES && x + width - 1 >= 0 && x + width - 1 < COLS)
            mvaddch(y, x + width - 1, ACS_URCORNER);        // ┐ Upper right corner
        if (y + height - 1 >= 0 && y + height - 1 < LINES && x >= 0 && x < COLS)
            mvaddch(y + height - 1, x, ACS_LLCORNER);       // └ Lower left corner
        if (y + height - 1 >= 0 && y + height - 1 < LINES && x + width - 1 >= 0 && x + width - 1 < COLS)
            mvaddch(y + height - 1, x + width - 1, ACS_LRCORNER); // ┘ Lower right corner
        
        // Horizontal lines
        if (y >= 0 && y < LINES) {
            for (int i = 1; i < width - 1; i++) {
                if (x + i >= 0 && x + i < COLS)
                    mvaddch(y, x + i, ACS_HLINE);        // ─ Horizontal line
            }
        }
        if (y + height - 1 >= 0 && y + height - 1 < LINES) {
            for (int i = 1; i < width - 1; i++) {
                if (x + i >= 0 && x + i < COLS)
                    mvaddch(y + height - 1, x + i, ACS_HLINE); // ─ Horizontal line
            }
        }
        
        // Vertical lines
        for (int i = 1; i < height - 1; i++) {
            if (y + i >= 0 && y + i < LINES && x >= 0 && x < COLS)
                mvaddch(y + i, x, ACS_VLINE);            // │ Vertical line
            if (y + i >= 0 && y + i < LINES && x + width - 1 >= 0 && x + width - 1 < COLS)
                mvaddch(y + i, x + width - 1, ACS_VLINE); // │ Vertical line
        }
        
        attroff(COLOR_PAIR(TV_WINDOW_FRAME));
        
        // Fill window interior
        attron(COLOR_PAIR(TV_WINDOW_INTERIOR));
        for (int row = 1; row < height - 1; row++) {
            for (int col = 1; col < width - 1; col++) {
                if (y + row >= 0 && y + row < LINES && x + col >= 0 && x + col < COLS) {
                    mvaddch(y + row, x + col, ' ');
                }
            }
        }
        attroff(COLOR_PAIR(TV_WINDOW_INTERIOR));
    }
    
    void drawTitle() {
        if (title.empty()) return;
        
        // Title bar colors - highlight when dragging
        int titleColor = (active || isDragging) ? TV_WINDOW_TITLE_ACTIVE : TV_WINDOW_TITLE_INACTIVE;
        attron(COLOR_PAIR(titleColor));
        
        // Clear title bar area (full width)
        if (y >= 0 && y < LINES) {
            for (int i = 1; i < width - 1; i++) {
                if (x + i >= 0 && x + i < COLS) {
                    mvaddch(y, x + i, ' ');
                }
            }
        }
        
        // Draw title text centered
        int titleLen = title.length();
        int titleX = x + (width - titleLen) / 2;
        
        // Add space padding around title
        std::string paddedTitle = " " + title + " ";
        if (y >= 0 && y < LINES && titleX - 1 >= 0 && titleX - 1 + paddedTitle.length() < COLS) {
            mvprintw(y, titleX - 1, "%s", paddedTitle.c_str());
        }
        
        attroff(COLOR_PAIR(titleColor));
    }
    
    void drawChildren() {
        for (auto& child : children) {
            child->draw();
        }
    }
    
public:
    bool handleMouse(int mx, int my, int button, bool pressed, bool released) override {
        if (!visible) return false;
        
        // Handle dragging
        if (pressed && my == y && mx > x && mx < x + width - 1) {
            // Start dragging on title bar
            isDragging = true;
            dragOffsetX = mx - x;
            dragOffsetY = my - y;
            markDirty();
            return true;
        }
        else if (released && isDragging) {
            // Stop dragging
            isDragging = false;
            markDirty();
            return true;
        }
        
        // If dragging, move window on ANY mouse event
        if (isDragging) {
            int newX = mx - dragOffsetX;
            int newY = my - dragOffsetY;
            
            // Keep window on screen
            newX = std::max(0, std::min(newX, COLS - width - 2));
            newY = std::max(0, std::min(newY, LINES - height - 1));
            
            if (newX != x || newY != y) {
                moveTo(newX, newY);
            }
            return true;
        }
        
        // Don't process children events while dragging
        if (isDragging) return true;
        
        // Check if mouse is within window bounds
        if (!contains(mx, my)) return false;
        
        // Try children first (reverse order for proper z-order)
        for (auto it = children.rbegin(); it != children.rend(); ++it) {
            if ((*it)->handleMouse(mx, my, button, pressed, released)) {
                return true;
            }
        }
        
        return true; // Window consumes all clicks within its bounds
    }
    
    void continueDrag(int mx, int my) {
        if (!isDragging) return;
        
        // Move window to follow mouse, maintaining the offset from initial click
        int newX = mx - dragOffsetX;
        int newY = my - dragOffsetY;
        
        // Keep window on screen
        newX = std::max(0, std::min(newX, COLS - width - 2));
        newY = std::max(0, std::min(newY, LINES - height - 1));
        
        if (newX != x || newY != y) {
            moveTo(newX, newY);
        }
    }
    
    bool anyChildDirty() const {
        for (const auto& child : children) {
            if (child->isDirty()) return true;
        }
        return false;
    }
    
    bool getIsDragging() const { return isDragging; }
};

class Button : public Component {
private:
    std::string text;
    bool pressed = false;
    std::function<void()> onClick;
    
public:
    Button(int x, int y, int w, int h, const std::string& t) 
        : Component(x, y, w, h), text(t) {}
    
    void setClickHandler(std::function<void()> handler) {
        onClick = handler;
    }
    
    void draw() override {
        if (!visible) return;
        
        // Choose color based on state
        int colorPair = TV_BUTTON_NORMAL;
        if (pressed) colorPair = TV_BUTTON_PRESSED;
        else if (focused) colorPair = TV_BUTTON_FOCUSED;
        
        attron(COLOR_PAIR(colorPair));
        
        // Fill button background
        for (int i = 0; i < height; i++) {
            if (y + i >= 0 && y + i < LINES) {
                for (int j = 0; j < width; j++) {
                    if (x + j >= 0 && x + j < COLS) {
                        mvaddch(y + i, x + j, ' ');
                    }
                }
            }
        }
        
        // Draw Turbo Vision style button brackets
        if (y >= 0 && y < LINES) {
            if (x >= 0 && x < COLS)
                mvaddch(y, x, pressed ? '<' : '[');
            if (x + width - 1 >= 0 && x + width - 1 < COLS)
                mvaddch(y, x + width - 1, pressed ? '>' : ']');
        }
        
        // Center text
        if (!text.empty()) {
            int textX = x + (width - text.length()) / 2;
            if (y >= 0 && y < LINES && textX >= 0 && textX + text.length() < COLS) {
                mvprintw(y, textX, "%s", text.c_str());
            }
        }
        
        attroff(COLOR_PAIR(colorPair));
        markClean();
    }
    
    bool handleMouse(int mx, int my, int button, bool pressed, bool released) override {
        if (!visible || !contains(mx, my)) return false;
        
        if (button == 1 && pressed) {
            this->pressed = !this->pressed;
            focused = true;
            markDirty();
            
            if (onClick) onClick();
            return true;
        }
        return false;
    }
};

class Label : public Component {
private:
    std::string text;
    
public:
    Label(int x, int y, const std::string& t) 
        : Component(x, y, t.length(), 1), text(t) {}
    
    void setText(const std::string& t) {
        if (text != t) {
            text = t;
            width = t.length();
            markDirty();
        }
    }
    
    void draw() override {
        if (!visible) return;
        
        attron(COLOR_PAIR(TV_WINDOW_INTERIOR));
        if (y >= 0 && y < LINES && x >= 0 && x + text.length() < COLS) {
            mvprintw(y, x, "%s", text.c_str());
        }
        attroff(COLOR_PAIR(TV_WINDOW_INTERIOR));
        
        markClean();
    }
};

class DraggableTurboVisionApp {
private:
    std::vector<std::shared_ptr<Component>> components;
    bool running = true;
    bool screenDirty = true;
    bool mousePressed = false;
    int currentMouseX = 0, currentMouseY = 0;
    
public:
    bool initialize() {
        initscr();
        
        // Enable legacy coding and set locale for extended ASCII chars
        setlocale(LC_ALL, "");
        use_legacy_coding(2);  // 2 = force legacy mode for extended ASCII
        
        if (has_colors()) {
            start_color();
            
            // Define authentic Turbo Vision colors
            init_pair(TV_DESKTOP, COLOR_BLACK, COLOR_CYAN);           // Desktop
            init_pair(TV_WINDOW_FRAME, COLOR_WHITE, COLOR_BLACK);     // Window borders - white on black for visibility
            init_pair(TV_WINDOW_TITLE_ACTIVE, COLOR_WHITE, COLOR_BLUE); // Active title
            init_pair(TV_WINDOW_TITLE_INACTIVE, COLOR_WHITE, COLOR_BLACK); // Inactive title
            init_pair(TV_WINDOW_INTERIOR, COLOR_BLACK, COLOR_WHITE);  // Window content
            init_pair(TV_BUTTON_NORMAL, COLOR_BLACK, COLOR_WHITE);    // Normal button
            init_pair(TV_BUTTON_FOCUSED, COLOR_WHITE, COLOR_GREEN);   // Focused button
            init_pair(TV_BUTTON_PRESSED, COLOR_WHITE, COLOR_RED);     // Pressed button
            init_pair(TV_SHADOW, COLOR_BLACK, COLOR_BLACK);           // Shadow
            init_pair(TV_MENU_NORMAL, COLOR_BLACK, COLOR_WHITE);      // Menu
            init_pair(TV_MENU_SELECTED, COLOR_WHITE, COLOR_BLUE);     // Selected menu
        }
        
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
        printf("\033[?1003h\n");  // Enable mouse movement events
        fflush(stdout);
        curs_set(0);
        timeout(16); // ~60 FPS for smooth dragging
        
        return true;
    }
    
    void shutdown() {
        printf("\033[?1003l");  // Disable mouse movement events
        printf("\033[?1000l");  // Disable mouse events completely
        fflush(stdout);
        endwin();
    }
    
    void addComponent(std::shared_ptr<Component> comp) {
        components.push_back(comp);
        screenDirty = true;
    }
    
    void run() {
        drawScreen();
        
        while (running) {
            handleInput();
            
            // No continuous dragging needed - we'll handle it in mouse events
            
            if (needsRedraw()) {
                drawScreen();
            }
        }
    }
    
private:
    bool needsRedraw() {
        if (screenDirty) return true;
        
        for (auto& comp : components) {
            if (comp->isDirty()) return true;
            
            auto window = std::dynamic_pointer_cast<Window>(comp);
            if (window && (window->anyChildDirty() || window->getIsDragging())) return true;
        }
        
        return false;
    }
    
    void drawScreen() {
        // Only clear and redraw background when absolutely necessary
        static bool backgroundDrawn = false;
        
        if (screenDirty || !backgroundDrawn) {
            clear();
            // Draw Turbo Vision desktop background
            attron(COLOR_PAIR(TV_DESKTOP));
            for (int y = 0; y < LINES; y++) {
                for (int x = 0; x < COLS; x++) {
                    mvaddch(y, x, ACS_CKBOARD);  // Checkered pattern
                }
            }
            attroff(COLOR_PAIR(TV_DESKTOP));
            backgroundDrawn = true;
            screenDirty = false;
        }
        
        // Draw all components (they handle their own dirty state)
        for (auto& comp : components) {
            comp->draw();
        }
        
        refresh();
    }
    
    void handleInput() {
        int ch = getch();
        
        if (ch == ERR) {
            // No input - continue processing mouse drag if needed
            return;
        }
        
        if (ch == 27 || ch == 'q') {
            running = false;
            return;
        }
        
        if (ch == KEY_MOUSE) {
            MEVENT event;
            if (getmouse(&event) == OK) {
                bool pressed = event.bstate & BUTTON1_PRESSED;
                bool released = event.bstate & BUTTON1_RELEASED;
                bool moved = event.bstate & REPORT_MOUSE_POSITION;
                
                // Update current mouse position
                currentMouseX = event.x;
                currentMouseY = event.y;
                
                // Track mouse button state
                if (pressed) mousePressed = true;
                if (released) mousePressed = false;
                
                bool handled = false;
                
                // Process mouse events - handle any event when mouse is down or press/release
                if (pressed || released || mousePressed) {
                    for (auto& comp : components) {
                        if (comp->handleMouse(event.x, event.y, 1, pressed, released)) {
                            handled = true;
                            break;
                        }
                    }
                }
                
                if (handled) {
                    drawScreen();  // Force immediate redraw for responsiveness
                }
            }
        }
    }
};

int main() {
    DraggableTurboVisionApp app;
    
    if (!app.initialize()) {
        return -1;
    }
    
    // Create main draggable window
    auto window = std::make_shared<Window>(10, 3, 60, 18, "Draggable Turbo Vision Window");
    
    // Add buttons
    auto button1 = std::make_shared<Button>(15, 6, 18, 3, "Press Me!");
    button1->setClickHandler([]() {
        beep();
    });
    
    auto button2 = std::make_shared<Button>(40, 6, 15, 3, "Flash!");
    button2->setClickHandler([]() {
        flash();
    });
    
    auto button3 = std::make_shared<Button>(15, 10, 20, 3, "Another Button");
    button3->setClickHandler([]() {
        beep();
        flash();
    });
    
    // Add labels
    auto label1 = std::make_shared<Label>(15, 14, "Drag the window by clicking the title bar!");
    auto label2 = std::make_shared<Label>(15, 16, "Full mouse interaction with buttons");
    auto label3 = std::make_shared<Label>(15, 18, "Press 'q' or ESC to exit");
    
    // Add all components to window
    window->addChild(button1);
    window->addChild(button2); 
    window->addChild(button3);
    window->addChild(label1);
    window->addChild(label2);
    window->addChild(label3);
    
    app.addComponent(window);
    
    app.run();
    app.shutdown();
    
    return 0;
}