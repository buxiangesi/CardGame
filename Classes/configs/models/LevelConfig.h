#ifndef __LEVEL_CONFIG_H__
#define __LEVEL_CONFIG_H__

#include "cocos2d.h"
#include "utils/CardDefines.h"
#include <vector>

/**
 * @brief 卡牌配置数据结构
 * 包含卡牌的点数、花色和位置信息
 */
struct CardConfigData
{
    CardFaceType face;      // 卡牌点数
    CardSuitType suit;      // 卡牌花色
    cocos2d::Vec2 position; // 卡牌位置

    CardConfigData()
        : face(CFT_NONE)
        , suit(CST_NONE)
        , position(cocos2d::Vec2::ZERO)
    {}

    CardConfigData(CardFaceType f, CardSuitType s, const cocos2d::Vec2& pos)
        : face(f)
        , suit(s)
        , position(pos)
    {}
};

/**
 * @brief 关卡配置类
 * 职责：存储关卡的静态配置数据
 * - 主牌区卡牌列表
 * - 备用牌堆卡牌列表
 */
class LevelConfig
{
public:
    LevelConfig();
    ~LevelConfig();

    /**
     * @brief 获取主牌区卡牌列表
     */
    const std::vector<CardConfigData>& getPlayfieldCards() const { return _playfieldCards; }

    /**
     * @brief 获取备用牌堆卡牌列表
     */
    const std::vector<CardConfigData>& getStackCards() const { return _stackCards; }

    /**
     * @brief 添加卡牌到主牌区
     */
    void addPlayfieldCard(const CardConfigData& card);

    /**
     * @brief 添加卡牌到备用牌堆
     */
    void addStackCard(const CardConfigData& card);

    /**
     * @brief 清空所有配置数据
     */
    void clear();

private:
    std::vector<CardConfigData> _playfieldCards;    // 主牌区卡牌列表
    std::vector<CardConfigData> _stackCards;        // 备用牌堆卡牌列表
};

#endif // __LEVEL_CONFIG_H__
