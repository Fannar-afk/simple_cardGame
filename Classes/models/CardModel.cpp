#include "CardModel.h"
#include "cocos2d.h"

CardModel::CardModel()
    : _cardId(-1)
    , _face(CFT_NONE)
    , _suit(CST_NONE)
    , _isFlipped(false)
    , _position(0, 0)
{
}

CardModel::CardModel(int cardId, int face, int suit, bool isFlipped)
    : _cardId(cardId)
    , _face(face)
    , _suit(suit)
    , _isFlipped(isFlipped)
    , _position(0, 0)
{
}

CardModel::~CardModel()
{
}

bool CardModel::isMatch(const CardModel& other) const
{
    int faceValue1 = getFaceValue();
    int faceValue2 = other.getFaceValue();
    
    // 点数差1即可匹配
    int diff = abs(faceValue1 - faceValue2);
    return diff == 1;
}

int CardModel::getFaceValue() const
{
    // A=1, 2-10对应数值, J=11, Q=12, K=13
    if (_face == CFT_ACE) return 1;
    if (_face >= CFT_TWO && _face <= CFT_TEN)
    {
        return _face; // 2-10直接对应
    }
    if (_face == CFT_JACK) return 11;
    if (_face == CFT_QUEEN) return 12;
    if (_face == CFT_KING) return 13;
    return 0;
}








