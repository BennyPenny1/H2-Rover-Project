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
    Brown,
    Unknown,
};

/**
 * @brief Constants responsible for matching color sensor readings to colors
 */
namespace ColorMatching
{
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
     * @brief List of all RGB color mappings
     *
     * Explicitly excludes white, black, and brown as those are decided via brightness
     */
    static constexpr ColorMapping COLOR_MAPPINGS[] =
    {
        {Color::Purple, 62, 97, 89},
        {Color::Red, 151, 59, 55},
        {Color::Green, 67, 119, 56},
        {Color::Blue, 42, 88, 117},
        {Color::Yellow, 85, 112, 47},
        {Color::Pink, 93, 82, 77},
    };

    /// Max distance from reference before declaring color as unknown.
    static constexpr float MAX_DISTANCE = 30;

    /// If c (brightness) is above this, it's floor, else black.
    static constexpr uint16_t BLACK_BROWN_C_THRESHOLD = 60;

    /// If c (brightness) is above this, it's white, else floor.
    static constexpr uint16_t BROWN_WHITE_C_THRESHOLD = 450;

    /**
     * @return Converted (normalized) RGBC
     */
    inline static NormalizedRgbc normalize(const RawRgbc& rawRgbc)
    {
        // Avoid divide by zero errors ... if clear = 0 return black
        if (rawRgbc.c == 0)
        {
            return NormalizedRgbc{0, 0, 0, 0};
        }

        const auto clear = static_cast<float>(rawRgbc.c);

        const auto normalizedRgbc = NormalizedRgbc{
            static_cast<float>(rawRgbc.r) / clear * 255.0f,
            static_cast<float>(rawRgbc.g) / clear * 255.0f,
            static_cast<float>(rawRgbc.b) / clear * 255.0f,
            rawRgbc.c
        };
        Log.verboseln("Normalized Values: r: %F, g: %F, b: %F", normalizedRgbc.r, normalizedRgbc.g, normalizedRgbc.b);
        return normalizedRgbc;
    }

    /**
     * @brief Converts normalized RGB to a color
     *
     * @return Closest matching color of the defined colors
     */
    inline static Color classify(const NormalizedRgbc& normalizedRgbc)
    {
        auto bestColorMatch = Color::Unknown;
        float bestDistance = MAX_DISTANCE;

        for (const ColorMapping& colorMapping : COLOR_MAPPINGS)
        {
            if (colorMapping.color == Color::Black
                || colorMapping.color == Color::White
                || colorMapping.color == Color::Brown)
            {
                continue;
            }

            const float distance = fabsf(normalizedRgbc.r - colorMapping.r)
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

        // black brown and white are special cases because their normalized RGB values are difficult to distinguish
        // so brightness is what determines the reading
        if (normalizedRgbc.c < BLACK_BROWN_C_THRESHOLD)
        {
            return Color::Black;
        }
        if (normalizedRgbc.c < BROWN_WHITE_C_THRESHOLD)
        {
            return Color::Brown;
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
        case Color::Brown: return "BROWN";
        case Color::Unknown: return "UNKNOWN";
        }

        Log.errorln("New value has been added to Color enum, it must be added to toString()'s switch");
        return "UNKNOWN";
    }
}


#endif //H2_ROVER_PROJECT_COLOR_H
