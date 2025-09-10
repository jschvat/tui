#include <moderntui/moderntui.h>
#include <iostream>
#include <sstream>

using namespace ModernTUI;
using namespace ModernTUI::Core;
using namespace ModernTUI::Components;
using namespace ModernTUI::Layouts;

class DemoApplication {
public:
    DemoApplication() : app_() {}
    
    int run() {
        if (!app_.initialize()) {
            std::cerr << "Failed to initialize application" << std::endl;
            return -1;
        }
        
        setupUI();
        return app_.run();
    }

private:
    void setupUI() {
        Size screenSize = app_.getScreen().getSize();
        auto mainWindow = std::make_shared<Window>("ModernTUI Demo Application", 
                                                  Rect(0, 0, screenSize.width, screenSize.height));
        
        createMenuBar(mainWindow);
        createMainContent(mainWindow);
        createStatusBar(mainWindow);
        
        app_.setMainComponent(mainWindow);
    }
    
    void createMenuBar(std::shared_ptr<Window> parent) {
        auto menuBar = std::make_shared<Menu>(Rect(1, 1, parent->getBounds().size.width - 2, 1));
        
        MenuItem fileMenu("File");
        fileMenu.subItems.push_back(MenuItem("New", "Ctrl+N", [this]() { showMessage("New file"); }));
        fileMenu.subItems.push_back(MenuItem("Open", "Ctrl+O", [this]() { showMessage("Open file"); }));
        fileMenu.subItems.push_back(MenuItem::separator());
        fileMenu.subItems.push_back(MenuItem("Exit", "Alt+F4", [this]() { app_.quit(); }));
        
        MenuItem viewMenu("View");
        viewMenu.subItems.push_back(MenuItem("Components", "", [this]() { showComponentsDialog(); }));
        viewMenu.subItems.push_back(MenuItem("Calendar", "", [this]() { showCalendarDialog(); }));
        
        MenuItem helpMenu("Help");
        helpMenu.subItems.push_back(MenuItem("About", "", [this]() { showAboutDialog(); }));
        
        menuBar->addMenu(fileMenu);
        menuBar->addMenu(viewMenu);
        menuBar->addMenu(helpMenu);
        
        parent->addChild(menuBar);
    }
    
    void createMainContent(std::shared_ptr<Window> parent) {
        Rect contentArea = parent->getClientArea();
        contentArea.position.y += 2; // Menu bar
        contentArea.size.height -= 3; // Menu bar + status bar
        
        auto contentPanel = std::make_shared<Panel>(contentArea);
        contentPanel->setBorder(true);
        contentPanel->setTitle("Components Showcase");
        
        createComponentShowcase(contentPanel);
        
        parent->addChild(contentPanel);
    }
    
    void createComponentShowcase(std::shared_ptr<Panel> parent) {
        Rect clientArea = parent->getBounds();
        clientArea.position.x += 2;
        clientArea.position.y += 2;
        clientArea.size.width -= 4;
        clientArea.size.height -= 4;
        
        // Left column - Basic components
        auto leftColumn = std::make_shared<Panel>(Rect(clientArea.position.x, clientArea.position.y, 
                                                      clientArea.size.width / 2 - 1, clientArea.size.height));
        leftColumn->setBorder(true);
        leftColumn->setTitle("Basic Components");
        
        int y = leftColumn->getBounds().position.y + 2;
        int x = leftColumn->getBounds().position.x + 2;
        int itemWidth = leftColumn->getBounds().size.width - 4;
        
        // Label
        auto label = std::make_shared<Label>("This is a label with text alignment", 
                                           Rect(x, y, itemWidth, 1));
        label->setTextAlign(TextAlign::Center);
        leftColumn->addChild(label);
        y += 2;
        
        // Buttons
        auto button1 = std::make_shared<Button>("Click Me!", Rect(x, y, 12, 3));
        button1->setClickHandler([this]() { showMessage("Button clicked!"); });
        leftColumn->addChild(button1);
        
        auto button2 = std::make_shared<Button>("Disabled", Rect(x + 15, y, 12, 3));
        button2->setEnabled(false);
        leftColumn->addChild(button2);
        y += 4;
        
        // Text field
        auto textField = std::make_shared<TextField>("Type here...", Rect(x, y, itemWidth, 1));
        textField->setTextChangedHandler([this](const std::string& text) {
            statusText_ = "Text: " + text;
        });
        leftColumn->addChild(textField);
        y += 2;
        
        // Password field
        auto passwordField = std::make_shared<TextField>("", Rect(x, y, itemWidth, 1));
        passwordField->setPasswordMode(true);
        passwordField->setPlaceholder("Password...");
        leftColumn->addChild(passwordField);
        y += 2;
        
        // CheckBox
        auto checkBox = std::make_shared<CheckBox>("Enable notifications", false, Rect(x, y, itemWidth, 1));
        checkBox->setCheckedChangedHandler([this](bool checked) {
            statusText_ = checked ? "Notifications enabled" : "Notifications disabled";
        });
        leftColumn->addChild(checkBox);
        
        parent->addChild(leftColumn);
        
        // Right column - Complex components
        auto rightColumn = std::make_shared<Panel>(Rect(clientArea.position.x + clientArea.size.width / 2 + 1, 
                                                       clientArea.position.y,
                                                       clientArea.size.width / 2 - 1, 
                                                       clientArea.size.height));
        rightColumn->setBorder(true);
        rightColumn->setTitle("Complex Components");
        
        y = rightColumn->getBounds().position.y + 2;
        x = rightColumn->getBounds().position.x + 2;
        itemWidth = rightColumn->getBounds().size.width - 4;
        
        // ComboBox
        auto comboBox = std::make_shared<ComboBox>(Rect(x, y, itemWidth, 3));
        comboBox->addItem("Option 1");
        comboBox->addItem("Option 2");
        comboBox->addItem("Option 3");
        comboBox->setSelectedIndex(0);
        comboBox->setSelectionChangedHandler([this](int index, const std::string& text) {
            statusText_ = "Selected: " + text;
        });
        rightColumn->addChild(comboBox);
        y += 5;
        
        // Scrollable window demo
        auto scrollWindow = std::make_shared<Window>("Scrollable Content", Rect(x, y, itemWidth, 8));
        scrollWindow->setVerticalScrollBar(true);
        scrollWindow->setHorizontalScrollBar(true);
        scrollWindow->setContentSize({itemWidth + 20, 20});
        
        for (int i = 0; i < 10; ++i) {
            std::ostringstream oss;
            oss << "Scrollable item " << (i + 1) << " with some long text that extends beyond the window";
            auto item = std::make_shared<Label>(oss.str(), Rect(1, i, itemWidth + 18, 1));
            scrollWindow->addChild(item);
        }
        
        rightColumn->addChild(scrollWindow);
        
        parent->addChild(rightColumn);
    }
    
