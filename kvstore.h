#ifndef KVSTORE_H
#define KVSTORE_H

#define MAX_KV_STORE 100

typedef struct {
    char key[100];
    char value[200];
} KV_PAIR;

void set_value(const char *key, const char *value);
const char *get_value(const char *key);

#endif
