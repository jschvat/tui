#pragma once

#include "../core/component.h"
#include "button.h"
#include "label.h"
#include <string>
#include <vector>
#include <functional>

namespace ModernTUI::Components {

enum class DialogResult {
    None,
    OkButton,
    Cancel,
    Yes,
    No,
    Retry,
    Abort,
    Ignore
};

enum class DialogType {
    Information,
    Warning,
    Error,
    Question,
    Custom
};

enum class DialogButtons {
    OkButton,
    OKCancel,
    YesNo,
    YesNoCancel,
    RetryCancel,
    AbortRetryIgnore,
    Custom
};

struct DialogButton {
    std::string text;
    DialogResult result;
    bool isDefault = false;
    std::function<void()> action;
    
    DialogButton(const std::string& text, DialogResult result, bool isDefault = false)
        : text(text), result(result), isDefault(isDefault) {}
};

class Dialog : public Core::Component {
public:
    using DialogClosedHandler = std::function<void(DialogResult)>;
    
    Dialog(const std::string& title = "", const std::string& message = "", 
           DialogType type = DialogType::Information, 
           DialogButtons buttons = DialogButtons::OkButton,
           const Core::Rect& bounds = {});
    
    void setTitle(const std::string& title);
    std::string getTitle() const { return title_; }
    
    void setMessage(const std::string& message);
    std::string getMessage() const { return message_; }
    
    void setDialogType(DialogType type);
    DialogType getDialogType() const { return type_; }
    
    void setButtons(DialogButtons buttons);
    void setCustomButtons(const std::vector<DialogButton>& buttons);
    
    void setDialogClosedHandler(DialogClosedHandler handler);
    
    DialogResult showModal();
    void close(DialogResult result = DialogResult::Cancel);
    
    static DialogResult showMessage(const std::string& title, const std::string& message, 
                                   DialogType type = DialogType::Information,
                                   DialogButtons buttons = DialogButtons::OkButton);
    
    static bool showConfirmation(const std::string& title, const std::string& message);
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    void onFocus() override;
    void onUnfocus() override;
    
private:
    void setupDefaultButtons(DialogButtons buttons);
    void createButtons();
    void layoutComponents();
    char getDialogIcon() const;
    void handleButtonClick(DialogResult result);
    Core::Size calculateDialogSize() const;
    
    std::string title_;
    std::string message_;
    DialogType type_;
    std::vector<DialogButton> buttons_;
    
    std::shared_ptr<Label> messageLabel_;
    std::vector<std::shared_ptr<Button>> buttonComponents_;
    
    DialogClosedHandler dialogClosedHandler_;
    DialogResult result_ = DialogResult::None;
    bool modalResult_ = false;
};

}