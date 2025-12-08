#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for usleep

#define MAX_DISKS 10

// ANSI color codes
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"

int towers[3][MAX_DISKS];
int heights[3];

// Function to print towers with colors and animation
void printTowers() {
    system("clear"); // For Linux/macOS; use "cls" for Windows
    int maxHeight = heights[0];
    if (heights[1] > maxHeight) maxHeight = heights[1];
    if (heights[2] > maxHeight) maxHeight = heights[2];

    printf("\n");
    for (int level = maxHeight - 1; level >= 0; level--) {
        for (int t = 0; t < 3; t++) {
            if (level < heights[t]) {
                int disk = towers[t][level];
                const char *color;
                switch (disk % 6) {
                    case 0: color = RED; break;
                    case 1: color = GREEN; break;
                    case 2: color = YELLOW; break;
                    case 3: color = BLUE; break;
                    case 4: color = MAGENTA; break;
                    default: color = CYAN; break;
                }
                printf(" %s[%d]%s ", color, disk, RESET);
            } else {
                printf("   |   ");
            }
        }
        printf("\n");
    }
    printf("  ---    ---    ---\n");
    printf("   A      B      C \n\n");
    usleep(500000); // 0.5 second delay for animation
}

void moveDisk(int from, int to) {
    int disk = towers[from][heights[from] - 1];
    heights[from]--;
    towers[to][heights[to]] = disk;
    heights[to]++;
}

void hanoi(int n, int from, int aux, int to) {
    if (n == 1) {
        moveDisk(from, to);
        printTowers();
        return;
    }
    hanoi(n - 1, from, to, aux);
    moveDisk(from, to);
    printTowers();
    hanoi(n - 1, aux, from, to);
}

int main() {
    int n;
    printf("Enter number of disks (<= %d): ", MAX_DISKS);
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        towers[0][i] = n - i;
    }
    heights[0] = n;
    heights[1] = heights[2] = 0;

    printTowers();
    hanoi(n, 0, 1, 2);
    return 0;
}
