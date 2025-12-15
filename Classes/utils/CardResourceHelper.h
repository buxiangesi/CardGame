#ifndef __CARD_RESOURCE_HELPER_H__
#define __CARD_RESOURCE_HELPER_H__

#include "CardDefines.h"
#include <string>

/**
 * @brief 卡牌资源路径辅助类
 * 职责：根据卡牌数据生成正确的图片资源路径
 *
 * 资源结构：
 * - card/res/res/card_general.png          卡牌底图
 * - card/res/res/number/big_red_A.png      点数图片
 * - card/res/res/suits/heart.png           花色图片
 */
class CardResourceHelper
{
public:
    /**
     * @brief 获取卡牌底图路径
     */
    static std::string getCardBackgroundPath();

    /**
     * @brief 获取点数图片路径
     * @param face 卡牌点数
     * @param suit 卡牌花色
     * @param isBig 是否使用大号点数（默认true）
     * @return 点数图片路径，例如："card/res/res/number/big_red_A.png"
     */
    static std::string getCardNumberPath(CardFaceType face, CardSuitType suit, bool isBig = true);

    /**
     * @brief 获取花色图片路径
     * @param suit 卡牌花色
     * @return 花色图片路径，例如："card/res/res/suits/heart.png"
     */
    static std::string getCardSuitPath(CardSuitType suit);

private:
    /**
     * @brief 将点数枚举转换为字符串
     * @param face 卡牌点数
     * @return 点数字符串，例如："A", "2", "10", "J"
     */
    static std::string faceToString(CardFaceType face);

    /**
     * @brief 将花色枚举转换为字符串
     * @param suit 卡牌花色
     * @return 花色字符串，例如："club", "heart"
     */
    static std::string suitToString(CardSuitType suit);

    /**
     * @brief 判断花色是否为红色（红桃或方块）
     */
    static bool isRedSuit(CardSuitType suit);
};

#endif // __CARD_RESOURCE_HELPER_H__
