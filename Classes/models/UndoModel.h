#ifndef UNDO_MODEL_H
#define UNDO_MODEL_H

#include "cocos2d.h"  // 使用 cocos2d::Vec2 需要包含此头文件

/**
 * 回退操作类型
 */
enum UndoActionType
{
    UAT_NONE = 0,
    UAT_STACK_REPLACE,      // 手牌区翻牌替换
    UAT_PLAYFIELD_MATCH     // 桌面牌和手牌区匹配
};

/**
 * 回退数据模型
 * 职责：存储单次操作的回退信息
 */
class UndoModel
{
public:
    UndoActionType _actionType;  // 操作类型
    int _cardId;                 // 操作的卡牌ID
    int _targetCardId;           // 目标卡牌ID（如果有）
    cocos2d::Vec2 _originalPosition; // 原始位置
    cocos2d::Vec2 _targetPosition;   // 目标位置
    
    UndoModel();
    UndoModel(UndoActionType actionType, int cardId, int targetCardId, 
              const cocos2d::Vec2& originalPos, const cocos2d::Vec2& targetPos);
    ~UndoModel();
};

#endif // UNDO_MODEL_H

