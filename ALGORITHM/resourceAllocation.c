#include <stdio.h>

#define MAX_N 20
#define MAX_R 50

int main(void) {
    int n, r;
    int gain[MAX_N + 1][MAX_R + 1] = {0};
    int dp[MAX_N + 2][MAX_R + 1] = {0};
    int choice[MAX_N + 1][MAX_R + 1] = {0};

    printf("Enter number of tasks (N) and total resource units (R): ");
    if (scanf("%d %d", &n, &r) != 2 || n <= 0 || r < 0 || n > MAX_N || r > MAX_R) {
        printf("Invalid input.\n");
        return 1;
    }

    // Read gain table: gain[i][x] = gain from giving x units to task i (1..n)
    for (int i = 1; i <= n; i++) {
        for (int x = 0; x <= r; x++) {
            printf("Gain for Task %d with %d units: ", i, x);
            scanf("%d", &gain[i][x]);
        }
    }

    // Base case: dp[n + 1][rem] = 0 for all rem (already initialized to 0)

    // Bottom-up tabulation from task n down to task 1
    for (int i = n; i >= 1; i--) {
        for (int rem = 0; rem <= r; rem++) {
            int best_val = -1;
            int best_x = 0;

            for (int x = 0; x <= rem; x++) {
                int total = gain[i][x] + dp[i + 1][rem - x];
                if (total > best_val) {
                    best_val = total;
                    best_x = x;
                }
            }

            dp[i][rem] = best_val;
            choice[i][rem] = best_x;
        }
    }

    printf("\nMaximum Total Gain: %d\n", dp[1][r]);

    // Backtrack to find units assigned to each task
    int curr_rem = r;
    for (int i = 1; i <= n; i++) {
        int x = choice[i][curr_rem];
        printf("Task %d -> %d units (gain: %d)\n", i, x, gain[i][x]);
        curr_rem -= x;
    }

    return 0;
}