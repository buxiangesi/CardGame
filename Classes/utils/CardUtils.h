#ifndef __CARD_UTILS_H__
#define __CARD_UTILS_H__

#include "CardDefines.h"

/**
 * @brief 卡牌工具类
 * 提供卡牌相关的通用功能，如匹配判断
 */
class CardUtils
{
public:
    /**
     * @brief 判断两张牌是否可以匹配
     * @param face1 第一张牌的点数
     * @param face2 第二张牌的点数
     * @return true 如果点数相差为1（不考虑花色），false 否则
     *
     * 匹配规则：两张牌点数相差为1即可匹配
     * 例如：8可以匹配7或9
     * 注意：A和K不循环（A只能匹配2，K只能匹配Q）
     */
    static bool canMatch(CardFaceType face1, CardFaceType face2)
    {
        if (face1 == CFT_NONE || face2 == CFT_NONE)
            return false;

        int diff = abs(static_cast<int>(face1) - static_cast<int>(face2));
        return diff == 1;
    }

    /**
     * @brief 获取卡牌点数的显示字符串
     * @param face 卡牌点数
     * @return 点数的字符串表示（A、2-10、J、Q、K）
     */
    static const char* getFaceString(CardFaceType face)
    {
        switch (face)
        {
        case CFT_ACE:   return "A";
        case CFT_TWO:   return "2";
        case CFT_THREE: return "3";
        case CFT_FOUR:  return "4";
        case CFT_FIVE:  return "5";
        case CFT_SIX:   return "6";
        case CFT_SEVEN: return "7";
        case CFT_EIGHT: return "8";
        case CFT_NINE:  return "9";
        case CFT_TEN:   return "10";
        case CFT_JACK:  return "J";
        case CFT_QUEEN: return "Q";
        case CFT_KING:  return "K";
        default:        return "?";
        }
    }

    /**
     * @brief 获取花色的符号字符串
     * @param suit 花色类型
     * @return 花色符号（♣、♦、♥、♠）
     */
    static const char* getSuitString(CardSuitType suit)
    {
        switch (suit)
        {
        case CST_CLUBS:    return "♣";
        case CST_DIAMONDS: return "♦";
        case CST_HEARTS:   return "♥";
        case CST_SPADES:   return "♠";
        default:           return "?";
        }
    }
};

#endif // __CARD_UTILS_H__
