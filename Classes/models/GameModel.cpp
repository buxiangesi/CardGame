#include "GameModel.h"

GameModel::GameModel()
    : _currentTrayCard(nullptr)
{
}

GameModel::~GameModel()
{
    clear();
}

void GameModel::addPlayfieldCard(CardModel* card)
{
    if (card)
    {
        _playfieldCards.push_back(card);
    }
}

bool GameModel::removePlayfieldCard(int cardId)
{
    for (auto it = _playfieldCards.begin(); it != _playfieldCards.end(); ++it)
    {
        if ((*it)->getId() == cardId)
        {
            _playfieldCards.erase(it);
            return true;
        }
    }
    return false;
}

CardModel* GameModel::findPlayfieldCard(int cardId) const
{
    for (auto card : _playfieldCards)
    {
        if (card->getId() == cardId)
        {
            return card;
        }
    }
    return nullptr;
}

void GameModel::addStackCard(CardModel* card)
{
    if (card)
    {
        _stackCards.push_back(card);
    }
}

CardModel* GameModel::popStackCard()
{
    if (_stackCards.empty())
    {
        return nullptr;
    }

    CardModel* card = _stackCards.back();
    _stackCards.pop_back();
    return card;
}

void GameModel::clear()
{
    // 删除所有主牌区卡牌
    for (auto card : _playfieldCards)
    {
        delete card;
    }
    _playfieldCards.clear();

    // 删除所有备用牌堆卡牌
    for (auto card : _stackCards)
    {
        delete card;
    }
    _stackCards.clear();

    // 删除底牌
    if (_currentTrayCard)
    {
        delete _currentTrayCard;
        _currentTrayCard = nullptr;
    }
}
