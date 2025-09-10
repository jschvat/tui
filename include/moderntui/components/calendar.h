#pragma once

#include "../core/component.h"
#include <ctime>
#include <functional>

namespace ModernTUI::Components {

struct Date {
    int year;
    int month;  // 1-12
    int day;    // 1-31
    
    Date(int y = 1970, int m = 1, int d = 1) : year(y), month(m), day(d) {}
    
    bool operator==(const Date& other) const {
        return year == other.year && month == other.month && day == other.day;
    }
    
    bool operator!=(const Date& other) const {
        return !(*this == other);
    }
    
    bool ok() const {
        return year >= 1900 && year <= 3000 && 
               month >= 1 && month <= 12 && 
               day >= 1 && day <= 31;
    }
};

class Calendar : public Core::Component {
public:
    using DateSelectedHandler = std::function<void(const Date&)>;
    
    Calendar(const Core::Rect& bounds = {});
    
    void setSelectedDate(const Date& date);
    Date getSelectedDate() const { return selectedDate_; }
    
    void setCurrentDate(const Date& date);
    Date getCurrentDate() const { return currentDate_; }
    
    void setDateSelectedHandler(DateSelectedHandler handler);
    
    void nextMonth();
    void previousMonth();
    void nextYear();
    void previousYear();
    
protected:
    void onPaint(Core::Screen& screen) override;
    bool onKeyPress(const Core::KeyEvent& event) override;
    bool onMousePress(const Core::MouseEvent& event) override;
    void onFocus() override;
    void onUnfocus() override;
    
private:
    void drawHeader(Core::Screen& screen);
    void drawDaysOfWeek(Core::Screen& screen);
    void drawCalendarGrid(Core::Screen& screen);
    void moveSelection(int deltaX, int deltaY);
    Date getDateAt(const Core::Point& point) const;
    Core::Point getDatePosition(const Date& date) const;
    bool isDateInCurrentMonth(const Date& date) const;
    int getDaysInMonth() const;
    int getFirstDayOfWeek() const;
    std::string getMonthName() const;
    
    Date selectedDate_;
    Date currentDate_;
    Date viewDate_;
    DateSelectedHandler dateSelectedHandler_;
    
    static const char* monthNames_[12];
    static const char* dayNames_[7];
};

}