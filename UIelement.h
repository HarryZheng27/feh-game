//
// Created by harry on 11/28/2026.
//

#ifndef SDP_SIMULATOR_UIELEMENT_H
#define SDP_SIMULATOR_UIELEMENT_H
#include <functional>
#include <string>

#include "FEHImages.h"



/**
 * UI element, can contain a function callback that runs when clicked.
 */
class UIelement {
private:
    FEHImage sprite;
    bool useSprite = false;
    unsigned int color = 0;
    unsigned int textColor = 0;
    std::string text;
    int x;
    int y;
    int width;
    int height;
    bool rendering = true;
    bool pressed = false;
    std::function<void()> callback;
public:
    UIelement(unsigned int color, unsigned int textColor, std::string text, int x, int y, int width, int height, const std::function<void()>& callback);
    UIelement(FEHImage sprite, int x, int y, int width, int height, const std::function<void()>& callback);
    void render();
    bool handleClick(int clickX, int clickY) const;
    bool contains(int px, int py) const;
    bool isClickable() const;
    void click() const;
    void SetPressed(bool pressed);
    void SetCallBack(const std::function<void()>& callback);
    void SetRendering(bool rendering);
    void SetText(const std::string& text);
};


#endif //SDP_SIMULATOR_UIELEMENT_H
