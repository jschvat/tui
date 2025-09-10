#include "moderntui/components/calendar.h"
#include "moderntui/core/screen.h"
#include <sstream>
#include <iomanip>

namespace ModernTUI::Components {

const char* Calendar::monthNames_[12] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

const char* Calendar::dayNames_[7] = {
    "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
};

Calendar::Calendar(const Core::Rect& bounds) : Component(bounds) {
    canFocus_ = true;
    
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    
    currentDate_ = Date(tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
    selectedDate_ = currentDate_;
    viewDate_ = Date(currentDate_.year, currentDate_.month, 1);
}

void Calendar::setSelectedDate(const Date& date) {
    if (selectedDate_ != date) {
        selectedDate_ = date;
        viewDate_ = Date(date.year, date.month, 1);
        invalidate();
        
        if (dateSelectedHandler_) {
            dateSelectedHandler_(date);
        }
    }
}

void Calendar::setCurrentDate(const Date& date) {
    currentDate_ = date;
    invalidate();
}

void Calendar::setDateSelectedHandler(DateSelectedHandler handler) {
    dateSelectedHandler_ = handler;
}

void Calendar::nextMonth() {
    viewDate_.month++;
    if (viewDate_.month > 12) {
        viewDate_.month = 1;
        viewDate_.year++;
    }
    invalidate();
}

void Calendar::previousMonth() {
    viewDate_.month--;
    if (viewDate_.month < 1) {
        viewDate_.month = 12;
        viewDate_.year--;
    }
    invalidate();
}

void Calendar::nextYear() {
    viewDate_.year++;
    invalidate();
}

void Calendar::previousYear() {
    viewDate_.year--;
    invalidate();
}

void Calendar::onPaint(Core::Screen& screen) {
    screen.drawRect(bounds_, style_, ' ');
    screen.drawBorder(bounds_, style_);
    
    if (bounds_.size.width < 22 || bounds_.size.height < 9) {
        return;
    }
    
    drawHeader(screen);
    drawDaysOfWeek(screen);
    drawCalendarGrid(screen);
}

bool Calendar::onKeyPress(const Core::KeyEvent& event) {
    switch (event.key) {
        case Core::Key::ArrowLeft:
            moveSelection(-1, 0);
            return true;
            
        case Core::Key::ArrowRight:
            moveSelection(1, 0);
            return true;
            
        case Core::Key::ArrowUp:
            moveSelection(0, -1);
            return true;
            
        case Core::Key::ArrowDown:
            moveSelection(0, 1);
            return true;
            
        case Core::Key::PageUp:
            if (event.ctrl) {
                previousYear();
            } else {
                previousMonth();
            }
            return true;
            
        case Core::Key::PageDown:
            if (event.ctrl) {
                nextYear();
            } else {
                nextMonth();
            }
            return true;
            
        case Core::Key::Home:
            setSelectedDate(currentDate_);
            return true;
            
        case Core::Key::Enter:
        case Core::Key::Space:
            if (dateSelectedHandler_) {
                dateSelectedHandler_(selectedDate_);
            }
            return true;
            
        default:
            break;
    }
    
    return false;
}

bool Calendar::onMousePress(const Core::MouseEvent& event) {
    if (event.button == Core::MouseButton::Left && bounds_.contains(event.position)) {
        Date clickedDate = getDateAt(event.position);
        if (clickedDate.ok()) {
            setSelectedDate(clickedDate);
            return true;
        }
    }
    
    return false;
}

void Calendar::onFocus() {
    invalidate();
}

void Calendar::onUnfocus() {
    invalidate();
}

void Calendar::drawHeader(Core::Screen& screen) {
    std::string monthName = getMonthName();
    std::ostringstream oss;
    oss << monthName << " " << viewDate_.year;
    std::string header = oss.str();
    
    int headerY = bounds_.position.y + 1;
    int headerX = bounds_.position.x + (bounds_.size.width - static_cast<int>(header.length())) / 2;
    
    Core::Style headerStyle = style_;
    headerStyle.bold = true;
    
    screen.setText(headerX, headerY, header, headerStyle);
}

void Calendar::drawDaysOfWeek(Core::Screen& screen) {
    int y = bounds_.position.y + 3;
    int x = bounds_.position.x + 2;
    
    for (int i = 0; i < 7; ++i) {
        screen.setText(x + i * 3, y, dayNames_[i], style_);
    }
}

void Calendar::drawCalendarGrid(Core::Screen& screen) {
    int firstDay = getFirstDayOfWeek();
    int daysInMonth = getDaysInMonth();
    int y = bounds_.position.y + 4;
    int x = bounds_.position.x + 2;
    
    int day = 1;
    for (int week = 0; week < 6 && y < bounds_.position.y + bounds_.size.height - 1; ++week) {
        for (int dayOfWeek = 0; dayOfWeek < 7; ++dayOfWeek) {
            int cellX = x + dayOfWeek * 3;
            int cellY = y + week;
            
            if (week == 0 && dayOfWeek < firstDay) {
                continue;
            }
            
            if (day > daysInMonth) {
                break;
            }
            
            Date cellDate(viewDate_.year, viewDate_.month, day);
            Core::Style cellStyle = style_;
            
            if (cellDate == selectedDate_) {
                cellStyle.reverse = true;
            } else if (cellDate == currentDate_) {
                cellStyle.bold = true;
            }
            
            if (focused_ && cellDate == selectedDate_) {
                cellStyle.bold = true;
            }
            
            std::ostringstream oss;
            oss << std::setw(2) << day;
            screen.setText(cellX, cellY, oss.str(), cellStyle);
            
            ++day;
        }
        
        if (day > daysInMonth) {
            break;
        }
    }
}

void Calendar::moveSelection(int deltaX, int deltaY) {
    int newDay = selectedDate_.day + deltaX + (deltaY * 7);
    
    if (newDay < 1) {
        previousMonth();
        int prevMonthDays = getDaysInMonth();
        newDay = prevMonthDays + newDay;
    } else if (newDay > getDaysInMonth()) {
        nextMonth();
        newDay = newDay - getDaysInMonth();
    }
    
    Date newDate(viewDate_.year, viewDate_.month, newDay);
    if (newDate.ok()) {
        setSelectedDate(newDate);
    }
}

Date Calendar::getDateAt(const Core::Point& point) const {
    if (!bounds_.contains(point)) {
        return Date{};
    }
    
    int localX = point.x - bounds_.position.x - 2;
    int localY = point.y - bounds_.position.y - 4;
    
    if (localX < 0 || localY < 0 || localX >= 21 || localY >= 6) {
        return Date{};
    }
    
    int dayOfWeek = localX / 3;
    int week = localY;
    
    if (dayOfWeek >= 7) {
        return Date{};
    }
    
    int firstDay = getFirstDayOfWeek();
    int day = week * 7 + dayOfWeek - firstDay + 1;
    
    if (day < 1 || day > getDaysInMonth()) {
        return Date{};
    }
    
    Date date(viewDate_.year, viewDate_.month, day);
    return date.ok() ? date : Date{};
}

Core::Point Calendar::getDatePosition(const Date& date) const {
    if (date.year != viewDate_.year || date.month != viewDate_.month) {
        return {-1, -1};
    }
    
    int day = date.day;
    int firstDay = getFirstDayOfWeek();
    int totalDays = day + firstDay - 1;
    
    int week = totalDays / 7;
    int dayOfWeek = totalDays % 7;
    
    int x = bounds_.position.x + 2 + dayOfWeek * 3;
    int y = bounds_.position.y + 4 + week;
    
    return {x, y};
}

bool Calendar::isDateInCurrentMonth(const Date& date) const {
    return date.year == viewDate_.year && date.month == viewDate_.month;
}

int Calendar::getDaysInMonth() const {
    static const int daysPerMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (viewDate_.month < 1 || viewDate_.month > 12) {
        return 31;
    }
    
    int days = daysPerMonth[viewDate_.month - 1];
    
    if (viewDate_.month == 2) {
        bool isLeap = (viewDate_.year % 4 == 0 && viewDate_.year % 100 != 0) || 
                     (viewDate_.year % 400 == 0);
        if (isLeap) {
            days = 29;
        }
    }
    
    return days;
}

int Calendar::getFirstDayOfWeek() const {
    std::tm tm = {};
    tm.tm_year = viewDate_.year - 1900;
    tm.tm_mon = viewDate_.month - 1;
    tm.tm_mday = 1;
    
    std::mktime(&tm);
    return tm.tm_wday;
}

std::string Calendar::getMonthName() const {
    if (viewDate_.month >= 1 && viewDate_.month <= 12) {
        return monthNames_[viewDate_.month - 1];
    }
    return "Unknown";
}

}