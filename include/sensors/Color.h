#ifndef H2_ROVER_PROJECT_COLOR_H
#define H2_ROVER_PROJECT_COLOR_H

#include <ArduinoLog.h>

enum class Color
{
    Black,
    White,
    Purple,
    Red,
    Green,
    Blue,
    Yellow,
    Pink,
    Floor,
    Unknown,
};

/**
 * @brief Raw values from the color sensor
 */
struct RawRgbc
{
    uint16_t r, g, b, c;
};

/**
 * @brief Normal RGB value
 *
 * Requires conversion from RawRgbc
 */
struct NormalizedRgbc
{
    float r, g, b;
    uint16_t c;
};

/**
 * @brief Maps normalized RGB values to a color
 */
struct ColorMapping
{
    Color color;
    float r, g, b;
};

/**
 * @brief List of all color mappings
 */
static constexpr ColorMapping COLOR_MAPPINGS[] =
{
    {Color::Purple, 84, 102, 119},
    {Color::Red, 151, 59, 55},
    {Color::Green, 86, 128, 72},
    {Color::Blue, 54, 94, 125},
    {Color::Yellow, 93, 119, 54},
    {Color::Pink, 101, 85, 81},
    {Color::Floor, 87.54, 101.49, 67,}
};

/// Max distance from reference before declaring color as unknown.
static constexpr float MAX_DISTANCE = 30;

/// If c (brightness) is above this, it's floor, else black.
static constexpr uint16_t BLACK_FLOOR_C_THRESHOLD = 150;

/// If c (brightness) is above this, it's white, else floor.
static constexpr uint16_t FLOOR_WHITE_C_THRESHOLD = 450;

/**
 * @return Converted (normalized) RGBC
 */
inline static NormalizedRgbc normalizeRawRgbc(const RawRgbc& rawRgbc)
{
    // Avoid divide by zero errors ... if clear = 0 return black
    if (rawRgbc.c == 0)
    {
        return NormalizedRgbc{0, 0, 0, 0};
    }

    auto clear = static_cast<float>(rawRgbc.c);

    auto normalizedRgbc = NormalizedRgbc{
        (float)rawRgbc.r / clear * 255,
        (float)rawRgbc.g / clear * 255,
        (float)rawRgbc.b / clear * 255,
    };
    Log.verboseln("Normalized Values: r: %F, g: %F, b: %F", normalizedRgbc.r, normalizedRgbc.g, normalizedRgbc.b);
    return normalizedRgbc;
}

/**
 * @brief Converts normalized RGB to a color
 *
 * @return Closest matching color or unknown if the color is not within the range of any of the defined colors
 */
inline static Color normalizedRgbcToColor(const NormalizedRgbc& normalizedRgbc)
{
    Color bestColorMatch = Color::Unknown;
    float bestDistance = MAX_DISTANCE;

    for (const ColorMapping& colorMapping : COLOR_MAPPINGS)
    {
        if (colorMapping.color == Color::Black
            || colorMapping.color == Color::White
            || colorMapping.color == Color::Floor)
        {
            continue;
        }

        float distance = fabsf(normalizedRgbc.r - colorMapping.r)
            + fabsf(normalizedRgbc.g - colorMapping.g)
            + fabsf(normalizedRgbc.b - colorMapping.b);

        if (distance < bestDistance)
        {
            bestDistance = distance;
            bestColorMatch = colorMapping.color;
        }
    }

    if (bestColorMatch != Color::Unknown)
    {
        return bestColorMatch;
    }

    // neutral cluster: brightness decides
    if (normalizedRgbc.c < BLACK_FLOOR_C_THRESHOLD)
    {
        return Color::Black;
    }
    if (normalizedRgbc.c < FLOOR_WHITE_C_THRESHOLD)
    {
        return Color::Floor;
    }
    return Color::White;
}

/**
 * @brief Converts Color (enum) to a string
 */
inline const char* toString(Color color)
{
    switch (color)
    {
    case Color::Black: return "BLACK";
    case Color::White: return "WHITE";
    case Color::Purple: return "PURPLE";
    case Color::Red: return "RED";
    case Color::Green: return "GREEN";
    case Color::Blue: return "BLUE";
    case Color::Yellow: return "YELLOW";
    case Color::Pink: return "PINK";
    case Color::Floor: return "FLOOR";
    default: return "UNKNOWN";
    }
}


#endif //H2_ROVER_PROJECT_COLOR_H
