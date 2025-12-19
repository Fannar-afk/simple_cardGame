#ifndef CARD_RES_CONFIG_H
#define CARD_RES_CONFIG_H

#include "cocos2d.h"

/**
 * 卡牌UI资源配置类
 * 职责：存储卡牌相关的UI资源路径配置
 */
class CardResConfig
{
public:
    static const std::string kCardBackPath;      // 卡牌背面/通用背景路径
    static const std::string kCardFrontPathPrefix; // 卡牌正面路径前缀
    
    /**
     * 获取卡牌正面背景图片路径
     * @param face 卡牌点数 (0-13)
     * @param suit 卡牌花色 (0-3)
     * @return 图片路径（背景图）
     */
    static std::string getCardFrontPath(int face, int suit);
    
    /**
     * 获取数字图片路径
     * @param face 卡牌点数 (0-13)
     * @param isBig 是否为大号数字（true=大号，false=小号）
     * @param isRed 是否为红色（true=红色，false=黑色）
     * @return 数字图片路径
     */
    static std::string getNumberImagePath(int face, bool isBig, bool isRed);
    
    /**
     * 获取花色图片路径
     * @param suit 卡牌花色 (0-3)
     * @return 花色图片路径
     */
    static std::string getSuitImagePath(int suit);
};

#endif // CARD_RES_CONFIG_H








