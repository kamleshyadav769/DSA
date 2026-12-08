#include <stdio.h>
#include <stdlib.h>

// Tree node structure
struct Node {
    int weight;
    struct Node *left;
    struct Node *right;
};

// Helper to create a new tree node
struct Node* createNode(int weight, struct Node* left, struct Node* right) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->weight = weight;
    newNode->left = left;
    newNode->right = right;
    return newNode;
}

// 1. Your original array logic wrapped into a function
int mergeCost(int files[], int n) {
    // Copy array so original input isn't modified
    int temp[100];
    for (int i = 0; i < n; i++) {
        temp[i] = files[i];
    }

    int totalCost = 0;

    while (n > 1) {
        int min1 = -1;
        int min2 = -1;

        for (int i = 0; i < n; i++) {
            if (min1 == -1 || temp[i] < temp[min1]) {
                min2 = min1;
                min1 = i;
            } else if (min2 == -1 || temp[i] < temp[min2]) {
                min2 = i;
            }
        }

        int cost = temp[min1] + temp[min2];
        printf("Merging %d and %d = %d\n", temp[min1], temp[min2], cost);
        totalCost += cost;

        // Replace first minimum with merged weight
        temp[min1] = cost;

        // Shift remaining elements left to remove second minimum
        for (int i = min2; i < n - 1; i++) {
            temp[i] = temp[i + 1];
        }
        n--;
    }

    return totalCost;
}

// 2. Build the Optimal Merge Tree using struct Node
struct Node* buildOptimalMergeTree(int files[], int n) {
    struct Node* nodes[100];

    // Initialize leaf nodes
    for (int i = 0; i < n; i++) {
        nodes[i] = createNode(files[i], NULL, NULL);
    }

    while (n > 1) {
        int min1 = -1;
        int min2 = -1;

        // Find two smallest nodes
        for (int i = 0; i < n; i++) {
            if (min1 == -1 || nodes[i]->weight < nodes[min1]->weight) {
                min2 = min1;
                min1 = i;
            } else if (min2 == -1 || nodes[i]->weight < nodes[min2]->weight) {
                min2 = i;
            }
        }

        // Create parent node linking the two smallest subtrees
        int combinedWeight = nodes[min1]->weight + nodes[min2]->weight;
        struct Node* parent = createNode(combinedWeight, nodes[min1], nodes[min2]);

        // Replace min1 with parent and remove min2 by shifting
        nodes[min1] = parent;
        for (int i = min2; i < n - 1; i++) {
            nodes[i] = nodes[i + 1];
        }
        n--;
    }

    return nodes[0]; // Root of the optimal merge tree
}

// Helper to visualize the tree structure (rotated 90 degrees left)
void printTree(struct Node* root, int space) {
    if (root == NULL) return;
    space += 5;

    printTree(root->right, space);

    printf("\n");
    for (int i = 5; i < space; i++) printf(" ");
    printf("%d\n", root->weight);

    printTree(root->left, space);
}

int main() {
    int n = 5;
    int files[] = {30, 50, 10, 40, 20};

    // Call mergeCost function
    int minCost = mergeCost(files, n);
    printf("\nMinimum Merge Cost = %d\n", minCost);

    // Generate and display the Optimal Merge Tree
    struct Node* root = buildOptimalMergeTree(files, n);
    printf("\nOptimal Merge Tree (Root on left):\n");
    printTree(root, 0);

    return 0;
}