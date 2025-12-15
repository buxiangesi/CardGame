#include "LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/document.h"

USING_NS_CC;

LevelConfig* LevelConfigLoader::loadLevelConfig(const std::string& filename)
{
    // 读取JSON文件内容
    std::string fullPath = FileUtils::getInstance()->fullPathForFilename(filename);
    std::string jsonStr = FileUtils::getInstance()->getStringFromFile(fullPath);

    if (jsonStr.empty())
    {
        CCLOG("LevelConfigLoader: Failed to read file: %s", filename.c_str());
        return nullptr;
    }

    // 解析JSON
    rapidjson::Document doc;
    doc.Parse<0>(jsonStr.c_str());

    if (doc.HasParseError())
    {
        CCLOG("LevelConfigLoader: JSON parse error: %d", doc.GetParseError());
        return nullptr;
    }

    // 创建配置对象
    LevelConfig* config = new (std::nothrow) LevelConfig();
    if (!config)
    {
        return nullptr;
    }

    // 解析Playfield（主牌区）
    if (doc.HasMember("Playfield") && doc["Playfield"].IsArray())
    {
        const rapidjson::Value& playfieldArray = doc["Playfield"];
        for (rapidjson::SizeType i = 0; i < playfieldArray.Size(); i++)
        {
            CardConfigData cardData = parseCardData(playfieldArray[i]);
            config->addPlayfieldCard(cardData);
        }
    }

    // 解析Stack（备用牌堆）
    if (doc.HasMember("Stack") && doc["Stack"].IsArray())
    {
        const rapidjson::Value& stackArray = doc["Stack"];
        for (rapidjson::SizeType i = 0; i < stackArray.Size(); i++)
        {
            CardConfigData cardData = parseCardData(stackArray[i]);
            config->addStackCard(cardData);
        }
    }

    CCLOG("LevelConfigLoader: Loaded %s successfully. Playfield: %zu cards, Stack: %zu cards",
        filename.c_str(),
        config->getPlayfieldCards().size(),
        config->getStackCards().size());

    return config;
}

CardConfigData LevelConfigLoader::parseCardData(const rapidjson::Value& cardJson)
{
    CardConfigData data;

    // 解析CardFace（点数）
    if (cardJson.HasMember("CardFace") && cardJson["CardFace"].IsInt())
    {
        int faceValue = cardJson["CardFace"].GetInt();
        data.face = static_cast<CardFaceType>(faceValue);
    }

    // 解析CardSuit（花色）
    if (cardJson.HasMember("CardSuit") && cardJson["CardSuit"].IsInt())
    {
        int suitValue = cardJson["CardSuit"].GetInt();
        data.suit = static_cast<CardSuitType>(suitValue);
    }

    // 解析Position（位置）
    if (cardJson.HasMember("Position") && cardJson["Position"].IsObject())
    {
        const rapidjson::Value& posObj = cardJson["Position"];
        float x = posObj.HasMember("x") ? posObj["x"].GetFloat() : 0.0f;
        float y = posObj.HasMember("y") ? posObj["y"].GetFloat() : 0.0f;
        data.position = Vec2(x, y);
    }

    return data;
}
