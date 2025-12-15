#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "cocos2d.h"
#include "utils/CardDefines.h"

/**
 * @brief 卡牌运行时数据模型
 * 职责：存储单张卡牌的运行时数据
 *
 * 包含：
 * - 卡牌ID（唯一标识符）
 * - 点数和花色
 * - 当前位置
 * - 状态信息（是否翻开、是否可点击等）
 */
class CardModel
{
public:
    /**
     * @brief 构造函数
     * @param id 卡牌唯一ID
     * @param face 卡牌点数
     * @param suit 卡牌花色
     * @param position 卡牌位置
     */
    CardModel(int id, CardFaceType face, CardSuitType suit, const cocos2d::Vec2& position);

    ~CardModel();

    // ========== 获取器 ==========

    /**
     * @brief 获取卡牌ID
     */
    int getId() const { return _id; }

    /**
     * @brief 获取卡牌点数
     */
    CardFaceType getFace() const { return _face; }

    /**
     * @brief 获取卡牌花色
     */
    CardSuitType getSuit() const { return _suit; }

    /**
     * @brief 获取卡牌位置
     */
    const cocos2d::Vec2& getPosition() const { return _position; }

    /**
     * @brief 判断卡牌是否翻开
     */
    bool isFaceUp() const { return _isFaceUp; }

    /**
     * @brief 判断卡牌是否可点击
     */
    bool isClickable() const { return _isClickable; }

    // ========== 设置器 ==========

    /**
     * @brief 设置卡牌位置
     */
    void setPosition(const cocos2d::Vec2& position) { _position = position; }

    /**
     * @brief 设置卡牌翻开状态
     */
    void setFaceUp(bool faceUp) { _isFaceUp = faceUp; }

    /**
     * @brief 设置卡牌可点击状态
     */
    void setClickable(bool clickable) { _isClickable = clickable; }

    // ========== 业务方法 ==========

    /**
     * @brief 判断是否可以与另一张牌匹配
     * @param otherCard 目标卡牌
     * @return 如果点数差为1（无视花色）返回true
     *
     * 例如：A可以匹配2，2可以匹配A或3，K可以匹配Q
     */
    bool canMatchWith(const CardModel* otherCard) const;

private:
    int _id;                        // 卡牌唯一ID
    CardFaceType _face;             // 卡牌点数
    CardSuitType _suit;             // 卡牌花色
    cocos2d::Vec2 _position;        // 卡牌位置
    bool _isFaceUp;                 // 是否翻开
    bool _isClickable;              // 是否可点击
};

#endif // __CARD_MODEL_H__
