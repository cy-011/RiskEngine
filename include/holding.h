#ifndef HOLDING_H
#define HOLDING_H

#include <stdint.h>

#include "asset.h"

typedef struct {
    Asset asset;
    int quantity;
    int64_t average_purchase_price_cents;
    int64_t current_price_cents;
} Holding;

#endif