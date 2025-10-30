#include <stdio.h>
#include <string.h>
#include "kvstore.h"

static KV_PAIR hashMap[MAX_KV_STORE];
static int hmsize = 0;

void set_value(const char *key, const char *value)
{
    for (int i = 0; i < hmsize; i++) {
        if (strcmp(hashMap[i].key, key) == 0) {
            strncpy(hashMap[i].value, value, sizeof(hashMap[i].value) - 1);
            printf("[kvstore] Updated key: %s => %s\n", key, value);
            return;
        }
    }

    if (hmsize < MAX_KV_STORE) {
        strncpy(hashMap[hmsize].key, key, sizeof(hashMap[hmsize].key) - 1);
        strncpy(hashMap[hmsize].value, value, sizeof(hashMap[hmsize].value) - 1);
        printf("[kvstore] Added key: %s => %s\n", key, value);
        hmsize++;
    } else {
        printf("[kvstore] Store full, cannot add new key.\n");
    }
}

const char *get_value(const char *key)
{
    for (int i = 0; i < hmsize; i++) {
        if (strcmp(hashMap[i].key, key) == 0)
            return hashMap[i].value;
    }
    return NULL;
}
