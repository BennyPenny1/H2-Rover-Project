#ifndef H2_ROVER_PROJECT_COLOR_H
#define H2_ROVER_PROJECT_COLOR_H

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

static constexpr ColorMapping COLOR_MAPPINGS[] =
{
    {Color::Black, 75, 98, 79},
    {Color::White, 63, 101, 84},
    {Color::Purple, 59, 79, 121},
    {Color::Red, 151, 59, 55},
    {Color::Green, 61, 135, 52},
    {Color::Blue, 31, 84, 139},
    {Color::Yellow, 91, 115, 39},
    {Color::Pink, 109, 71, 77},
};
static constexpr float MAX_DISTANCE = 20; // max distance from reference before declaring color as unknown
static constexpr uint16_t BLACK_WHITE_C_THRESHOLD = 450; // if c is more than this, we consider it white, else black


inline static NormalizedRgbc normalizeRawRgbc(const RawRgbc& rawRgbc)
{
    // Avoid divide by zero errors ... if clear = 0 return black
    if (rawRgbc.c == 0)
    {
        return NormalizedRgbc{0, 0, 0, 0};
    }

    auto clear = static_cast<float>(rawRgbc.c);

    return NormalizedRgbc{
        (float)rawRgbc.r / clear * 255,
        (float)rawRgbc.g / clear * 255,
        (float)rawRgbc.b / clear * 255,
        rawRgbc.c
    };
}

inline static Color NormalizedRgbcToColor(const NormalizedRgbc& normalizedRgbc)
{
    Color bestColorMatch = Color::Unknown;
    float bestDistance = MAX_DISTANCE;

    for (const ColorMapping& colorMapping : COLOR_MAPPINGS)
    {
        float distance = fabsf(normalizedRgbc.r - colorMapping.r)
            + fabsf(normalizedRgbc.g - colorMapping.g)
            + fabsf(normalizedRgbc.b - colorMapping.b);


        if (distance < bestDistance)
        {
            bestDistance = distance;
            bestColorMatch = colorMapping.color;
        }
    }

    if (bestColorMatch == Color::Black || bestColorMatch == Color::White)
    {
        return normalizedRgbc.c > BLACK_WHITE_C_THRESHOLD ? Color::White : Color::Black;
    }

    return bestColorMatch;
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
    default: return "UNKNOWN";
    }
}


#endif //H2_ROVER_PROJECT_COLOR_H
