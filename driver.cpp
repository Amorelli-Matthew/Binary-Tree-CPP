#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "LinkedBSearchTree.h"

using namespace std;

// Helper function to print a value to the output file
void printToFile(int& value) {
    ofstream outFile("output.txt", ios::app);
    if (outFile.is_open()) {
        outFile << value << " ";
    }
}

// Helper function to write a label to the output file
void writeLabelToFile(const string& label) {
    ofstream outFile("output.txt", ios::app);
    if (outFile.is_open()) {
        outFile << label << endl;
    }
}

int main() {

    //Create a new file first!
    ofstream outFile("output.txt", ios::out);
outFile.close();

    // Create an empty BST
    LinkedBSearchTree<int> bst;

    // Number of unique values to generate
    const int targetCount = 100;     

    // Range: 1 to 200
    const int range = 200;      
    // Counter for how many numbers are generated
    int generatedCount = 0;     
    // To store unique numbers
    int uniqueNumbers[targetCount]; 

    // Generate unique numbers
    while (generatedCount < targetCount) {

         // Generate a number in the range 1 to 200
        int number = (rand() % range) + 1;
    
        bool isUnique = true;

        // Check if the number is already in the list
        for (int i = 0; i < generatedCount; ++i) {
            if (uniqueNumbers[i] == number) {
                isUnique = false;
                break;
            }
        }

        // If unique, add it to the list
        if (isUnique) {
            uniqueNumbers[generatedCount++] = number;
        }
    }

    // Add unique numbers to the BST
    for (int i = 0; i < targetCount; ++i) {
        bst.add(uniqueNumbers[i]);
    }

    // Perform and display inorder traversal
    writeLabelToFile("Inorder traversal:");
    
    bst.inorderTraverse(printToFile);

     // Add a newline after traversal
    writeLabelToFile("\n");

    // Perform and display preorder traversal
    writeLabelToFile("Preorder traversal:");

    bst.preorderTraverse(printToFile);

    writeLabelToFile("\n");

    // Perform and display postorder traversal
    writeLabelToFile("Postorder traversal:");
   
    bst.postorderTraverse(printToFile);

    writeLabelToFile("\n"); 

    return 0;
}
