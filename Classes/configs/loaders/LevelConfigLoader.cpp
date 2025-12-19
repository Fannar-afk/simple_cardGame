#include "LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/document.h"
#include "json/rapidjson.h"
#include <string>
#include <sstream>

using namespace rapidjson;

LevelConfig* LevelConfigLoader::loadLevelConfig(int levelId)
{
    // 构建配置文件路径
    char path[128];
    snprintf(path, sizeof(path), "levels/level_%d.json", levelId);
    
    std::string fullPath = cocos2d::FileUtils::getInstance()->fullPathForFilename(path);
    if (fullPath.empty())
    {
        cocos2d::log("LevelConfigLoader: Failed to find config file: %s", path);
        return nullptr;
    }
    
    std::string jsonStr = cocos2d::FileUtils::getInstance()->getStringFromFile(fullPath);
    if (jsonStr.empty())
    {
        cocos2d::log("LevelConfigLoader: Failed to read config file: %s", path);
        return nullptr;
    }
    
    return loadFromJsonString(jsonStr);
}

LevelConfig* LevelConfigLoader::loadFromJsonString(const std::string& jsonStr)
{
    // 使用rapidjson解析JSON字符串
    Document doc;
    doc.Parse(jsonStr.c_str());
    
    if (doc.HasParseError() || !doc.IsObject())
    {
        cocos2d::log("LevelConfigLoader: Failed to parse JSON string");
        return nullptr;
    }
    
    LevelConfig* config = new LevelConfig();
    
    // 解析Playfield
    if (doc.HasMember("Playfield") && doc["Playfield"].IsArray())
    {
        const Value& playfieldArray = doc["Playfield"];
        for (SizeType i = 0; i < playfieldArray.Size(); i++)
        {
            const Value& cardObj = playfieldArray[i];
            if (cardObj.IsObject())
            {
                CardPositionConfig cardConfig;
                if (cardObj.HasMember("CardFace") && cardObj["CardFace"].IsInt())
                {
                    cardConfig.CardFace = cardObj["CardFace"].GetInt();
                }
                if (cardObj.HasMember("CardSuit") && cardObj["CardSuit"].IsInt())
                {
                    cardConfig.CardSuit = cardObj["CardSuit"].GetInt();
                }
                if (cardObj.HasMember("Position") && cardObj["Position"].IsObject())
                {
                    const rapidjson::Value& posObj = cardObj["Position"];
                    if (posObj.HasMember("x") && posObj["x"].IsNumber())
                    {
                        cardConfig.Position.x = posObj["x"].GetFloat();
                    }
                    if (posObj.HasMember("y") && posObj["y"].IsNumber())
                    {
                        cardConfig.Position.y = posObj["y"].GetFloat();
                    }
                }
                config->Playfield.push_back(cardConfig);
            }
        }
    }
    
    // 解析Stack
    if (doc.HasMember("Stack") && doc["Stack"].IsArray())
    {
        const Value& stackArray = doc["Stack"];
        for (SizeType i = 0; i < stackArray.Size(); i++)
        {
            const Value& cardObj = stackArray[i];
            if (cardObj.IsObject())
            {
                CardPositionConfig cardConfig;
                if (cardObj.HasMember("CardFace") && cardObj["CardFace"].IsInt())
                {
                    cardConfig.CardFace = cardObj["CardFace"].GetInt();
                }
                if (cardObj.HasMember("CardSuit") && cardObj["CardSuit"].IsInt())
                {
                    cardConfig.CardSuit = cardObj["CardSuit"].GetInt();
                }
                if (cardObj.HasMember("Position") && cardObj["Position"].IsObject())
                {
                    const rapidjson::Value& posObj = cardObj["Position"];
                    if (posObj.HasMember("x") && posObj["x"].IsNumber())
                    {
                        cardConfig.Position.x = posObj["x"].GetFloat();
                    }
                    if (posObj.HasMember("y") && posObj["y"].IsNumber())
                    {
                        cardConfig.Position.y = posObj["y"].GetFloat();
                    }
                }
                config->Stack.push_back(cardConfig);
            }
        }
    }
    
    return config;
}
