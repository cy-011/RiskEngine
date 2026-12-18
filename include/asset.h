#ifndef ASSET_H
#define ASSET_H

// Capacities include room for the terminating '\0'.
#define TICKER_CAPACITY 16
#define ASSET_NAME_CAPACITY 64

typedef enum {
    ASSET_EQUITY,
    ASSET_ETF,
    ASSET_OTHER
} AssetCategory;

typedef struct {
    char ticker[TICKER_CAPACITY];
    char name[ASSET_NAME_CAPACITY];
    AssetCategory category;
} Asset;

#endif