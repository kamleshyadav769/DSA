
#include <stdio.h>

typedef struct
{
    char ch;
    int freq;
    int left;
    int right;
    int parent;
} Node;

// Generate Huffman codes and calculate encoded size
void generateCodes(Node tree[], int root, char code[],
                   int depth, int *totalBits)
{
    // Leaf node: original character found
    if(tree[root].left == -1 && tree[root].right == -1)
    {
        code[depth] = '\0';

        int bits = depth * tree[root].freq;

        printf("%c\t%d\t%s\t%d\n",
               tree[root].ch,
               tree[root].freq,
               code,
               depth);

        *totalBits += bits;

        return;
    }

    // Left edge = 0
    if(tree[root].left != -1)
    {
        code[depth] = '0';

        generateCodes(tree, tree[root].left,
                      code, depth + 1, totalBits);
    }

    // Right edge = 1
    if(tree[root].right != -1)
    {
        code[depth] = '1';

        generateCodes(tree, tree[root].right,
                      code, depth + 1, totalBits);
    }
}

int main()
{
    int n = 6;

    char ch[] = {'A', 'B', 'C', 'D', 'E', 'F'};

    int freq[] = {5, 9, 12, 13, 16, 45};

    Node tree[2 * n - 1];

    // Initialize leaf nodes
    for(int i = 0; i < n; i++)
    {
        tree[i].ch = ch[i];
        tree[i].freq = freq[i];

        tree[i].left = -1;
        tree[i].right = -1;
        tree[i].parent = -1;
    }

    // Build Huffman tree
    for(int i = 0; i < n - 1; i++)
    {
        int min1 = -1;
        int min2 = -1;

        // Find two minimum frequencies
        for(int j = 0; j < n + i; j++)
        {
            if(tree[j].parent != -1)
                continue;

            if(min1 == -1 ||
               tree[j].freq < tree[min1].freq)
            {
                min2 = min1;
                min1 = j;
            }
            else if(min2 == -1 ||
                    tree[j].freq < tree[min2].freq)
            {
                min2 = j;
            }
        }

        int newNode = n + i;

        // Create new internal node
        tree[newNode].freq =
            tree[min1].freq + tree[min2].freq;

        tree[newNode].left = min1;
        tree[newNode].right = min2;
        tree[newNode].parent = -1;

        // Mark both nodes as merged
        tree[min1].parent = newNode;
        tree[min2].parent = newNode;

        printf("Merging %d + %d = %d\n",
               tree[min1].freq,
               tree[min2].freq,
               tree[newNode].freq);
    }

    // Last node is the root
    int root = 2 * n - 2;

    char code[100];

    int totalBits = 0;

    printf("\nCharacter\tFrequency\tCode\tDepth\n");

    generateCodes(tree, root, code, 0, &totalBits);

    // Calculate original size
    int totalFrequency = 0;

    for(int i = 0; i < n; i++)
    {
        totalFrequency += freq[i];
    }

    int originalBits = totalFrequency * 8;

    printf("\nOriginal Size = %d bits", originalBits);

    printf("\nHuffman Encoded Size = %d bits", totalBits);

    printf("\nSpace Saved = %d bits",
           originalBits - totalBits);

    printf("\nSpace Reduction = %.2f%%\n",
           ((float)(originalBits - totalBits)
           / originalBits) * 100);

    return 0;
}
