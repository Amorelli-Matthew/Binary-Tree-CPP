
#ifndef LINKED_B_SEARCH_TREE_H
#define LINKED_B_SEARCH_TREE_H

#include "LinkedBTree.h"
#include "LinkedBTreeNode.h"

template<class ItemType>
class LinkedBSearchTree : public LinkedBTree<ItemType> {
public:
    LinkedBSearchTree(); // Constructor
    virtual ~LinkedBSearchTree(); // Destructor

    bool add(const ItemType& newData); // Add method
    LinkedBTreeNode<ItemType>* removeValue(LinkedBTreeNode<ItemType>* subTreePtr, const ItemType target, bool& isSuccessful); // Remove method

    void inorderTraverse(void (*visit)(ItemType&)) const; // Inorder traversal
    void preorderTraverse(void (*visit)(ItemType&)) const; // Preorder traversal
    void postorderTraverse(void (*visit)(ItemType&)) const; // Postorder traversal

private:
    LinkedBTreeNode<ItemType>* placeNode(LinkedBTreeNode<ItemType>* subTreePtr, LinkedBTreeNode<ItemType>* newNodePtr);

    void inorder(void (*visit)(ItemType&), LinkedBTreeNode<ItemType>* treePtr) const;
    void preorder(void (*visit)(ItemType&), LinkedBTreeNode<ItemType>* treePtr) const;
    void postorder(void (*visit)(ItemType&), LinkedBTreeNode<ItemType>* treePtr) const;
};

// Constructor
template<class ItemType>
LinkedBSearchTree<ItemType>::LinkedBSearchTree() : LinkedBTree<ItemType>() {}

// Destructor
template<class ItemType>
LinkedBSearchTree<ItemType>::~LinkedBSearchTree() {
    this->clear(); // Clear the tree
}

// Add method
template<class ItemType>
bool LinkedBSearchTree<ItemType>::add(const ItemType& newData) {
    auto newNodePtr = new LinkedBTreeNode<ItemType>(newData);
    this->rootPtr = placeNode(this->rootPtr, newNodePtr);
    return true;
}

// Inorder traversal
template<class ItemType>
void LinkedBSearchTree<ItemType>::inorderTraverse(void (*visit)(ItemType&)) const {
    inorder(visit, this->rootPtr);
}

// Preorder traversal
template<class ItemType>
void LinkedBSearchTree<ItemType>::preorderTraverse(void (*visit)(ItemType&)) const {
    preorder(visit, this->rootPtr);
}

// Postorder traversal
template<class ItemType>
void LinkedBSearchTree<ItemType>::postorderTraverse(void (*visit)(ItemType&)) const {
    postorder(visit, this->rootPtr);
}

// Helper: Place Node
template<class ItemType>
LinkedBTreeNode<ItemType>* LinkedBSearchTree<ItemType>::placeNode(
    LinkedBTreeNode<ItemType>* subTreePtr, LinkedBTreeNode<ItemType>* newNodePtr) {
    if (subTreePtr == nullptr) {
        return newNodePtr; // Base case: Insert at the null position
    } else if (newNodePtr->getItem() < subTreePtr->getItem()) {
        subTreePtr->setLeftChildPtr(placeNode(subTreePtr->getLeftChildPtr(), newNodePtr)); // Recur left
    } else {
        subTreePtr->setRightChildPtr(placeNode(subTreePtr->getRightChildPtr(), newNodePtr)); // Recur right
    }
    return subTreePtr;
}

// Helper: Inorder Traversal
template<class ItemType>
void LinkedBSearchTree<ItemType>::inorder(
    void (*visit)(ItemType&), LinkedBTreeNode<ItemType>* treePtr) const {
    if (treePtr != nullptr) {
        inorder(visit, treePtr->getLeftChildPtr());
        ItemType theItem = treePtr->getItem();
        visit(theItem);
        inorder(visit, treePtr->getRightChildPtr());
    }
}

// Helper: Preorder Traversal
template<class ItemType>
void LinkedBSearchTree<ItemType>::preorder(
    void (*visit)(ItemType&), LinkedBTreeNode<ItemType>* treePtr) const {
    if (treePtr != nullptr) {
        ItemType theItem = treePtr->getItem();
        visit(theItem);
        preorder(visit, treePtr->getLeftChildPtr());
        preorder(visit, treePtr->getRightChildPtr());
    }
}

// Helper: Postorder Traversal
template<class ItemType>
void LinkedBSearchTree<ItemType>::postorder(
    void (*visit)(ItemType&), LinkedBTreeNode<ItemType>* treePtr) const {
    if (treePtr != nullptr) {
        postorder(visit, treePtr->getLeftChildPtr());
        postorder(visit, treePtr->getRightChildPtr());
        ItemType theItem = treePtr->getItem();
        visit(theItem);
    }
}

#endif
