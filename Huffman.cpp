#include "Huffman.h"

// Build Frequency Map
void HuffmanCoding::buildFrequencyMap(string text) {

    for(char ch : text) {
        frequencyMap[ch]++;
    }
}

// Build Huffman Tree
Node* HuffmanCoding::buildHuffmanTree() {

    priority_queue<Node*, vector<Node*>, Compare> pq;

    // Create nodes for each character
    for(auto pair : frequencyMap) {

        pq.push(new Node(pair.first, pair.second));
    }

    // Build tree
    while(pq.size() > 1) {

        Node* left = pq.top();
        pq.pop();

        Node* right = pq.top();
        pq.pop();

        Node* parent = new Node('\0', left->freq + right->freq);

        parent->left = left;
        parent->right = right;

        pq.push(parent);
    }

    return pq.top();
}

// Generate Huffman Codes
void HuffmanCoding::generateCodes(Node* root, string code) {

    if(root == nullptr)
        return;

    // Leaf node
    if(root->left == nullptr && root->right == nullptr) {

        huffmanCodes[root->ch] = code;
    }

    generateCodes(root->left, code + "0");

    generateCodes(root->right, code + "1");
}

// Encode Text
string HuffmanCoding::encode(string text) {

    string encodedText = "";

    for(char ch : text) {

        encodedText += huffmanCodes[ch];
    }

    return encodedText;
}

// Decode Text
string HuffmanCoding::decode(Node* root, string encodedText) {

    string decodedText = "";

    Node* current = root;

    for(char bit : encodedText) {

        if(bit == '0')
            current = current->left;

        else
            current = current->right;

        // Leaf node
        if(current->left == nullptr && current->right == nullptr) {

            decodedText += current->ch;

            current = root;
        }
    }

    return decodedText;
}

// Compress File
void HuffmanCoding::compressFile(string inputFile, string outputFile) {
    if(root != nullptr)
    {
    deleteTree(root);
    root = nullptr;
    }
    frequencyMap.clear();
    huffmanCodes.clear();

    ifstream inFile(inputFile);
    if(!inFile)
    {
        cout << "Error: Unable to open file!"
            << endl;

        return;
    }

    string text((istreambuf_iterator<char>(inFile)),
                 istreambuf_iterator<char>());

    inFile.close();
    frequencyMap.clear();
    huffmanCodes.clear();

    buildFrequencyMap(text);
    displayFrequencyMap();

    root = buildHuffmanTree();
    generateCodes(root, "");
    cout << "\nHuffman Codes:\n";

    for(auto pair : huffmanCodes) {

        if(pair.first == ' ')
            cout << "[space]"
                << " : "
                << pair.second << endl;

        else
            cout << pair.first
                << " : "
                << pair.second << endl;
    }

    string encodedText = encode(text);
    encodedData = encodedText;
    int originalBits = text.size() * 8;

int compressedBits = encodedText.size();

cout << "\nOriginal Size: "
     << originalBits
     << " bits" << endl;

cout << "Compressed Size: "
     << compressedBits
     << " bits" << endl;

double ratio =
    (double)compressedBits / originalBits;
    double saved =((originalBits - compressedBits) * 100.0) / originalBits;

cout << "Space Saved: "
     << saved
     << "%" << endl;

cout << "Compression Ratio: "
     << ratio << endl;

    ofstream outFile(outputFile);

    outFile << encodedText;

    outFile.close();

    cout << "Encoded Data:\n" << encodedText << endl;

    // Decompression demo
    
}
void HuffmanCoding::displayFrequencyMap() {

    cout << "\nCharacter Frequencies:\n";
    cout << "----------------------\n";

    for(auto pair : frequencyMap) {

        if(pair.first == ' ')
            cout << "[space]"
                 << " -> "
                 << pair.second << endl;

        else
            cout << pair.first
                 << " -> "
                 << pair.second << endl;
    }
}

// Decompress File
void HuffmanCoding::decompressFile(
                                   string compressedFile,
                                   string outputFile) {
                                    cout << "\nEncodedData stored in memory:\n";
cout << encodedData << endl;

cout << "\nRoot Address: "
     << root << endl;

    if(this->root == nullptr) {

        cout << "No compressed data found!\n";
        return;
    }

    string decodedText = decode(this->root, encodedData);

    ofstream outFile(outputFile);

    outFile << decodedText;

    outFile.close();

    cout << "\nDecoded Data:\n"
         << decodedText << endl;
         cout << "\nDecoded Text Length: "
     << decodedText.size() << endl;
}
void HuffmanCoding::deleteTree(Node* root)
{
    if(root == nullptr)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}