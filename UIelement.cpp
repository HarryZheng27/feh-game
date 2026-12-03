//
// Created by harry on 11/28/2026.
//

#include "UIelement.h"

#include <utility>

// character size when writing (google just had it for some reason idk how)
static const int CHAR_W = 12;
static const int CHAR_H = 17;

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
    } else {
        LCD.SetFontColor(color);
        LCD.FillRectangle(left, top, width, height);
        LCD.SetFontColor(textColor);
        LCD.DrawRectangle(left, top, width, height);
        const int textWidth = static_cast<int>(text.length()) * CHAR_W;
        LCD.WriteAt(text, x - textWidth / 2, y - CHAR_H / 2);
    }
}

bool UIelement::handleClick(const int clickX, const int clickY) {
    if (!rendering || !callback) {
        return false;
    }
    if (clickX > x - width / 2 && clickX < x + width / 2 && clickY > y - height / 2 && clickY < y + height / 2) {
        callback();
        return true;
    }
    return false;
}
