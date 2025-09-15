#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <signal.h>

struct termios orig_termios;
bool terminal_initialized = false;

void cleanup(int sig) {
    if (terminal_initialized) {
        std::cout << "\033[?1003l\033[?1006l\033[?1000l\033[?25h\033[2J\033[H\033[0m" << std::flush;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    }
    exit(0);
}

namespace Color {
    const std::string RESET = "\033[0m";
    const std::string CYAN = "\033[36m";
    const std::string BLUE = "\033[34m";
    const std::string WHITE = "\033[37m";
    const std::string BLACK = "\033[30m";
    const std::string GREEN = "\033[32m";
    const std::string RED = "\033[31m";
    const std::string YELLOW = "\033[33m";
    const std::string MAGENTA = "\033[35m";
    const std::string BRIGHT_CYAN = "\033[96m";
    const std::string BRIGHT_BLUE = "\033[94m";
    const std::string BRIGHT_WHITE = "\033[97m";
    const std::string BRIGHT_GREEN = "\033[92m";
    const std::string BRIGHT_RED = "\033[91m";
    const std::string BRIGHT_YELLOW = "\033[93m";
    const std::string BRIGHT_MAGENTA = "\033[95m";
    const std::string BG_BLUE = "\033[44m";
    const std::string BG_WHITE = "\033[47m";
    const std::string BG_CYAN = "\033[46m";
    const std::string BG_GREEN = "\033[42m";
    const std::string BG_YELLOW = "\033[43m";
    const std::string BG_RED = "\033[41m";
    const std::string BG_MAGENTA = "\033[45m";
    const std::string BG_BLACK = "\033[40m";
    const std::string BG_BRIGHT_BLUE = "\033[104m";
    const std::string BG_BRIGHT_CYAN = "\033[106m";
    const std::string BG_BRIGHT_WHITE = "\033[107m";
}

// Unicode Box Drawing Characters
namespace Unicode {
    // Single line box drawing
    const std::string TOP_LEFT = "┌";
    const std::string TOP_RIGHT = "┐";
    const std::string BOTTOM_LEFT = "└";
    const std::string BOTTOM_RIGHT = "┘";
    const std::string HORIZONTAL = "─";
    const std::string VERTICAL = "│";
    const std::string CROSS = "┼";
    const std::string T_DOWN = "┬";
    const std::string T_UP = "┴";
    const std::string T_RIGHT = "├";
    const std::string T_LEFT = "┤";
    
    // Double line box drawing
    const std::string DOUBLE_TOP_LEFT = "╔";
    const std::string DOUBLE_TOP_RIGHT = "╗";
    const std::string DOUBLE_BOTTOM_LEFT = "╚";
    const std::string DOUBLE_BOTTOM_RIGHT = "╝";
    const std::string DOUBLE_HORIZONTAL = "═";
    const std::string DOUBLE_VERTICAL = "║";
    
    // Heavy line box drawing
    const std::string HEAVY_TOP_LEFT = "┏";
    const std::string HEAVY_TOP_RIGHT = "┓";
    const std::string HEAVY_BOTTOM_LEFT = "┗";
    const std::string HEAVY_BOTTOM_RIGHT = "┛";
    const std::string HEAVY_HORIZONTAL = "━";
    const std::string HEAVY_VERTICAL = "┃";
    
    // Rounded corners
    const std::string ROUND_TOP_LEFT = "╭";
    const std::string ROUND_TOP_RIGHT = "╮";
    const std::string ROUND_BOTTOM_LEFT = "╰";
    const std::string ROUND_BOTTOM_RIGHT = "╯";
    
    // Shading and blocks
    const std::string LIGHT_SHADE = "░";
    const std::string MEDIUM_SHADE = "▒";
    const std::string DARK_SHADE = "▓";
    const std::string FULL_BLOCK = "█";
    
    // Symbols (using single-width characters)
    const std::string DIAMOND = "*";
    const std::string BULLET = "*";
    const std::string CIRCLE = "o";
    const std::string TRIANGLE_UP = "^";
    const std::string TRIANGLE_DOWN = "v";
    const std::string TRIANGLE_LEFT = "<";
    const std::string TRIANGLE_RIGHT = ">";
    const std::string CLOSE_X = "X";
    const std::string CHECK = "+";
    const std::string RESIZE_HANDLE = "#";
    const std::string MINIMIZE = "-";
    const std::string MAXIMIZE = "+";
    const std::string CLOSE_BUTTON = "X";
    
