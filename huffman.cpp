#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100 

// A Huffman tree node
struct MinHeapNode {
    char data;  // The character
    unsigned freq;  // Frequency of the character
    struct MinHeapNode *left, *right;  // Left and right child
};

// Min Heap
struct MinHeap {
    unsigned size;  // Current size of min heap
    unsigned capacity;  // Capacity of min heap
    struct MinHeapNode** array;  // Array of minheap node pointers
};

// Create a new min heap node
struct MinHeapNode* newNode(char data, unsigned freq) {
    struct MinHeapNode* temp = (struct MinHeapNode*)malloc(sizeof(struct MinHeapNode));
    temp->left = temp->right = NULL;
    temp->data = data;
    temp->freq = freq;
    return temp;
}

// Recursive function to print the Huffman Tree in tree format
void printHuffmanTree(struct MinHeapNode* root, int depth) {
    if (root == NULL)
        return;

    // Indent according to the depth of the node
    for (int i = 0; i < depth; i++) {
        printf("    ");  // Print four spaces for each depth level
    }

    // Print the current node's data and frequency
    if (root->data) {
        printf("'%c' (%u)\n", root->data, root->freq);  // Leaf node with character
    } else {
        printf("Internal (%u)\n", root->freq);  // Internal node with frequency only
    }

    // Recursive calls to print the left and right subtrees, increasing depth
    printHuffmanTree(root->left, depth + 1);  // Left child
    printHuffmanTree(root->right, depth + 1); // Right child
}

//print the tree
void printHeap(struct MinHeap* minHeap) {
	printf("\n\nMin Heap Tree:\n");
    for (int i = 0; i < minHeap->size; i++) {
        printf("%c - %d\n", minHeap->array[i]->data,minHeap->array[i]->freq);
    }
    printf("\n");
}

// Create and build a min heap
struct MinHeap* createMinHeap(char data[], int freq[], int size) {
	
    struct MinHeap* minHeap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
    
    minHeap->size = size;
    minHeap->capacity = size;
    minHeap->array = (struct MinHeapNode**)malloc(minHeap->capacity * sizeof(struct MinHeapNode));

    for (int i = 0; i < size; i++) {
        minHeap->array[i] = newNode(data[i], freq[i]);
    }
    return minHeap;
}

// Swap two min heap nodes
void swapMinHeapNode(struct MinHeapNode** a, struct MinHeapNode** b) {
    struct MinHeapNode* t = *a;
    *a = *b;
    *b = t;
}

// Min Heapify function
void minHeapify(struct MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->freq < minHeap->array[smallest]->freq)
        smallest = left;

    if (right < minHeap->size && minHeap->array[right]->freq < minHeap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);		//recursive call till whole tree is ascendingly sorted
    }
}

// Extract minimum node from min heap
struct MinHeapNode* extractMin(struct MinHeap* minHeap) {
    struct MinHeapNode* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    minHeap->size--;
    minHeapify(minHeap, 0);
    
    //print the min Heap
    printHeap(minHeap);
    return temp;
}

// Insert a new node into min heap
void insertMinHeap(struct MinHeap* minHeap, struct MinHeapNode* node) {
    int i = minHeap->size++; 	
    while (i && node->freq < minHeap->array[(i - 1) / 2]->freq) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];			//then (i-1)/2 becomes free
        i = (i - 1) / 2;
    }
    minHeap->array[i] = node;										//then i is allocated with node
}

// Build the Huffman tree
struct MinHeapNode* buildHuffmanTree(char data[], int freq[], int size) {
	
    struct MinHeap* minHeap = createMinHeap(data, freq, size);
    
    
    while (minHeap->size > 1) {
        struct MinHeapNode* left = extractMin(minHeap);
        struct MinHeapNode* right = extractMin(minHeap);
        struct MinHeapNode* top = newNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(minHeap, top);
    }
    
    return extractMin(minHeap);
}

// Print Huffman codes
void printCodes(struct MinHeapNode* root, int arr[], int top) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }

    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }

    if (!root->left && !root->right) {
        printf("%c: ", root->data);
        for (int i = 0; i < top; i++)
            printf("%d", arr[i]);
        printf("\n");
    }
}

// Main function to build Huffman Tree and print codes
void HuffmanCodes(char data[], int freq[], int size) {
    struct MinHeapNode* root = buildHuffmanTree(data, freq, size);
    printHuffmanTree(root, 0);
    int arr[MAX_SIZE], top = 0;
    printCodes(root, arr, top);
}

int main() {
    char arr[MAX_SIZE];
    int freq[MAX_SIZE];
    int size = 0;

    // Open the file for reading
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read characters and frequencies from the file
    while (fscanf(file, " %c %d", &arr[size], &freq[size]) == 2) {
        size++;
    }
    printf("\nSize = %d\n",size);

    // Close the file after reading
    fclose(file);

    // Print Huffman Codes for the characters
    printf("Character Huffman Codes:\n");
    HuffmanCodes(arr, freq, size);

    return 0;
}
