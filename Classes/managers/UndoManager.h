#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include "models/GameModel.h"
#include <vector>
#include <stack>

/**
 * @brief 游戏状态快照
 * 保存某一时刻游戏的完整状态
 */
struct GameState
{
    std::vector<CardModel*> playfieldCards;  // 牌面区卡牌快照
    std::vector<CardModel*> stackCards;      // 牌堆区卡牌快照
    CardModel* trayCard;                     // 托盘卡牌快照

    GameState();
    ~GameState();

    /**
     * @brief 从 GameModel 创建快照
     */
    static GameState* createFromModel(const GameModel* model);

    /**
     * @brief 将快照恢复到 GameModel
     */
    void restoreToModel(GameModel* model) const;

    /**
     * @brief 深拷贝卡牌
     */
    static CardModel* cloneCard(const CardModel* card);
};

/**
 * @brief 撤销/重做管理器
 * 职责：管理游戏状态历史，实现撤销和重做功能
 *
 * 设计：
 * - 使用状态快照模式
 * - 维护一个历史记录栈
 * - 支持 Undo（撤销）和 Redo（重做）
 */
class UndoManager
{
public:
    UndoManager();
    ~UndoManager();

    /**
     * @brief 保存当前游戏状态
     * @param model 游戏数据模型
     *
     * 注意：保存状态后会清空重做栈
     */
    void saveState(const GameModel* model);

    /**
     * @brief 撤销到上一个状态
     * @param model 游戏数据模型
     * @return 是否成功撤销
     */
    bool undo(GameModel* model);

    /**
     * @brief 重做到下一个状态
     * @param model 游戏数据模型
     * @return 是否成功重做
     */
    bool redo(GameModel* model);

    /**
     * @brief 检查是否可以撤销
     */
    bool canUndo() const { return _undoStack.size() > 1; }

    /**
     * @brief 检查是否可以重做
     */
    bool canRedo() const { return !_redoStack.empty(); }

    /**
     * @brief 清空所有历史记录
     */
    void clear();

    /**
     * @brief 获取撤销栈大小（用于调试）
     */
    int getUndoStackSize() const { return static_cast<int>(_undoStack.size()); }

    /**
     * @brief 获取重做栈大小（用于调试）
     */
    int getRedoStackSize() const { return static_cast<int>(_redoStack.size()); }

private:
    /**
     * @brief 清空撤销栈
     */
    void clearUndoStack();

    /**
     * @brief 清空重做栈
     */
    void clearRedoStack();

    std::vector<GameState*> _undoStack;  // 撤销栈（保存历史状态）
    std::vector<GameState*> _redoStack;  // 重做栈（保存被撤销的状态）
};

#endif // __UNDO_MANAGER_H__
