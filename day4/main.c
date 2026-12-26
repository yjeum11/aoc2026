#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int part1(char *buf) {
    int N = strlen(buf);
    buf[--N] = 0;

    char *pattern = malloc(N);

    int isgood = 1;

    // pattern length
    for (int n = 1; n < N+1; n++) {
        memset(pattern, '?', N);
        pattern[n] = 0;
        isgood = 1;
        // offset of pattern in input string
        for (int i = 0; i < N; i++) {
            // offset within pattern
            // first time we find a pattern which matches all
            int pi = i % n;
            if (buf[i] == '?') {
                continue;
            }
            if (pattern[pi] == '?') {
                pattern[pi] = buf[i];
                continue;
            } 
            if (pattern[pi] != buf[i]) {
                isgood = 0;
                break;
            }
        }
        if (isgood) {
            printf("pattern: %s\n", pattern);
            return n;
        }
    }
    printf("WTF!@#!@#!@# input: %s\n", buf);
    return 1;
}

int main() {
    char buf[512];
    int total = 0;

    char *stream = malloc(1024*50);
    char *stream_p = stream;

    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        buf[strlen(buf)-1] = '\0';
        strncpy(stream_p, buf, strlen(buf));
        stream_p += strlen(buf);
    }
    printf("%d\n", part1(stream));
}
