//
// Created by harry on 11/28/2026.
//

#include "UIelement.h"

#include <utility>

// character size when writing, gotten from the FEH library documentation
static constexpr int CHAR_W = 12;
static constexpr int CHAR_H = 17;

UIelement::UIelement(const FEHImage sprite, const int x, const int y, const int width, const int height, const std::function<void()>& callback) : sprite(sprite), useSprite(true), x(x), y(y), width(width), height(height), callback(callback) {
}

UIelement::UIelement(const unsigned int color, const unsigned int textColor, std::string text, const int x, const int y, const int width, const int height, const std::function<void()>& callback) : color(color), textColor(textColor), text(std::move(text)), x(x), y(y), width(width), height(height), callback(callback) {
}

void UIelement::SetCallBack(const std::function<void()> &callback) {
    this->callback = callback;
}

void UIelement::SetRendering(bool rendering) {
    this->rendering = rendering;
}

void UIelement::render() {
    if (!rendering) {
        return;
    }
    const int left = x - width / 2;
    const int top = y - height / 2;
    if (useSprite) {
        sprite.Draw(left, top);
        if (pressed) {
            // feedback when holding mouse click on button
            LCD.SetFontColor(WHITE);
            LCD.DrawRectangle(left, top, width, height);
        }
    } else {
        // if button is pressed then invert colors to show feedback
        const unsigned int fill = pressed ? textColor : color;
        const unsigned int fore = pressed ? color : textColor;
        LCD.SetFontColor(fill);
        LCD.FillRectangle(left, top, width, height);
        LCD.SetFontColor(fore);
        LCD.DrawRectangle(left, top, width, height);
        const int textWidth = static_cast<int>(text.length()) * CHAR_W;
        LCD.WriteAt(text, x - textWidth / 2, y - CHAR_H / 2);
    }
}

bool UIelement::contains(const int px, const int py) const {
    return px > x - width / 2 && px < x + width / 2 && py > y - height / 2 && py < y + height / 2;
}

bool UIelement::isClickable() const {
    return rendering && callback;
}

void UIelement::click() const {
    if (callback) {
        callback();
    }
}

void UIelement::SetPressed(const bool pressed) {
    this->pressed = pressed;
}

bool UIelement::handleClick(const int clickX, const int clickY) const {
    if (!rendering || !callback) {
        return false;
    }
    if (contains(clickX, clickY)) {
        callback();
        return true;
    }
    return false;
}

void UIelement::SetText(const std::string& text) {
    this->text = text;
}
