/**
 * brief Sata for one face of a die
 * @author Dylan Walerius
 */
#pragma once

/**
 * brief kind of dots a die face can have, was out of scope for this project
 */
enum class DotType {
    NORMAL
};

/**
 * @brief one face of a die
 * @param dots number of piips on the face
 * @param type what kind of dots they are
 */
struct DiceFace {
    int dots;
    DotType type;
};