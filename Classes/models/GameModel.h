#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include "CardModel.h"
#include <vector>

/**
 * @brief 游戏运行时数据模型
 * 职责：存储游戏的所有运行时数据
 *
 * 包含：
 * - 主牌区卡牌列表（桌面上的牌）
 * - 备用牌堆列表（备用牌堆）
 * - 当前底牌（栈顶牌）
 */
class GameModel
{
public:
    GameModel();
    ~GameModel();

    // ========== 获取器 ==========

    /**
     * @brief 获取主牌区卡牌列表
     */
    const std::vector<CardModel*>& getPlayfieldCards() const { return _playfieldCards; }

    /**
     * @brief 获取备用牌堆列表
     */
    const std::vector<CardModel*>& getStackCards() const { return _stackCards; }

    /**
     * @brief 获取当前底牌（栈顶牌）
     */
    CardModel* getCurrentTrayCard() const { return _currentTrayCard; }

    // ========== 主牌区管理 ==========

    /**
     * @brief 添加卡牌到主牌区
     */
    void addPlayfieldCard(CardModel* card);

    /**
     * @brief 根据ID从主牌区移除卡牌
     * @return 成功移除返回true
     */
    bool removePlayfieldCard(int cardId);

    /**
     * @brief 根据ID查找主牌区的卡牌
     */
    CardModel* findPlayfieldCard(int cardId) const;

    // ========== 备用牌堆管理 ==========

    /**
     * @brief 添加卡牌到备用牌堆
     */
    void addStackCard(CardModel* card);

    /**
     * @brief 从备用牌堆取出顶部卡牌
     * @return 顶部卡牌，如果牌堆为空则返回nullptr
     */
    CardModel* popStackCard();

    /**
     * @brief 检查备用牌堆是否为空
     */
    bool isStackEmpty() const { return _stackCards.empty(); }

    // ========== 底牌管理 ==========

    /**
     * @brief 设置当前底牌
     * 注意：会自动删除旧的底牌（如果存在）
     */
    void setCurrentTrayCard(CardModel* card)
    {
        // 删除旧的底牌（避免内存泄漏）
        if (_currentTrayCard && _currentTrayCard != card)
        {
            delete _currentTrayCard;
        }
        _currentTrayCard = card;
    }

    // ========== 清理 ==========

    /**
     * @brief 清空所有数据并释放内存
     */
    void clear();

private:
    std::vector<CardModel*> _playfieldCards;    // 主牌区卡牌列表
    std::vector<CardModel*> _stackCards;        // 备用牌堆列表
    CardModel* _currentTrayCard;                // 当前底牌
};

#endif // __GAME_MODEL_H__
