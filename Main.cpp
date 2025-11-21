
#include <iostream>
#include "LinkedBSearchTree.h"

// Function to print an integer to the console
void printToConsole(int& item) {
    std::cout << item << " ";
}

int main() {
    LinkedBSearchTree<int> bst;

    // Insert sample data into the BST
    bst.add(50);
    bst.add(30);
    bst.add(70);
    bst.add(20);
    bst.add(40);
    bst.add(60);
    bst.add(80);

    // Perform and display inorder traversal
    std::cout << "Inorder Traversal: ";
    bst.inorderTraverse(printToConsole);
    std::cout << std::endl;

    // Perform and display preorder traversal
    std::cout << "Preorder Traversal: ";
    bst.preorderTraverse(printToConsole);
    std::cout << std::endl;

    // Perform and display postorder traversal
    std::cout << "Postorder Traversal: ";
    bst.postorderTraverse(printToConsole);
    std::cout << std::endl;

    return 0;
}
