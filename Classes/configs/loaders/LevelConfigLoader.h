#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include "configs/models/LevelConfig.h"
#include "json/document.h"
#include <string>

/**
 * @brief Level configuration loader
 * Responsibility: Load level data from JSON configuration files
 *
 * JSON format example:
 * {
 *   "Playfield": [
 *     {"CardFace": 12, "CardSuit": 0, "Position": {"x": 250, "y": 1000}}
 *   ],
 *   "Stack": [
 *     {"CardFace": 2, "CardSuit": 0, "Position": {"x": 0, "y": 0}}
 *   ]
 * }
 */
class LevelConfigLoader
{
public:
    /**
     * @brief Load level configuration from JSON file
     * @param filename JSON config file path (relative to Resources directory)
     * @return Loaded config object pointer on success, nullptr on failure
     *
     * Caller is responsible for deleting the returned object
     */
    static LevelConfig* loadLevelConfig(const std::string& filename);

private:
    /**
     * @brief Parse single card JSON data
     */
    static CardConfigData parseCardData(const rapidjson::Value& cardJson);
};

#endif // __LEVEL_CONFIG_LOADER_H__
