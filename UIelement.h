//
// Created by harry on 11/28/2026.
//

#ifndef SDP_SIMULATOR_UIELEMENT_H
#define SDP_SIMULATOR_UIELEMENT_H
#include <functional>
#include <string>

#include "FEHImages.h"


/**
 * a box on screen (text or sprite) that can optionally run a callback when clicked.
 * x/y are the CENTER of the element, width/height are the full size.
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
    std::function<void()> callback;
public:
    UIelement(unsigned int color, unsigned int textColor, std::string text, int x, int y, int width, int height, const std::function<void()>& callback);
    UIelement(FEHImage sprite, int x, int y, int width, int height, const std::function<void()>& callback);
    void render();
    bool handleClick(int clickX, int clickY);
    void SetCallBack(const std::function<void()>& callback);
    void SetRendering(bool rendering);
};


#endif //SDP_SIMULATOR_UIELEMENT_H
