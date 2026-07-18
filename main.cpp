#include "Huffman.h"

int main() {

    HuffmanCoding hc;

    int choice;

    do {

        cout << "\n========== FILE COMPRESSION SYSTEM ==========\n";

        cout << "1. Compress File\n";
        cout << "2. Decompress File\n";
        cout << "3. Exit\n";          // BUG FIX 1: was "2. Exit" — duplicate label, case 3 was unreachable via menu

        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {

            case 1:

                {string inputFile;

                cout << "Enter input file name: ";
                cin >> inputFile;

                hc.compressFile(inputFile, "compressed.txt");

                break;
                }

            case 2:

                hc.decompressFile("compressed.txt", "decompressed.txt");

                break;

            case 3:

                cout << "Exiting Program...\n";
                break;

            default:

                cout << "Invalid Choice!\n";
        }

    } while(choice != 3);

    return 0;
}