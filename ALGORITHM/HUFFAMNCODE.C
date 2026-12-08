#include <stdio.h>
#include <stdlib.h>

// Updated Tree node structure to store characters
struct Node {
    char ch;
    int freq;
    struct Node *left;
    struct Node *right;
};

// Helper to create a new tree node
struct Node* createNode(char ch, int freq, struct Node* left, struct Node* right) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->ch = ch;
    newNode->freq = freq;
    newNode->left = left;
    newNode->right = right;
    return newNode;
}

// 1. Build the Huffman Tree using your exact array-shifting logic
struct Node* buildHuffmanTree(char chars[], int freq[], int n) {
    struct Node* nodes[100];

    // Initialize leaf nodes with characters and frequencies
    for (int i = 0; i < n; i++) {
        nodes[i] = createNode(chars[i], freq[i], NULL, NULL);
    }

    while (n > 1) {
        int min1 = -1;
        int min2 = -1;

        // Find two smallest frequency nodes
        for (int i = 0; i < n; i++) {
            if (min1 == -1 || nodes[i]->freq < nodes[min1]->freq) {
                min2 = min1;
                min1 = i;
            } else if (min2 == -1 || nodes[i]->freq < nodes[min2]->freq) {
                min2 = i;
            }
        }

        // Create internal parent node ('\0' indicates non-leaf)
        int combinedFreq = nodes[min1]->freq + nodes[min2]->freq;
        struct Node* parent = createNode('\0', combinedFreq, nodes[min1], nodes[min2]);

        printf("Merging %d and %d = %d\n", nodes[min1]->freq, nodes[min2]->freq, combinedFreq);

        // Replace min1 with parent and shift remaining elements left
        nodes[min1] = parent;
        for (int i = min2; i < n - 1; i++) {
            nodes[i] = nodes[i + 1];
        }
        n--;
    }

    return nodes[0]; // Root of the Huffman tree
}

// 2. Traverse tree to print binary codes and calculate Sigma(di * fi)
void generateCodes(struct Node* root, char code[], int depth, int* encodedBits) {
    if (root == NULL) return;
printf("encodedBits = %d\n", *encodedBits);
    // Leaf node reached: calculate bits = depth (di) * frequency (fi)
    if (root->left == NULL && root->right == NULL) {
        
        code[depth] = '\0';
        int bits = depth * root->freq;
       
        *encodedBits += bits;
        printf("  %c\t   %d\t\t  %s\t\t %d\t   %d\n",
               root->ch, root->freq, code, depth, bits);
        return;
    }

    // Left edge = '0'
    code[depth] = '0';
    generateCodes(root->left, code, depth + 1, encodedBits);

    // Right edge = '1'
    code[depth] = '1';
    generateCodes(root->right, code, depth + 1, encodedBits);
}

int main() {
    int n = 5;
    char chars[] = {'A', 'B', 'C', 'D', 'E'};
    int freq[]   = {30, 50, 10, 40, 20};

    // Build the Huffman Tree
    struct Node* root = buildHuffmanTree(chars, freq, n);

    // Generate codes and compute reduced size
    char code[100];
    int encodedBits = 0;

    printf("\nChar\tFrequency\tCode\t\tDepth\tTotal Bits (di * fi)\n");
    printf("--------------------------------------------------------------------\n");
    generateCodes(root, code, 0, &encodedBits);

    // Calculate original size (assuming standard 8-bit ASCII per character)
    int totalChars = 0;
    for (int i = 0; i < n; i++) {
        totalChars += freq[i];
    }
    int originalBits = totalChars * 8;
    int bitsSaved = originalBits - encodedBits;
    float reductionPercent = ((float)bitsSaved / originalBits) * 100.0;

    printf("\n--- Compression Summary ---\n");
    printf("Original Size (8-bit ASCII) : %d bits\n", originalBits);
    printf("Huffman Encoded Size        : %d bits\n", encodedBits);
    printf("Size Reduced (Saved)        : %d bits (%.2f%% reduction)\n",
           bitsSaved, reductionPercent);

    return 0;
}