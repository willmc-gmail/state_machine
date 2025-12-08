
#include <stdio.h>
#include <stdlib.h>

#define MAX_DISKS 10

int towers[3][MAX_DISKS]; // 三個柱子
int heights[3];           // 每個柱子的高度

// void printTowers(int n) {
//     printf("\n");
//     for (int level = n - 1; level >= 0; level--) {
//         for (int t = 0; t < 3; t++) {
//             if (level < heights[t]) {
//                 printf("  [%d]  ", towers[t][level]);
//             } else {
//                 printf("   |   ");
//             }
//         }
//         printf("\n");
//     }
//     printf("  ---    ---    ---\n");
//     printf("   A      B      C \n\n");
// }


void printTowers(int n) {
    printf("\n");
    int maxHeight = (heights[0] > heights[1]) ? heights[0] : heights[1];
    if (heights[2] > maxHeight) maxHeight = heights[2];

    for (int level = maxHeight - 1; level >= 0; level--) {
        for (int t = 0; t < 3; t++) {
            if (level < heights[t]) {
                printf("  [%d]  ", towers[t][level]);
            } else {
                printf("   |   ");
            }
        }
        printf("\n");
    }
    printf("  ---    ---    ---\n");
    printf("   A      B      C \n\n");
}

void moveDisk(int from, int to) {
    int disk = towers[from][heights[from] - 1];
    heights[from]--;
    towers[to][heights[to]] = disk;
    heights[to]++;
}

void hanoi(int n, int from, int aux, int to) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", 'A' + from, 'A' + to);
        moveDisk(from, to);
        printTowers(n);
        return;
    }
    hanoi(n - 1, from, to, aux);
    printf("Move disk %d from %c to %c\n", n, 'A' + from, 'A' + to);
    moveDisk(from, to);
    printTowers(n);
    hanoi(n - 1, aux, from, to);
}

int main() {
    int n;
    printf("Enter number of disks (<= %d): ", MAX_DISKS);
    scanf("%d", &n);

    // 初始化塔
    for (int i = 0; i < n; i++) {
        towers[0][i] = n - i; // A 塔放 n, n-1, ..., 1
    }
    heights[0] = n;
    heights[1] = heights[2] = 0;

    printf("\nInitial State:\n");
    printTowers(n);

    hanoi(n, 0, 1, 2);
    return 0;
}