    // Arrows
    const std::string ARROW_UP = "^";
    const std::string ARROW_DOWN = "v";
    const std::string ARROW_LEFT = "<";
    const std::string ARROW_RIGHT = ">";
}

class FastMouseHandler {
private:
    std::string inputBuffer;
    bool leftPressed = false;
    int currentX = 0, currentY = 0;
    
    void processAllAvailableInput() {
        char largeChunk[1024];
        ssize_t bytes = read(STDIN_FILENO, largeChunk, sizeof(largeChunk));
        
        if (bytes <= 0) return;
        
        for (ssize_t i = 0; i < bytes; i++) {
            char ch = largeChunk[i];
            
            if (ch == 'q' || ch == 'Q') {
                cleanup(0);
            }
            
            if (ch == '\033') {
                inputBuffer.clear();
                inputBuffer += ch;
            } else if (!inputBuffer.empty()) {
                inputBuffer += ch;
                
                if (inputBuffer.length() > 30) {
                    inputBuffer.clear();
                    continue;
                }
                
                if (inputBuffer.length() >= 6 && inputBuffer.substr(0, 3) == "\033[<") {
                    size_t mPos = inputBuffer.find('M');
                    size_t lowerMPos = inputBuffer.find('m');
                    
                    if (mPos != std::string::npos || lowerMPos != std::string::npos) {
                        size_t endPos = (mPos != std::string::npos) ? mPos : lowerMPos;
                        bool isPress = (inputBuffer[endPos] == 'M');
                        
                        std::string data = inputBuffer.substr(3, endPos - 3);
                        inputBuffer.clear();
                        
                        parseMouseData(data, isPress);
                    }
                }
            }
        }
    }
    
    void parseMouseData(const std::string& data, bool isPress) {
        std::istringstream ss(data);
        std::string buttonStr, xStr, yStr;
        
        if (std::getline(ss, buttonStr, ';') &&
            std::getline(ss, xStr, ';') &&
            std::getline(ss, yStr)) {
            
            try {
                int button = std::stoi(buttonStr);
                int x = std::stoi(xStr) - 1;
                int y = std::stoi(yStr) - 1;
                
                if (x >= 0 && x < 200 && y >= 0 && y < 100) {
                    bool isLeftButton = (button & 3) == 0;
                    
                    if (isLeftButton) {
                        currentX = x;
                        currentY = y;
                        
                        if (isPress && !leftPressed) {
                            leftPressed = true;
                        } else if (!isPress && leftPressed) {
                            leftPressed = false;
                        }
                    }
                }
            } catch (...) {
                // Ignore parsing errors
            }
        }
    }
    
public:
    void enableMouse() {
        std::cout << "\033[?1000h\033[?1006h\033[?1003h" << std::flush;
    }
    
    void updateMouse() {
        processAllAvailableInput();
    }
    
    int getMouseX() const { return currentX; }
    int getMouseY() const { return currentY; }
    bool isLeftButtonPressed() const { return leftPressed; }
};

class UnicodeBuffer {
private:
    int width, height;
    std::vector<std::vector<std::string>> cells;
    std::vector<std::vector<std::string>> colors;
    
public:
    UnicodeBuffer(int w, int h) : width(w), height(h) {
        cells.resize(height, std::vector<std::string>(width, " "));
        colors.resize(height, std::vector<std::string>(width, Color::RESET));
    }
    
