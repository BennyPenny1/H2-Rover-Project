#ifndef H2_ROVER_PROJECT_PATHPLAN_H
#define H2_ROVER_PROJECT_PATHPLAN_H

/**
 * @brief Constants for controlling which path the rover plans to take
 */
namespace PathPlan
{
    enum class Difficulty
    {
        Easy,
        Medium,
        Hard
    };

    /**
     * @brief Converts PathDifficulty (enum) to a string
     */
    inline const char* toString(Difficulty difficulty)
    {
        switch (difficulty)
        {
        case Difficulty::Easy: return "Easy";
        case Difficulty::Medium: return "Medium";
        case Difficulty::Hard: return "Hard";
        }
        return "Unknown";
    }

    /**
     * @brief One attempt at a path
     */
    struct Plan
    {
        Difficulty difficulty;
        bool skipDataTransmission;
    };

    /// The path attempts to be run in order
    constexpr Plan Plans[] = {
        {Difficulty::Easy, false},
        {Difficulty::Medium, false},
        {Difficulty::Hard, false},
    };
}

#endif //H2_ROVER_PROJECT_PATHPLAN_H
