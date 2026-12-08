
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    char ch;
    int freq;

    struct Node *left;
    struct Node *right;
};

// Create and initialize a node
struct Node* createNode(char ch, int freq)
{
    struct Node *newNode = malloc(sizeof(struct Node));

    newNode->ch = ch;
    newNode->freq = freq;

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Find minimum frequency node
struct Node* findMin(struct Node *nodes[], int n)
{
    int minIndex = -1;

    for(int i = 0; i < n; i++)
    {
        if(nodes[i] != NULL)
        {
            if(minIndex == -1 ||
               nodes[i]->freq < nodes[minIndex]->freq)
            {
                minIndex = i;
            }
        }
    }

    struct Node *minNode = nodes[minIndex];

    // Remove selected node from array
    nodes[minIndex] = NULL;

    return minNode;
}

// Build Huffman Tree
struct Node* buildHuffmanTree(struct Node *nodes[], int n)
{
    while(n > 1)
    {
        // Find two minimum nodes
        struct Node *min1 = findMin(nodes, n);
        struct Node *min2 = findMin(nodes, n);

        // Create parent node
        struct Node *parent = createNode(
            '\0',
            min1->freq + min2->freq
        );

        parent->left = min1;
        parent->right = min2;

        printf("Merging %d + %d = %d\n",
               min1->freq,
               min2->freq,
               parent->freq);

        // Insert parent into available array position
        for(int i = 0; i < n; i++)
        {
            if(nodes[i] == NULL)
            {
                nodes[i] = parent;
                break;
            }
        }

        n--;
    }

    // Find remaining root
    for(int i = 0; i < n + 1; i++)
    {
        if(nodes[i] != NULL)
            return nodes[i];
    }

    return NULL;
}

// Generate codes and calculate encoded size
void generateCodes(struct Node *root, char code[],
                   int depth, int *totalBits)
{
    if(root == NULL)
        return;

    // Leaf node
    if(root->left == NULL && root->right == NULL)
    {
        code[depth] = '\0';

        int bits = depth * root->freq;

        printf("%c\t%d\t%s\t%d\n",
               root->ch,
               root->freq,
               code,
               depth);

        *totalBits += bits;

        return;
    }

    // Left branch = 0
    code[depth] = '0';

    generateCodes(root->left, code,
                  depth + 1, totalBits);

    // Right branch = 1
    code[depth] = '1';

    generateCodes(root->right, code,
                  depth + 1, totalBits);
}

int main()
{
    int n = 6;

    char characters[] = {'A', 'B', 'C', 'D', 'E', 'F'};

    int frequencies[] = {5, 9, 12, 13, 16, 45};

    struct Node *nodes[100];

    // Initialize leaf nodes
    for(int i = 0; i < n; i++)
    {
        nodes[i] = createNode(characters[i], frequencies[i]);
    }

    // Build Huffman tree
    struct Node *root = buildHuffmanTree(nodes, n);

    // Generate codes
    char code[100];

    int totalBits = 0;

    printf("\nCharacter\tFrequency\tCode\tDepth\n");

    generateCodes(root, code, 0, &totalBits);

    // Calculate original and compressed size
    int totalFrequency = 0;

    for(int i = 0; i < n; i++)
    {
        totalFrequency += frequencies[i];
    }

    int originalBits = totalFrequency * 8;

    printf("\nOriginal Size = %d bits\n", originalBits);

    printf("Huffman Encoded Size = %d bits\n", totalBits);

    printf("Space Saved = %d bits\n",
           originalBits - totalBits);

    printf("Space Reduction = %.2f%%\n",
           ((float)(originalBits - totalBits)
           / originalBits) * 100);

    return 0;
}
