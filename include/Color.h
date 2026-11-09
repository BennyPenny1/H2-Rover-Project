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

struct RGB
{
    float r;
    float g;
    float b;
};

struct ColorMapping
{
    Color color;
    RGB rgb;
};

static constexpr ColorMapping COLOR_MAPPINGS[] =
{
    { Color::Black,  78,  103,  83},
    { Color::White,   62,  101,  84},
    { Color::Purple, 58,  78,  119},
    { Color::Red,    125,  74,  67},
    { Color::Green,  55, 129,  66},
    { Color::Blue,    40,  87, 128},
    { Color::Yellow, 90,  112,  42},
    { Color::Pink,   101,  67,  88},
};
static constexpr uint8_t MAX_DISTANCE = 20; // max distance from reference before declaring color as unknown


inline static Color RGBtoColor(RGB rgb)
{
    Color bestColorMatch = Color::Unknown;
    float bestDistance = MAX_DISTANCE;

    for (ColorMapping colorMapping : COLOR_MAPPINGS)
    {
        float distance = fabsf(rgb.r - colorMapping.rgb.r)
        + fabsf(rgb.g - colorMapping.rgb.g)
        + fabsf(rgb.b - colorMapping.rgb.b);

        if (distance < bestDistance)
        {
            bestDistance = distance;
            bestColorMatch = colorMapping.color;
        }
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