    void clear() {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                cells[y][x] = " ";
                colors[y][x] = Color::RESET;
            }
        }
    }
    
    void setCell(int x, int y, const std::string& ch, const std::string& color) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            cells[y][x] = ch;
            colors[y][x] = color;
        }
    }
    
    void drawString(int x, int y, const std::string& text, const std::string& color) {
        for (size_t i = 0; i < text.length() && x + (int)i < width; i++) {
            setCell(x + (int)i, y, std::string(1, text[i]), color);
        }
    }
    
    void drawStringClipped(int x, int y, const std::string& text, const std::string& color, int maxX) {
        for (size_t i = 0; i < text.length() && x + (int)i < width && x + (int)i < maxX; i++) {
            setCell(x + (int)i, y, std::string(1, text[i]), color);
        }
    }
    
    void drawBox(int x, int y, int w, int h, const std::string& color, bool rounded = false, bool heavy = false) {
        std::string topLeft, topRight, bottomLeft, bottomRight, horizontal, vertical;
        
        if (heavy) {
            topLeft = Unicode::HEAVY_TOP_LEFT;
            topRight = Unicode::HEAVY_TOP_RIGHT;
            bottomLeft = Unicode::HEAVY_BOTTOM_LEFT;
            bottomRight = Unicode::HEAVY_BOTTOM_RIGHT;
            horizontal = Unicode::HEAVY_HORIZONTAL;
            vertical = Unicode::HEAVY_VERTICAL;
        } else if (rounded) {
            topLeft = Unicode::ROUND_TOP_LEFT;
            topRight = Unicode::ROUND_TOP_RIGHT;
            bottomLeft = Unicode::ROUND_BOTTOM_LEFT;
            bottomRight = Unicode::ROUND_BOTTOM_RIGHT;
            horizontal = Unicode::HORIZONTAL;
            vertical = Unicode::VERTICAL;
        } else {
            topLeft = Unicode::DOUBLE_TOP_LEFT;
            topRight = Unicode::DOUBLE_TOP_RIGHT;
            bottomLeft = Unicode::DOUBLE_BOTTOM_LEFT;
            bottomRight = Unicode::DOUBLE_BOTTOM_RIGHT;
            horizontal = Unicode::DOUBLE_HORIZONTAL;
            vertical = Unicode::DOUBLE_VERTICAL;
        }
        
        // Top border
        setCell(x, y, topLeft, color);
        for (int i = 1; i < w - 1; i++) {
            setCell(x + i, y, horizontal, color);
        }
        setCell(x + w - 1, y, topRight, color);
        
        // Side borders
        for (int i = 1; i < h - 1; i++) {
            setCell(x, y + i, vertical, color);
            setCell(x + w - 1, y + i, vertical, color);
        }
        
        // Bottom border
        setCell(x, y + h - 1, bottomLeft, color);
        for (int i = 1; i < w - 1; i++) {
            setCell(x + i, y + h - 1, horizontal, color);
        }
        setCell(x + w - 1, y + h - 1, bottomRight, color);
    }
    
    void render() {
        std::ostringstream output;
        output << "\033[H";
        
        std::string currentColor = "";
        
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (colors[y][x] != currentColor) {
                    output << colors[y][x];
                    currentColor = colors[y][x];
                }
                output << cells[y][x];
            }
            if (y < height - 1) output << "\r\n";
        }
        
        output << Color::RESET;
        std::cout << output.str() << std::flush;
    }
};

class UnicodeWindow {
public:
    int x, y, w, h;
    std::string title;
    bool active, dragging, resizing, visible;
    int dragOffsetX, dragOffsetY;
    int moveCount, resizeCount;
    
    enum { MIN_WIDTH = 15, MIN_HEIGHT = 6 };
    bool wasLeftPressed = false;
    
    UnicodeWindow(int x, int y, int w, int h, const std::string& title)
        : x(x), y(y), w(w), h(h), title(title), active(false), dragging(false), resizing(false), visible(true),
          dragOffsetX(0), dragOffsetY(0), moveCount(0), resizeCount(0) {}
    
