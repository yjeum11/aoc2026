#include "stdio.h"
#include "stdlib.h"

typedef struct {
    int occupied;
    int key;
    int value;
} key_value_t;


void printmap(key_value_t *map) {
    printf("==========\n");
    for (int i = 0; i < 512; i++) {
        if (map[i].occupied) {
            printf("%d => %d\n", map[i].key, map[i].value);
        }
    }
}

int lookup(key_value_t *map, int key) {
    for (int i = 0; i < 512; i++) {
        if (map[i].occupied && map[i].key == key) {
            return map[i].value;
        }
    }
    return 0;
}

void set(key_value_t *map, int key, int value) {
    for (int i = 0; i < 512; i++) {
        if (map[i].key == key) {
            map[i].value = value;
            return;
        }
    }
    for (int i = 0; i < 512; i++) {
        if (!map[i].occupied) {
            map[i].occupied = 1;
            map[i].key = key;
            map[i].value = value;
            return;
        }
    }
}

void remove_key(key_value_t *map, int key) {
    for (int i = 0; i < 512; i++) {
        if (map[i].occupied && map[i].key == key) {
            map[i].occupied = 0;
            return;
        }
    }
}

int get_key(key_value_t *map) {
    for (int i = 0; i < 512; i++) {
        if (map[i].occupied) {
            return map[i].key;
        }
    }
    return 0;
}

int main() {
    
    char buf[128];
    int N = 0;

    key_value_t map[512] = {0};

    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        int n = atoi(buf);
        int v = lookup(map, n);
        set(map, n, v+1);
    }

    printmap(map);
    

    int k1 = get_key(map);
    int v1 = lookup(map, k1);

    for (int i = 0; i < 512; i++) {
        if (map[i].occupied && map[i].value < v1) {
            k1 = map[i].key;
            v1 = map[i].value;
        }
    }

    remove_key(map, k1);

    int k2 = get_key(map);
    int v2 = lookup(map, k2);

    for (int i = 0; i < 512; i++) {
        if (map[i].occupied && map[i].value < v2) {
            k2 = map[i].key;
            v2 = map[i].value;
        }
    }

    remove_key(map, k2);

    int k3 = get_key(map);
    int v3 = lookup(map, k3);

    for (int i = 0; i < 512; i++) {
        if (map[i].occupied && map[i].value < v3) {
            k3 = map[i].key;
            v3 = map[i].value;
        }
    }

    printf("k1, k2, k3 : %d, %d, %d\n", k1, k2, k3);
    printf("ans : %d\n", k1*k2*k3);

    return 0;
}
