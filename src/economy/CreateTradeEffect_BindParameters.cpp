#include "CreateTradeEffect_BindParameters.h"

constexpr unsigned int kTradeParamFromLength = 4u; // GUESS: length of source parameter name
constexpr unsigned int kTradeParamToLength = 2u; // GUESS: length of destination parameter name
constexpr unsigned int kTradeParamMerchantLength = 8u; // GUESS: length of merchant parameter name
constexpr unsigned int kTradeParamGoodsLength = 5u; // GUESS: length of goods parameter name

// Binds the source, destination, merchant, and goods parameters of the trade
// effect in order using their name strings and lengths. Returns 0 early if any
// of the first three calls returns a zero low byte, and otherwise returns the
// result of the fourth call.
extern "C" EU5_ABI unsigned int CreateTradeEffect_BindParameters(CCreateTradeEffect* self) {
    CreateTradeEffectFrame frame;

    frame.from.name = kTradeParamFrom;
    frame.from.length = kTradeParamFromLength;
    frame.from.flag = 0;
    if ((BindEffectParameter(&self->fromStorage, self, &frame.from) & 0xFFu) == 0) {
        return 0;
    }

    frame.to.name = kTradeParamTo;
    frame.to.length = kTradeParamToLength;
    frame.to.flag = 0;
    if ((BindEffectParameter(&self->toStorage, self, &frame.to) & 0xFFu) == 0) {
        return 0;
    }

    frame.merchant.name = kTradeParamMerchant;
    frame.merchant.length = kTradeParamMerchantLength;
    frame.merchant.flag = 0;
    if ((BindEffectParameter(&self->merchantStorage, self, &frame.merchant) & 0xFFu) == 0) {
        return 0;
    }

    frame.goods.name = kTradeParamGoods;
    frame.goods.length = kTradeParamGoodsLength;
    frame.goods.flag = 0;
    return BindEffectParameter(&self->goodsStorage, self, &frame.goods);
}
