#ifndef CARD_MODEL_H
#define CARD_MODEL_H

#include "cocos2d.h" // 使用 cocos2d::Vec2 需要包含此头文件

/**
 * 卡牌花色类型
 */
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,      // 梅花
    CST_DIAMONDS,   // 方块
    CST_HEARTS,     // 红桃
    CST_SPADES,     // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

/**
 * 卡牌点数类型
 */
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

/**
 * 卡牌数据模型
 * 职责：存储卡牌的基础数据（点数、花色、位置等）
 */
class CardModel
{
public:
    int _cardId;           // 卡牌唯一ID
    int _face;             // 卡牌点数 (0-13)
    int _suit;             // 卡牌花色 (0-3)
    bool _isFlipped;       // 是否翻开
    cocos2d::Vec2 _position; // 卡牌位置
    
    CardModel();
    CardModel(int cardId, int face, int suit, bool isFlipped = true);
    ~CardModel();
    
    /**
     * 检查两张卡牌是否匹配（点数差1）
     * @param other 另一张卡牌
     * @return 是否匹配
     */
    bool isMatch(const CardModel& other) const;
    
    /**
     * 获取卡牌点数值（用于匹配判断）
     * @return 点数值，A=1, 2-10对应数值, J=11, Q=12, K=13
     */
    int getFaceValue() const;
};

#endif // CARD_MODEL_H

