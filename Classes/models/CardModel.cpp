#include "CardModel.h"
#include <cmath>

CardModel::CardModel(int id, CardFaceType face, CardSuitType suit, const cocos2d::Vec2& position)
    : _id(id)
    , _face(face)
    , _suit(suit)
    , _position(position)
    , _isFaceUp(true)       // 默认：正面朝上
    , _isClickable(true)    // 默认：可点击
{
}

CardModel::~CardModel()
{
}

bool CardModel::canMatchWith(const CardModel* otherCard) const
{
    if (!otherCard)
    {
        return false;
    }

    // 检查点数差值是否恰好为1
    // A(0)可以匹配2(1)，2(1)可以匹配A(0)或3(2)，K(12)可以匹配Q(11)
    int faceDiff = std::abs(static_cast<int>(_face) - static_cast<int>(otherCard->getFace()));

    return faceDiff == 1;
}