    void draw(UnicodeBuffer& buffer) {
        if (!visible) return;
        
        std::string borderColor, titleBgColor, titleFgColor, contentColor, shadowColor;
        bool heavy = false, rounded = false;
        
        if (resizing) {
            borderColor = Color::BRIGHT_MAGENTA;
            titleBgColor = Color::BG_MAGENTA;
            titleFgColor = Color::BRIGHT_WHITE;
            heavy = true;
        } else if (dragging) {
            borderColor = Color::BRIGHT_YELLOW;
            titleBgColor = Color::BG_YELLOW;
            titleFgColor = Color::BLACK;
            heavy = true;
        } else if (active) {
            borderColor = Color::BRIGHT_CYAN;
            titleBgColor = Color::BG_BRIGHT_CYAN;
            titleFgColor = Color::BLACK;
            rounded = true;
        } else {
            borderColor = Color::CYAN;
            titleBgColor = Color::BG_CYAN;
            titleFgColor = Color::BLACK;
        }
        
        contentColor = Color::BLACK + Color::BG_WHITE;
        shadowColor = Color::BLACK + Color::BG_BLACK;
        
        // Draw shadow using Unicode shading
        for (int i = 1; i <= 2; i++) {
            for (int j = 1; j <= 1; j++) {
                if (x + w + j < 200 && y + h + i < 100) {
                    buffer.setCell(x + w + j, y + i, Unicode::MEDIUM_SHADE, shadowColor);
                }
            }
        }
        for (int i = 1; i < w + 1; i++) {
            if (x + i < 200 && y + h + 1 < 100) {
                buffer.setCell(x + i, y + h + 1, Unicode::LIGHT_SHADE, shadowColor);
            }
        }
        
        // Draw main window box with style variations
        buffer.drawBox(x, y, w, h, borderColor, rounded, heavy);
        
        // Title bar background
        for (int i = 1; i < w - 1; i++) {
            buffer.setCell(x + i, y, " ", titleBgColor);
        }
        
        // Window title with Unicode elements
        std::string displayTitle = resizing ? " " + Unicode::RESIZE_HANDLE + " " + title + " " : 
                                  dragging ? " " + Unicode::TRIANGLE_RIGHT + " " + title + " " : 
                                  " " + Unicode::DIAMOND + " " + title + " ";
        
        int titleLen = std::min((int)displayTitle.length(), w - 8);
        buffer.drawStringClipped(x + 2, y, displayTitle.substr(0, titleLen), titleFgColor + titleBgColor, x + w - 4);
        
        // Close button with bracket style [█] with red background
        buffer.setCell(x + w - 4, y, "[", titleFgColor + titleBgColor);
        buffer.setCell(x + w - 3, y, Unicode::FULL_BLOCK, Color::BRIGHT_RED + Color::BG_RED);
        buffer.setCell(x + w - 2, y, "]", titleFgColor + titleBgColor);
        
        // Content area
        for (int row = 1; row < h - 1; row++) {
            for (int col = 1; col < w - 1; col++) {
                if (row >= h - 2 && col >= w - 2) continue; // Skip resize area
                buffer.setCell(x + col, y + row, " ", contentColor);
            }
        }
        
        // Resize handle indicators (don't overwrite border corners)
        if (w > 15 && h > 6) {
            buffer.setCell(x + w - 2, y + h - 2, Unicode::RESIZE_HANDLE, Color::BRIGHT_GREEN + Color::BG_WHITE);
        }
        
        // Content with Unicode bullets and symbols (clipped to not overwrite borders)
        buffer.drawStringClipped(x + 2, y + 2, Unicode::BULLET + " " + title, Color::BRIGHT_BLUE + Color::BG_WHITE, x + w - 1);
        buffer.drawStringClipped(x + 2, y + 3, Unicode::ARROW_RIGHT + " Size: " + std::to_string(w) + "x" + std::to_string(h), contentColor, x + w - 1);
        
        if (h > 5) {
            buffer.drawStringClipped(x + 2, y + 4, Unicode::TRIANGLE_UP + " Moves: " + std::to_string(moveCount), contentColor, x + w - 1);
        }
        if (h > 6) {
            buffer.drawStringClipped(x + 2, y + 5, Unicode::TRIANGLE_DOWN + " Resizes: " + std::to_string(resizeCount), contentColor, x + w - 1);
        }
        
        // Status with Unicode indicators
        if (h > 7) {
            std::string status = active ? Unicode::CHECK + " ACTIVE" : Unicode::CIRCLE + " Inactive";
            if (dragging) status = Unicode::TRIANGLE_RIGHT + " DRAGGING";
            if (resizing) status = Unicode::RESIZE_HANDLE + " RESIZING";
            buffer.drawStringClipped(x + 2, y + h - 3, status, Color::BRIGHT_WHITE + Color::BG_BLUE, x + w - 1);
        }
    }
    
    bool titleContains(int mx, int my) const {
        return mx >= x + 1 && mx < x + w - 6 && my == y;
    }
    
    bool closeButtonContains(int mx, int my) const {
        // Make close button easier to click - entire right portion of title bar
        return mx >= x + w - 6 && mx <= x + w - 1 && my == y;
    }
    
    bool resizeHandleContains(int mx, int my) const {
        // Check the bottom-right corner area for resizing
        return ((mx >= x + w - 3 && mx <= x + w - 1) &&
                (my >= y + h - 3 && my <= y + h - 1));
    }
    
