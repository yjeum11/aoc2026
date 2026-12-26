#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int roy2int(char roy) {
    switch (roy) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
    }
    return -1;
}

int eval_distance(int state, char roy) {
    int distance = roy2int(roy) - state;
    if (distance <= 0)
        distance += 6;
    return distance;
}

int eval_distance_state(int state, int ns) {
    int distance = ns - state;
    if (distance <= 0)
        distance += 6;
    return distance;
}

int best_next(int state, int *counts) {
    int best = 0;
    int best_d = 0;
    for (int i = 0; i < 6; i++) {
        if (counts[i] > 0) {
            int candidate = eval_distance_state(state, i);
            if (candidate > best_d) {
                best = i;
                best_d = candidate;
            }
        }
    }
    return best;
}

void part1() {
    char buf[1024];
    fgets(buf, sizeof(buf), stdin);
    buf[strlen(buf)-1] = 0; // get rid of newline

    int state = 0;
    int total = 0;
    for (int i = 0; i < strlen(buf); i++) {
        int distance = eval_distance(state, buf[i]);
        state = roy2int(buf[i]);
        total += distance;
    }
    printf("total: %d\n", total);
}

void part2() {
    char buf[1024];
    fgets(buf, sizeof(buf), stdin);
    buf[strlen(buf)-1] = 0; // get rid of newline

    // plan: start at r
    // use all rs, move to v (or whichever is the best out of available)
    // 6 per r, 6 * (#r) + 5 + 6 * (#v - 1)

    int counts[6] = {0};
    for (int i = 0; i < strlen(buf); i++) {
        counts[roy2int(buf[i])] += 1;
    }

    for (int i = 0; i < 6; i++) {
        printf("%d => %d\n", i, counts[i]);
    }

    int state = 0;
    int total = counts[0] * 6;
    counts[0] = 0;

    int best;

    while ((best = best_next(state, counts)) != 0) {
        printf("best: %d\n", best);
        total += eval_distance_state(state, best);
        total += (counts[best]-1) * 6;
        counts[best] = 0;
        state = best;
    }

    printf("total: %d\n", total);

}

int main() {
    part2();
}
