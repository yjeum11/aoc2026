#include <stdio.h>
#include <string.h>

void part2(char *map, int N) {
    float halfside = 1.0 / 2.0;

    int count = 0;

    for (float halfside = 0.5; halfside < N/2.0; halfside += 0.5) {
        for (float ci = halfside; ci < N - halfside; ci += 1) {
            for (float cj = halfside; cj < N - halfside; cj += 1) {
                int i1 = (int)(ci - halfside);
                int j1 = (int)(cj - halfside);
                int i2 = (int)(ci + halfside);
                int j2 = (int)(cj + halfside);
                
                for (int rot = 0; rot < halfside*2; rot++) {
                    // consider rotation "angle" like offsets from the
                    // regular corner position
                    // ..#..
                    // ....#
                    // .#...
                    // ...#.
                    //

                    int p1i = i1;
                    int p1j = j1 + rot;

                    int p2i = i1 + rot;
                    int p2j = j2;

                    int p3i = i2 - rot;
                    int p3j = j1;

                    int p4i = i2;
                    int p4j = j2 - rot;

                    if (map[N * p1i + p1j] &&
                        map[N * p2i + p2j] &&
                        map[N * p3i + p3j] &&
                        map[N * p4i + p4j]) {
                        count++;
                    }
                }
            }
        }
    }
    
    printf("count: %d\n",count);

}

void part1(char *map, int N) {
    float halfside = 1.0 / 2.0;

    int count = 0;

    for (float halfside = 0.5; halfside < N/2.0; halfside += 0.5) {
        for (float ci = halfside; ci < N - halfside; ci += 1) {
            int i1 = (int)(ci - halfside);
            int i2 = (int)(ci + halfside);
            for (float cj = halfside; cj < N - halfside; cj += 1) {
                int j1 = (int)(cj - halfside);
                int j2 = (int)(cj + halfside);
                if (map[N * i1 + j1] &&
                    map[N * i1 + j2] &&
                    map[N * i2 + j1] &&
                    map[N * i2 + j2]) {
                    count++;
                }
            }
        }
    }
    
    printf("count: %d\n",count);

}

int main() {
    // assume square grid
    char buf[1024];
    char map[256 * 256] = {0};
    int N = 0;
    int row = 0;
    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        buf[strlen(buf)-1] = 0;
        N = strlen(buf); // wtf buf its ok since we have a square grid
        for (int i = 0; i < N; i++) {
            map[row + i] = buf[i] == '#';
        }
        row += N;
    }

    part2(map, N);

    return 0;
}