    void updateMouse(FastMouseHandler& mouse, int termWidth, int termHeight) {
        if (!visible) return;
        
        int mouseX = mouse.getMouseX();
        int mouseY = mouse.getMouseY();
        bool leftPressed = mouse.isLeftButtonPressed();
        
        if (leftPressed && !wasLeftPressed) {
            if (closeButtonContains(mouseX, mouseY)) {
                visible = false;
            } else if (resizeHandleContains(mouseX, mouseY)) {
                active = true;
                resizing = true;
            } else if (titleContains(mouseX, mouseY)) {
                active = true;
                dragging = true;
                dragOffsetX = mouseX - x;
                dragOffsetY = mouseY - y;
            }
        } else if (!leftPressed && wasLeftPressed) {
            dragging = false;
            resizing = false;
        } else if (leftPressed && dragging) {
            int newX = std::max(0, std::min(mouseX - dragOffsetX, termWidth - w - 2));
            int newY = std::max(0, std::min(mouseY - dragOffsetY, termHeight - h - 2));
            
            if (newX != x || newY != y) {
                x = newX;
                y = newY;
                moveCount++;
            }
        } else if (leftPressed && resizing) {
            int newW = std::max((int)MIN_WIDTH, mouseX - x + 1);
            int newH = std::max((int)MIN_HEIGHT, mouseY - y + 1);
            
            newW = std::min(newW, termWidth - x - 2);
            newH = std::min(newH, termHeight - y - 2);
            
            if (newW != w || newH != h) {
                w = newW;
                h = newH;
                resizeCount++;
            }
        }
        
        wasLeftPressed = leftPressed;
    }
    
    bool contains(int mx, int my) const {
        return mx >= x && mx < x + w && my >= y && my < y + h;
    }
};

int main() {
    signal(SIGINT, cleanup);
    signal(SIGTERM, cleanup);
    
    if (tcgetattr(STDIN_FILENO, &orig_termios) != 0) {
        perror("tcgetattr");
        return 1;
    }
    
    struct termios new_termios = orig_termios;
    new_termios.c_lflag &= ~(ECHO | ICANON);
    new_termios.c_cc[VMIN] = 0;
    new_termios.c_cc[VTIME] = 0;
    
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_termios) != 0) {
        perror("tcsetattr");
        return 1;
    }
    
    terminal_initialized = true;
    
    struct winsize ws;
    int term_width = 80, term_height = 24;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        term_width = ws.ws_col;
        term_height = ws.ws_row;
    }
    
    std::cout << "\033[2J\033[H\033[?25l" << std::flush;
    
    FastMouseHandler mouse;
    mouse.enableMouse();
    
    UnicodeBuffer buffer(term_width, term_height);
    
    std::vector<UnicodeWindow> windows;
    windows.emplace_back(5, 2, 32, 8, "Unicode Window 1");
    windows.emplace_back(25, 8, 35, 10, "Unicode Window 2");
    windows.emplace_back(45, 14, 28, 7, "Unicode Window 3");
    
    int frame = 0;
    
    while (true) {
        mouse.updateMouse();
        
        buffer.clear();
        
        // Unicode background pattern
        for (int y = 0; y < term_height; y++) {
            for (int x = 0; x < term_width; x++) {
                if ((x + y) % 6 == 0) {
                    buffer.setCell(x, y, Unicode::LIGHT_SHADE, Color::BLUE + Color::BG_CYAN);
                } else if ((x + y) % 12 == 0) {
                    buffer.setCell(x, y, Unicode::MEDIUM_SHADE, Color::CYAN + Color::BG_BLUE);
                }
            }
        }
        
        // Unicode mouse cursor
        buffer.setCell(mouse.getMouseX(), mouse.getMouseY(), Unicode::DIAMOND, Color::BRIGHT_RED);
        
        // Update windows
        for (auto& window : windows) {
            window.active = false;
        }
        
        for (int i = windows.size() - 1; i >= 0; i--) {
            windows[i].updateMouse(mouse, term_width, term_height);
            if (windows[i].dragging || windows[i].resizing) {
                windows[i].active = true;
                if (i != windows.size() - 1) {
                    UnicodeWindow temp = windows[i];
                    windows.erase(windows.begin() + i);
                    windows.push_back(temp);
                }
                break;
            }
        }
        
        for (auto& window : windows) {
            window.draw(buffer);
        }
        
        // Unicode status bar
        std::string statusBar = " " + Unicode::DIAMOND + " UNICODE TURBO VISION " + Unicode::BULLET + 
                               " DRAG: Title " + Unicode::BULLET + " RESIZE: ⬀ " + Unicode::BULLET + 
                               " CLOSE: ✕ " + Unicode::BULLET + " Q: Quit ";
        
        for (int i = 0; i < term_width && i < (int)statusBar.length(); i++) {
            if (i < statusBar.length()) {
                buffer.setCell(i, term_height - 1, std::string(1, statusBar[i]), Color::BLACK + Color::BG_BRIGHT_CYAN);
            }
        }
        
        buffer.render();
        
        frame++;
        usleep(16000);
    }
    
    cleanup(0);
    return 0;
}