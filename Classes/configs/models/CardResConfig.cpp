#include "CardResConfig.h"

const std::string CardResConfig::kCardBackPath = "res/res/card_general.png";
const std::string CardResConfig::kCardFrontPathPrefix = "res/res/";

/**
 * 获取点数对应的数字名称
 */
static std::string getFaceName(int face)
{
    if (face == 0) return "A";      // ACE
    if (face >= 1 && face <= 9) return std::to_string(face + 1);  // 2-10
    if (face == 10) return "J";     // JACK
    if (face == 11) return "Q";     // QUEEN
    if (face == 12) return "K";      // KING
    return "A";
}

/**
 * 获取花色名称
 */
static std::string getSuitName(int suit)
{
    switch (suit)
    {
        case 0: return "club";      // 梅花
        case 1: return "diamond";  // 方块
        case 2: return "heart";     // 红桃
        case 3: return "spade";     // 黑桃
        default: return "club";
    }
}

/**
 * 判断点数是否为红色（红桃和方块）
 */
static bool isRedSuit(int suit)
{
    return suit == 1 || suit == 2;  // 方块=1, 红桃=2
}

std::string CardResConfig::getCardFrontPath(int face, int suit)
{
    // 资源结构：res/card_general.png (背景)
    //          res/number/big_black_A.png, small_red_2.png 等
    //          res/suits/diamond.png, heart.png 等
    // 
    // 由于资源是分离的，这里返回背景图片路径
    // 实际的数字和花色会在CardView中组合显示
    return kCardBackPath;  // 使用通用卡牌背景
}

std::string CardResConfig::getNumberImagePath(int face, bool isBig, bool isRed)
{
    // 获取数字图片路径
    // 例如：res/number/big_black_A.png 或 res/number/small_red_2.png
    std::string faceName = getFaceName(face);
    std::string size = isBig ? "big" : "small";
    std::string color = isRed ? "red" : "black";
    
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "res/res/number/%s_%s_%s.png", 
             size.c_str(), color.c_str(), faceName.c_str());
    return std::string(buffer);
}

std::string CardResConfig::getSuitImagePath(int suit)
{
    // 获取花色图片路径
    // 例如：res/suits/diamond.png
    std::string suitName = getSuitName(suit);
    
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "res/res/suits/%s.png", suitName.c_str());
    return std::string(buffer);
}








