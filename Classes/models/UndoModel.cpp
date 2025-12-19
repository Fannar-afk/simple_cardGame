#include "UndoModel.h"
#include "cocos2d.h"

UndoModel::UndoModel()
    : _actionType(UAT_NONE)
    , _cardId(-1)
    , _targetCardId(-1)
    , _originalPosition(0, 0)
    , _targetPosition(0, 0)
{
}

UndoModel::UndoModel(UndoActionType actionType, int cardId, int targetCardId,
                     const cocos2d::Vec2& originalPos, const cocos2d::Vec2& targetPos)
    : _actionType(actionType)
    , _cardId(cardId)
    , _targetCardId(targetCardId)
    , _originalPosition(originalPos)
    , _targetPosition(targetPos)
{
}

UndoModel::~UndoModel()
{
}








