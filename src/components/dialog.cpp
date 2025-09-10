#include "moderntui/components/dialog.h"
#include "moderntui/core/screen.h"
#include "moderntui/core/application.h"
#include <algorithm>
#include <thread>
#include <chrono>

#ifdef OK
#undef OK
#endif

namespace ModernTUI::Components {

Dialog::Dialog(const std::string& title, const std::string& message, 
               DialogType type, DialogButtons buttons, const Core::Rect& bounds)
    : Component(bounds), title_(title), message_(message), type_(type) {
    canFocus_ = true;
    
    messageLabel_ = std::make_shared<Label>(message);
    messageLabel_->setWordWrap(true);
    addChild(messageLabel_);
    
    setButtons(buttons);
    
    if (bounds.size.width == 0 || bounds.size.height == 0) {
        Core::Size autoSize = calculateDialogSize();
        setBounds({bounds.position, autoSize});
    }
    
    layoutComponents();
}

void Dialog::setTitle(const std::string& title) {
    if (title_ != title) {
        title_ = title;
        invalidate();
    }
}

void Dialog::setMessage(const std::string& message) {
    if (message_ != message) {
        message_ = message;
        if (messageLabel_) {
            messageLabel_->setText(message);
        }
        invalidate();
    }
}

void Dialog::setDialogType(DialogType type) {
    if (type_ != type) {
        type_ = type;
        invalidate();
    }
}

void Dialog::setButtons(DialogButtons buttons) {
    buttons_.clear();
    setupDefaultButtons(buttons);
    createButtons();
    layoutComponents();
}

void Dialog::setCustomButtons(const std::vector<DialogButton>& buttons) {
    buttons_ = buttons;
    createButtons();
    layoutComponents();
}

void Dialog::setDialogClosedHandler(DialogClosedHandler handler) {
    dialogClosedHandler_ = handler;
}

DialogResult Dialog::showModal() {
    if (auto app = Core::Application::instance()) {
        app->pushModal(shared_from_this());
        
        modalResult_ = false;
        result_ = DialogResult::None;
        
        while (!modalResult_ && app) {
            app->processEvents();
            app->paint();
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
        
        app->popModal();
    }
    
    return result_;
}

void Dialog::close(DialogResult result) {
    result_ = result;
    modalResult_ = true;
    
    if (dialogClosedHandler_) {
        dialogClosedHandler_(result);
    }
}

DialogResult Dialog::showMessage(const std::string& title, const std::string& message, 
                                DialogType type, DialogButtons buttons) {
    auto app = Core::Application::instance();
    if (!app) return DialogResult::None;
    
    Core::Size screenSize = app->getScreen().getSize();
    Core::Point center(screenSize.width / 2, screenSize.height / 2);
    
    auto dialog = std::make_shared<Dialog>(title, message, type, buttons);
    Core::Size dialogSize = dialog->calculateDialogSize();
    
    Core::Point dialogPos(center.x - dialogSize.width / 2, center.y - dialogSize.height / 2);
    dialog->setBounds({dialogPos, dialogSize});
    
    return dialog->showModal();
}

bool Dialog::showConfirmation(const std::string& title, const std::string& message) {
    DialogResult result = showMessage(title, message, DialogType::Question, DialogButtons::YesNo);
    return result == DialogResult::Yes;
}

void Dialog::onPaint(Core::Screen& screen) {
    screen.drawRect(bounds_, style_, ' ');
    screen.drawBorder(bounds_, style_);
    
    if (!title_.empty() && bounds_.size.width > 4) {
        int titleY = bounds_.position.y;
        int titleX = bounds_.position.x + 2;
        int maxTitleWidth = bounds_.size.width - 4;
        std::string displayTitle = title_.substr(0, maxTitleWidth);
        
        Core::Style titleStyle = style_;
        titleStyle.bold = true;
        screen.setText(titleX, titleY, " " + displayTitle + " ", titleStyle);
    }
    
    char icon = getDialogIcon();
    if (icon != ' ') {
        Core::Style iconStyle = style_;
        switch (type_) {
            case DialogType::Error:
                iconStyle.foreground = Core::Color::Red;
                break;
            case DialogType::Warning:
                iconStyle.foreground = Core::Color::Yellow;
                break;
            case DialogType::Information:
                iconStyle.foreground = Core::Color::Blue;
                break;
            default:
                break;
        }
        screen.setCell(bounds_.position.x + 2, bounds_.position.y + 2, icon, iconStyle);
    }
}

bool Dialog::onKeyPress(const Core::KeyEvent& event) {
    if (event.key == Core::Key::Escape) {
        close(DialogResult::Cancel);
        return true;
    } else if (event.key == Core::Key::Enter) {
        for (const auto& button : buttons_) {
            if (button.isDefault) {
                handleButtonClick(button.result);
                return true;
            }
        }
    }
    
    return false;
}

bool Dialog::onMousePress(const Core::MouseEvent& event) {
    return bounds_.contains(event.position);
}

void Dialog::onFocus() {
    invalidate();
}

void Dialog::onUnfocus() {
    invalidate();
}

void Dialog::setupDefaultButtons(DialogButtons buttons) {
    switch (buttons) {
        case DialogButtons::OkButton:
            buttons_.emplace_back("OK", DialogResult::OkButton, true);
            break;
        case DialogButtons::OKCancel:
            buttons_.emplace_back("OK", DialogResult::OkButton, true);
            buttons_.emplace_back("Cancel", DialogResult::Cancel);
            break;
        case DialogButtons::YesNo:
            buttons_.emplace_back("Yes", DialogResult::Yes, true);
            buttons_.emplace_back("No", DialogResult::No);
            break;
        case DialogButtons::YesNoCancel:
            buttons_.emplace_back("Yes", DialogResult::Yes, true);
            buttons_.emplace_back("No", DialogResult::No);
            buttons_.emplace_back("Cancel", DialogResult::Cancel);
            break;
        case DialogButtons::RetryCancel:
            buttons_.emplace_back("Retry", DialogResult::Retry, true);
            buttons_.emplace_back("Cancel", DialogResult::Cancel);
            break;
        case DialogButtons::AbortRetryIgnore:
            buttons_.emplace_back("Abort", DialogResult::Abort);
            buttons_.emplace_back("Retry", DialogResult::Retry, true);
            buttons_.emplace_back("Ignore", DialogResult::Ignore);
            break;
        default:
            break;
    }
}

void Dialog::createButtons() {
    buttonComponents_.clear();
    
    for (const auto& dialogButton : buttons_) {
        auto button = std::make_shared<Button>(dialogButton.text);
        button->setClickHandler([this, dialogButton]() {
            handleButtonClick(dialogButton.result);
        });
        
        buttonComponents_.push_back(button);
        addChild(button);
    }
}

void Dialog::layoutComponents() {
    if (bounds_.size.width <= 4 || bounds_.size.height <= 4) return;
    
    int contentWidth = bounds_.size.width - 4;
    int contentHeight = bounds_.size.height - 4;
    
    if (messageLabel_) {
        int messageY = bounds_.position.y + 2;
        int messageHeight = contentHeight - 3;
        
        if (getDialogIcon() != ' ') {
            messageLabel_->setBounds({bounds_.position.x + 4, messageY, contentWidth - 2, messageHeight});
        } else {
            messageLabel_->setBounds({bounds_.position.x + 2, messageY, contentWidth, messageHeight});
        }
    }
    
    if (!buttonComponents_.empty()) {
        int buttonWidth = 10;
        int totalButtonWidth = static_cast<int>(buttonComponents_.size()) * buttonWidth + 
                              (static_cast<int>(buttonComponents_.size()) - 1);
        int buttonY = bounds_.position.y + bounds_.size.height - 2;
        int buttonX = bounds_.position.x + (bounds_.size.width - totalButtonWidth) / 2;
        
        for (size_t i = 0; i < buttonComponents_.size(); ++i) {
            buttonComponents_[i]->setBounds({buttonX, buttonY, buttonWidth, 1});
            buttonX += buttonWidth + 1;
        }
    }
}

char Dialog::getDialogIcon() const {
    switch (type_) {
        case DialogType::Information:
            return 'i';
        case DialogType::Warning:
            return '!';
        case DialogType::Error:
            return 'X';
        case DialogType::Question:
            return '?';
        default:
            return ' ';
    }
}

void Dialog::handleButtonClick(DialogResult result) {
    for (const auto& button : buttons_) {
        if (button.result == result && button.action) {
            button.action();
            return;
        }
    }
    close(result);
}

Core::Size Dialog::calculateDialogSize() const {
    int minWidth = 30;
    int minHeight = 8;
    
    if (!title_.empty()) {
        minWidth = std::max(minWidth, static_cast<int>(title_.length()) + 6);
    }
    
    if (!message_.empty()) {
        minWidth = std::max(minWidth, static_cast<int>(message_.length()) + 6);
        int messageLines = 1 + static_cast<int>(std::count(message_.begin(), message_.end(), '\n'));
        minHeight = std::max(minHeight, messageLines + 6);
    }
    
    if (!buttons_.empty()) {
        int buttonWidth = 0;
        for (const auto& button : buttons_) {
            buttonWidth += static_cast<int>(button.text.length()) + 4;
        }
        buttonWidth += static_cast<int>(buttons_.size()) - 1;
        minWidth = std::max(minWidth, buttonWidth + 4);
    }
    
    return {minWidth, minHeight};
}

}