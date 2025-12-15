#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "models/CardModel.h"

/**
 * @brief 卡牌视图类
 * 职责：显示单张卡牌的UI
 *
 * 卡牌由四层组成：
 * - 底图（card_general.png）
 * - 小数字（左上角，small_red_A.png等）
 * - 花色（右上角，heart.png等）
 * - 大数字（中间，big_red_A.png等）
 */
class CardView : public cocos2d::Node
{
public:
    /**
     * @brief 创建卡牌视图
     * @param cardModel 卡牌数据模型
     * @return 卡牌视图实例
     */
    static CardView* create(const CardModel* cardModel);

    /**
     * @brief 初始化卡牌视图
     * @param cardModel 卡牌数据模型
     */
    bool init(const CardModel* cardModel);

    /**
     * @brief 更新卡牌显示（重新加载图片）
     * @param cardModel 卡牌数据模型
     */
    void updateCard(const CardModel* cardModel);

    /**
     * @brief 移动到指定位置（带动画）
     * @param targetPos 目标位置
     * @param duration 动画时长（默认0.3秒）
     */
    void moveToPosition(const cocos2d::Vec2& targetPos, float duration = 0.3f);

private:
    CardView();
    virtual ~CardView();

    cocos2d::Sprite* _backgroundSprite;    // 底图精灵
    cocos2d::Sprite* _smallNumberSprite;   // 小数字精灵（左上角）
    cocos2d::Sprite* _suitSprite;          // 花色精灵（右上角）
    cocos2d::Sprite* _numberSprite;        // 大数字精灵（中间）

    const CardModel* _cardModel;           // 关联的卡牌数据（不拥有所有权）
};

#endif // __CARD_VIEW_H__
