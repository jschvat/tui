# ModernTUI - Modern Text User Interface Library

A comprehensive C++ TUI (Text User Interface) component library inspired by Turbo Vision, featuring full mouse support, modern C++17 design, and easy-to-use API.

## Features

### Core Features
- **Full mouse support** - Click, drag, scroll wheel
- **Modern C++17** - Clean, type-safe API with smart pointers
- **Cross-platform** - Works on Linux, macOS, and other Unix-like systems
- **Event-driven architecture** - Responsive and efficient
- **Layout managers** - Automatic component positioning and sizing
- **Theming support** - Customizable colors and styles

### Components Library

#### Basic Components
- **Label** - Text display with alignment options (left, center, right)
- **Button** - Clickable buttons with focus and keyboard support
- **Panel** - Container component with optional borders and titles

#### Input Components
- **TextField** - Single-line text input with selection support
- **Password Field** - Secure text input with masking
- **CheckBox** - Toggle control with customizable text

#### Selection Components
- **ComboBox** - Dropdown selection with keyboard navigation
- **Dropdown** - Context menus with separators and shortcuts
- **Menu** - Horizontal menu bars with nested submenus

#### Advanced Components
- **Window** - Movable windows with title bars
- **Scrollable Windows** - Both horizontal and vertical scroll bars
- **Calendar** - Full-featured date picker with month/year navigation
- **Dialog** - Modal dialogs with various button configurations

#### Layout Managers
- **LinearLayout** - Horizontal or vertical arrangement
- **GridLayout** - Grid-based positioning
- **BorderLayout** - North/South/East/West/Center regions
- **FlowLayout** - Automatic wrapping layout

## Quick Start

### Building the Library

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build the library and demo
make

# Run the demo application
./demo
```

### Basic Usage

```cpp
#include <moderntui/moderntui.h>

using namespace ModernTUI;

int main() {
    Application app;
    
    // Initialize the application
    if (!app.initialize()) {
        return -1;
    }
    
    // Create a main window
    auto window = std::make_shared<Components::Window>("My App");
    window->setBounds({0, 0, 80, 25});
    
    // Add a button
    auto button = std::make_shared<Components::Button>("Click Me!");
    button->setBounds({10, 5, 12, 3});
    button->setClickHandler([]() {
        Components::Dialog::showMessage("Hello", "Button clicked!");
    });
    
    window->addChild(button);
    app.setMainComponent(window);
    
    // Run the application
    return app.run();
}
```

## API Reference

### Core Classes

#### Application
The main application class that manages the event loop and rendering.

```cpp
Application app;
app.initialize();        // Initialize terminal and input
app.setMainComponent(window);  // Set root component
app.run();              // Start event loop
app.quit(exitCode);     // Exit application
```

#### Component
Base class for all UI components.

```cpp
component->setBounds({x, y, width, height});  // Set position and size
component->setVisible(true);                  // Show/hide component
component->setEnabled(true);                  // Enable/disable interaction
component->setStyle(style);                   // Apply visual style
component->addChild(childComponent);          // Add child component
```

### Component Examples

#### Button
```cpp
auto button = std::make_shared<Button>("Click Me!");
button->setClickHandler([]() {
    std::cout << "Button clicked!" << std::endl;
});
```

#### TextField
```cpp
auto textField = std::make_shared<TextField>("Initial text");
textField->setTextChangedHandler([](const std::string& text) {
    std::cout << "Text changed: " << text << std::endl;
});
```

#### Window with Scrollbars
```cpp
auto window = std::make_shared<Window>("Scrollable Window");
window->setVerticalScrollBar(true);
window->setHorizontalScrollBar(true);
window->setContentSize({200, 100});  // Larger than window
```

#### ComboBox
```cpp
auto combo = std::make_shared<ComboBox>();
combo->addItem("Option 1");
combo->addItem("Option 2");
combo->addItem("Option 3");
combo->setSelectionChangedHandler([](int index, const std::string& text) {
    std::cout << "Selected: " << text << std::endl;
});
```

#### Dialog
```cpp
// Simple message
Dialog::showMessage("Title", "Message", DialogType::Information);

// Confirmation dialog
bool result = Dialog::showConfirmation("Confirm", "Are you sure?");

// Custom dialog
auto dialog = std::make_shared<Dialog>("Custom", "Message", 
                                     DialogType::Question, 
                                     DialogButtons::YesNoCancel);
DialogResult result = dialog->showModal();
```

#### Calendar
```cpp
auto calendar = std::make_shared<Calendar>();
calendar->setDateSelectedHandler([](const Date& date) {
    std::cout << "Selected date: " << date << std::endl;
});
```

### Layout Managers

#### LinearLayout
```cpp
auto layout = std::make_unique<LinearLayout>(LayoutDirection::Vertical);
layout->setSpacing(2);
layout->setAlignment(Alignment::Center);
// Apply to container component
```

#### GridLayout
```cpp
auto layout = std::make_unique<GridLayout>(3, 2);  // 3 rows, 2 columns
layout->setSpacing(1);
// Components will be arranged in grid automatically
```

### Styling

```cpp
Style style;
style.foreground = Color::White;
style.background = Color::Blue;
style.bold = true;
style.underline = true;
component->setStyle(style);
```

### Event Handling

Components support various event types:

```cpp
// Mouse events
component->onMousePress = [](const MouseEvent& event) {
    // Handle mouse press
    return true; // Event handled
};

// Keyboard events  
component->onKeyPress = [](const KeyEvent& event) {
    if (event.key == Key::Enter) {
        // Handle Enter key
        return true;
    }
    return false; // Event not handled
};
```

## Architecture

### Component Hierarchy
- All components inherit from `Component` base class
- Components can contain child components
- Event propagation follows parent-child hierarchy
- Automatic memory management with smart pointers

### Event System
- Event-driven architecture with typed events
- Mouse, keyboard, and system events
- Event bubbling and capturing
- Custom event handlers

### Rendering
- Double-buffered rendering for smooth updates
- Clipping and dirty rectangle optimization
- ANSI escape sequence based terminal output
- Automatic cursor management

## Requirements

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.15 or later
- POSIX-compliant terminal (Linux, macOS, WSL)

## Examples

The `examples/demo.cpp` file contains a comprehensive demonstration of all components and features. Build and run it to see the library in action:

```bash
make demo
./demo
```

## License

This library is provided as-is for educational and development purposes. Feel free to use, modify, and distribute according to your needs.

## Contributing

This is a demonstration library. For production use, consider:
- Adding comprehensive error handling
- Implementing Windows console support
- Adding more sophisticated text rendering
- Expanding theme and styling options
- Adding unit tests
- Optimizing rendering performance

## Troubleshooting

### Common Issues

1. **Terminal not responding**: Ensure your terminal supports ANSI escape sequences
2. **Mouse not working**: Verify terminal mouse reporting is enabled
3. **Colors not showing**: Check terminal color support (256 colors recommended)
4. **Build errors**: Ensure C++17 support and all dependencies are installed

### Debugging

Enable debug output by setting environment variable:
```bash
export MODERNTUI_DEBUG=1
./your_application
```

## API Documentation

For complete API documentation, see the header files in `include/moderntui/`. Each class and method is documented with usage examples and parameter descriptions.