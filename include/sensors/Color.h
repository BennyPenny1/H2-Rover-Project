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

struct RawRgbc
{
    uint16_t r, g, b, c;
};

struct NormalizedRgbc
{
    float r, g, b;
    uint16_t c;
};

struct ColorMapping
{
    Color color;
    float r, g, b;
};

static constexpr ColorMapping NORMAL_COLOR_MAPPINGS[] =
{
    {Color::Black, 77, 103, 73},
    {Color::White, 63, 101, 84},
    {Color::Purple, 66, 95, 100},
    {Color::Red, 151, 59, 55},
    {Color::Green, 70, 124, 57},
    {Color::Blue, 54, 94, 115},
    {Color::Yellow, 88, 117, 43},
    {Color::Pink, 97, 82, 77},
    {Color::Floor, 87.54, 101.49, 67,}
};

static constexpr ColorMapping TERRAIN_COLOR_MAPPINGS[] =
{
    {Color::Black, 83, 102, 77},
    {Color::White, 63, 101, 84},
    {Color::Purple, 73, 90, 109},
    {Color::Red, 151, 59, 55},
    {Color::Green, 70, 131, 53},
    {Color::Yellow, 91, 117, 42},
    {Color::Pink, 114, 75, 72},
    {Color::Floor, 82, 102.49, 71,}
};

static constexpr float MAX_DISTANCE = 30; // max distance from reference before declaring color as unknown
static constexpr uint16_t BLACK_FLOOR_C_THRESHOLD = 160; // if c is more than this, we consider it floor, else black
static constexpr uint16_t FLOOR_WHITE_C_THRESHOLD = 450;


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
        rawRgbc.c
    };
    Log.verboseln("Normalized Values: r: %F, g: %F, b: %F", normalizedRgbc.r, normalizedRgbc.g, normalizedRgbc.b);
    return normalizedRgbc;
}

inline static Color NormalizedRgbcToColor(const NormalizedRgbc& normalizedRgbc, bool terrain = false) {
    Color bestColorMatch = Color::Unknown;
    float bestDistance = MAX_DISTANCE;

    const ColorMapping* colorMappings = terrain ? TERRAIN_COLOR_MAPPINGS : NORMAL_COLOR_MAPPINGS;
    const size_t count = terrain
                             ? sizeof(TERRAIN_COLOR_MAPPINGS) / sizeof(TERRAIN_COLOR_MAPPINGS[0])
                             : sizeof(NORMAL_COLOR_MAPPINGS) / sizeof(NORMAL_COLOR_MAPPINGS[0]);

    for (size_t i = 0; i < count; i++)
    {
        const ColorMapping& colorMapping = colorMappings[i];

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
