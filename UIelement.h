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
 * @author Harry Zheng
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
    /**
     * constrctor to make a UIElement that does not need an image, will be rendered with default Drawtext and FillRectangle from LCD
     * @param color background color
     * @param textColor text color
     * @param text displayed text
     * @param x location x
     * @param y location y
     * @param width
     * @param height
     * @param callback callback function, this function will run when this UI element is pressed, pass in nullptr to have no effect upon press
     */
    UIelement(unsigned int color, unsigned int textColor, std::string text, int x, int y, int width, int height, const std::function<void()>& callback);

    /**
     * constructor to make an UI element that uses an image
     * @param sprite sprite to render
     * @param x x coord
     * @param y y coord
     * @param width
     * @param height
     * @param callback callback function, this function will run when this UI element is pressed, pass in nullptr to have no effect upon press
     */
    UIelement(FEHImage sprite, int x, int y, int width, int height, const std::function<void()>& callback);

    /**
     * renders this
     */
    void render();

    /**
     * handles a click and determines whether it was inside of this or not.
     * @param clickX y coord of click
     * @param clickY x coord of click
     * @return whether the click was within this
     */
    bool handleClick(int clickX, int clickY) const;

    /**
     * Helper function
     * @param px x coord
     * @param py y coord
     * @return whether the point defined by px and py were within this.
     */
    bool contains(int px, int py) const;

    /**
     *
     * @return whether this is clickable
     */
    bool isClickable() const;

    /**
     * processes onclick events
     */
    void click() const;

    /**
     * call to set pressed state, changes how this is rendered.
     * @param pressed whether this is pressed
     */
    void SetPressed(bool pressed);

    /**
     * sets or changes this's current callback function
     * @param callback new callback function
     */
    void SetCallBack(const std::function<void()>& callback);

    /**
     * @param rendering whether to render this
     */
    void SetRendering(bool rendering);

    /**
     * set the text of this to text
     * @param text new text
     */
    void SetText(const std::string& text);
};


#endif //SDP_SIMULATOR_UIELEMENT_H