    void createStatusBar(std::shared_ptr<Window> parent) {
        Rect bounds = parent->getBounds();
        auto statusBar = std::make_shared<Label>("Ready", 
                                               Rect(1, bounds.size.height - 2, bounds.size.width - 2, 1));
        statusBar->setStyle({Color::Black, Color::White});
        parent->addChild(statusBar);
        statusLabel_ = statusBar;
    }
    
    void showMessage(const std::string& message) {
        statusText_ = message;
        updateStatusBar();
    }
    
    void updateStatusBar() {
        if (statusLabel_) {
            statusLabel_->setText(statusText_);
        }
    }
    
    void showAboutDialog() {
        Dialog::showMessage("About", 
                           "ModernTUI Demo Application\n\n"
                           "A comprehensive TUI component library\n"
                           "Built with C++ and featuring:\n\n"
                           "• Windows with scroll bars\n"
                           "• Full mouse support\n"
                           "• Input components\n"
                           "• Selection components\n"
                           "• Calendar widget\n"
                           "• Dialog system\n"
                           "• Layout managers\n\n"
                           "Press any key to continue...",
                           DialogType::Information);
    }
    
    void showComponentsDialog() {
        auto dialog = std::make_shared<Dialog>("All Components", 
                                             "This demo showcases all available components:",
                                             DialogType::Information,
                                             DialogButtons::OkButton,
                                             Rect(10, 5, 50, 20));
        
        // Add a list of components
        Rect clientArea = dialog->getBounds();
        clientArea.position.x += 2;
        clientArea.position.y += 4;
        clientArea.size.width -= 4;
        clientArea.size.height -= 8;
        
        std::vector<std::string> components = {
            "• Label - Text display with alignment",
            "• Button - Clickable button with events",
            "• Panel - Container with optional border",
            "• Window - Movable window with scrollbars",
            "• TextField - Text input with selection",
            "• CheckBox - Toggle control",
            "• ComboBox - Dropdown selection",
            "• Dropdown - Context menu",
            "• Menu - Menu bar with submenus",
            "• Calendar - Date selection widget",
            "• Dialog - Modal dialog boxes"
        };
        
        int y = clientArea.position.y;
        for (const auto& comp : components) {
            auto label = std::make_shared<Label>(comp, Rect(clientArea.position.x, y, clientArea.size.width, 1));
            dialog->addChild(label);
            ++y;
        }
        
        dialog->showModal();
    }
    
    void showCalendarDialog() {
        auto dialog = std::make_shared<Dialog>("Calendar Demo", "", DialogType::Custom, DialogButtons::OkButton,
                                             Rect(10, 3, 30, 15));
        
        Rect clientArea = dialog->getBounds();
        clientArea.position.x += 2;
        clientArea.position.y += 2;
        clientArea.size.width -= 4;
        clientArea.size.height -= 6;
        
        auto calendar = std::make_shared<Calendar>(clientArea);
        calendar->setDateSelectedHandler([this](const Date& date) {
            std::ostringstream oss;
            oss << "Selected: " << date.year << "-" 
                << date.month << "-" 
                << date.day;
            statusText_ = oss.str();
            updateStatusBar();
        });
        
        dialog->addChild(calendar);
        dialog->showModal();
    }
    
private:
    Application app_;
    std::shared_ptr<Label> statusLabel_;
    std::string statusText_ = "Ready";
};

int main() {
    try {
        DemoApplication demo;
        return demo.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown error occurred" << std::endl;
        return 1;
    }
}