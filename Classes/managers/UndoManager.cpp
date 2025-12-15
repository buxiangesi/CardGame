#include "UndoManager.h"

// ========== GameState 实现 ==========

GameState::GameState()
    : trayCard(nullptr)
{
}

GameState::~GameState()
{
    // 释放所有卡牌的克隆对象
    for (CardModel* card : playfieldCards)
    {
        delete card;
    }
    playfieldCards.clear();

    for (CardModel* card : stackCards)
    {
        delete card;
    }
    stackCards.clear();

    if (trayCard)
    {
        delete trayCard;
        trayCard = nullptr;
    }
}

GameState* GameState::createFromModel(const GameModel* model)
{
    GameState* state = new GameState();

    // 克隆牌面区卡牌
    const std::vector<CardModel*>& playfieldCards = model->getPlayfieldCards();
    for (const CardModel* card : playfieldCards)
    {
        state->playfieldCards.push_back(cloneCard(card));
    }

    // 克隆牌堆区卡牌
    const std::vector<CardModel*>& stackCards = model->getStackCards();
    for (const CardModel* card : stackCards)
    {
        state->stackCards.push_back(cloneCard(card));
    }

    // 克隆托盘卡牌
    if (model->getCurrentTrayCard())
    {
        state->trayCard = cloneCard(model->getCurrentTrayCard());
    }

    return state;
}

void GameState::restoreToModel(GameModel* model) const
{
    // 清空旧数据
    model->clear();

    // 恢复牌面区卡牌
    for (const CardModel* card : playfieldCards)
    {
        model->addPlayfieldCard(cloneCard(card));
    }

    // 恢复牌堆区卡牌
    for (const CardModel* card : stackCards)
    {
        model->addStackCard(cloneCard(card));
    }

    // 恢复托盘卡牌
    if (trayCard)
    {
        model->setCurrentTrayCard(cloneCard(trayCard));
    }
}

CardModel* GameState::cloneCard(const CardModel* card)
{
    if (!card)
    {
        return nullptr;
    }

    // 创建新的卡牌对象，复制所有属性
    CardModel* clone = new CardModel(
        card->getId(),
        card->getFace(),
        card->getSuit(),
        card->getPosition()
    );

    clone->setFaceUp(card->isFaceUp());
    clone->setClickable(card->isClickable());

    return clone;
}

// ========== UndoManager 实现 ==========

UndoManager::UndoManager()
{
}

UndoManager::~UndoManager()
{
    clear();
}

void UndoManager::saveState(const GameModel* model)
{
    // 创建当前状态快照
    GameState* state = GameState::createFromModel(model);

    // 保存到撤销栈
    _undoStack.push_back(state);

    // 清空重做栈（因为执行了新操作，旧的重做历史失效）
    clearRedoStack();

    CCLOG("UndoManager::saveState - Saved state (undo stack size: %d)", getUndoStackSize());
}

bool UndoManager::undo(GameModel* model)
{
    // 至少需要2个状态才能撤销（当前状态 + 上一个状态）
    if (!canUndo())
    {
        CCLOG("UndoManager::undo - Cannot undo (stack size: %d)", getUndoStackSize());
        return false;
    }

    // 弹出当前状态，保存到重做栈
    GameState* currentState = _undoStack.back();
    _undoStack.pop_back();
    _redoStack.push_back(currentState);

    // 获取上一个状态并恢复
    GameState* previousState = _undoStack.back();
    previousState->restoreToModel(model);

    CCLOG("UndoManager::undo - Undone (undo stack: %d, redo stack: %d)",
        getUndoStackSize(), getRedoStackSize());

    return true;
}

bool UndoManager::redo(GameModel* model)
{
    if (!canRedo())
    {
        CCLOG("UndoManager::redo - Cannot redo (redo stack size: %d)", getRedoStackSize());
        return false;
    }

    // 从重做栈弹出状态
    GameState* nextState = _redoStack.back();
    _redoStack.pop_back();

    // 恢复状态并保存到撤销栈
    nextState->restoreToModel(model);
    _undoStack.push_back(nextState);

    CCLOG("UndoManager::redo - Redone (undo stack: %d, redo stack: %d)",
        getUndoStackSize(), getRedoStackSize());

    return true;
}

void UndoManager::clear()
{
    clearUndoStack();
    clearRedoStack();
}

void UndoManager::clearUndoStack()
{
    for (GameState* state : _undoStack)
    {
        delete state;
    }
    _undoStack.clear();
}

void UndoManager::clearRedoStack()
{
    for (GameState* state : _redoStack)
    {
        delete state;
    }
    _redoStack.clear();
}
