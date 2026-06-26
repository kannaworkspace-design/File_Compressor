#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <map>

using namespace std;

struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;
    Node(char character, int frequency) {
        ch = character;
        freq = frequency;
        left = NULL;
        right = NULL;
    }
};

struct compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

Node* combine(Node* a, Node* b) {
    Node* temp = new Node('\0', a->freq + b->freq);
    temp->left = a;
    temp->right = b;
    return temp;
}

void genCode(Node* root, string currCode, unordered_map<char, string>& huffmanCodes) {
    if (root == nullptr) return;
    if (root->ch != '\0') {
        huffmanCodes[root->ch] = currCode;
        return;
    }
    genCode(root->left, currCode + '0', huffmanCodes);
    genCode(root->right, currCode + '1', huffmanCodes);
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void compress(const string& s) {
    map<char, int> frequencies;
    for (auto k : s) frequencies[k]++;

    priority_queue<Node*, vector<Node*>, compare> pq;
    for (auto k : frequencies) {
        pq.push(new Node(k.first, k.second));
    }

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        pq.push(combine(left, right));
    }

    Node* root = pq.top(); pq.pop();
    unordered_map<char, string> huffmanCodes;
    genCode(root, "", huffmanCodes);

    cout << "\nHuffman Codes Generated:" << endl;
    for (auto& pair : huffmanCodes) {
        cout << "  '" << pair.first << "' -> " << pair.second << endl;
    }

    fstream myFile;
    myFile.open("compressed.bin", ios::out | ios::binary);

    if (!myFile.is_open()) {
        cout << "Could not create compressed file!" << endl;
        freeTree(root);
        return;
    }

    int uniqueChars = frequencies.size();
    myFile.write(reinterpret_cast<const char*>(&uniqueChars), sizeof(uniqueChars));

    int originalLength = s.length();
    myFile.write(reinterpret_cast<const char*>(&originalLength), sizeof(originalLength));

    for (auto const& pair : frequencies) {
        char ch = pair.first;
        int freq = pair.second;
        myFile.put(ch);
        myFile.write(reinterpret_cast<const char*>(&freq), sizeof(freq));
    }

    unsigned char buffer = 0;
    int bitCount = 0;
    for (char ch : s) {
        string code = huffmanCodes[ch];
        for (char bit : code) {
            buffer = buffer << 1;
            if (bit == '1') buffer |= 1;
            bitCount++;
            if (bitCount == 8) {
                myFile.put(buffer);
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    if (bitCount > 0) {
        buffer = buffer << (8 - bitCount);
        myFile.put(buffer);
    }

    myFile.close();
    freeTree(root);

    cout << "\nOriginal size  : " << s.length() << " bytes" << endl;
    cout << "Compressed file: compressed.bin" << endl;
    cout << "Compression done!" << endl;
}

void viewBinaryFile() {
    fstream myFile;
    myFile.open("compressed.bin", ios::in | ios::binary);
    if (!myFile.is_open()) {
        cout << "Could not open compressed.bin" << endl;
        return;
    }

    cout << "\nRaw bytes inside compressed.bin:" << endl;
    char rawByte;
    int count = 0;
    while (myFile.get(rawByte)) {
        cout << "[" << (int)(unsigned char)rawByte << "] ";
        count++;
        if (count % 8 == 0) cout << endl;
    }
    cout << "\nTotal size on disk: " << count << " bytes" << endl;
    myFile.close();
}

void decompress() {
    fstream myFile;
    myFile.open("compressed.bin", ios::in | ios::binary);
    if (!myFile.is_open()) {
        cout << "Could not open compressed.bin" << endl;
        return;
    }

    int uniqueChars = 0;
    myFile.read(reinterpret_cast<char*>(&uniqueChars), sizeof(uniqueChars));

    int originalLength = 0;
    myFile.read(reinterpret_cast<char*>(&originalLength), sizeof(originalLength));

    map<char, int> frequencies;
    for (int i = 0; i < uniqueChars; i++) {
        char ch = myFile.get();
        int freq = 0;
        myFile.read(reinterpret_cast<char*>(&freq), sizeof(freq));
        frequencies[ch] = freq;
    }

    priority_queue<Node*, vector<Node*>, compare> pq;
    for (auto k : frequencies) {
        pq.push(new Node(k.first, k.second));
    }

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        pq.push(combine(left, right));
    }

    Node* root = pq.top(); pq.pop();
    Node* currentNode = root;

    string decompressedText = "";
    int charsDecoded = 0;
    char byteRead;

    while (charsDecoded < originalLength && myFile.get(byteRead)) {
        unsigned char uByte = (unsigned char)byteRead;
        for (int i = 0; i < 8; i++) {
            bool isBitOne = (uByte & 128);
            uByte = uByte << 1;

            if (isBitOne) currentNode = currentNode->right;
            else currentNode = currentNode->left;

            if (currentNode->left == nullptr && currentNode->right == nullptr) {
                decompressedText += currentNode->ch;
                charsDecoded++;
                currentNode = root;
                if (charsDecoded == originalLength) break;
            }
        }
    }

    myFile.close();
    freeTree(root);

    ofstream outFile("decompressed.txt");
    outFile << decompressedText;
    outFile.close();

    cout << "\nDecompression done!" << endl;
    cout << "Recovered text saved to decompressed.txt" << endl;
    cout << "\nRecovered text:" << endl;
    cout << decompressedText << endl;
}

int main() {
    string inputData;
    cout << "Enter your text: ";
    getline(cin, inputData);

    if (inputData.empty()) {
        cout << "Text cannot be empty." << endl;
        return 0;
    }

    compress(inputData);

    char choice;
    cout << "\nWant to see the raw binary contents? (y/n): ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y') viewBinaryFile();

    cout << "\nWant to decompress the file now? (y/n): ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y') decompress();

    cout << "\nAll done!" << endl;
    return 0;
}