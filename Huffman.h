#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <iostream>
#include <queue>
#include <unordered_map>
#include <fstream>
#include <string>

using namespace std;

// Node of Huffman Tree
class Node {
public:
    char ch;
    int freq;
    Node* left;
    Node* right;

    Node(char character, int frequency) {
        ch = character;
        freq = frequency;
        left = right = nullptr;
    }
};

// Comparator for Priority Queue (Min Heap)
class Compare {
public:
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

class HuffmanCoding {
private:
    unordered_map<char, string> huffmanCodes;
    unordered_map<char, int> frequencyMap;
    Node* root;
    string encodedData;

public:
    HuffmanCoding() {
    root = nullptr;
    }
    void buildFrequencyMap(string text);

    Node* buildHuffmanTree();

    void generateCodes(Node* root, string code);

    string encode(string text);

    string decode(Node* root, string encodedText);

    void compressFile(string inputFile, string outputFile);
    void displayFrequencyMap();

    void decompressFile( string compressedFile, string outputFile);
    void deleteTree(Node* root);
};

#endif