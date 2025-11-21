#include "LinkedBTree.h"


template<class ItemType>
bool LinkedBTree<ItemType>::isEmpty() const {
    return rootPtr == nullptr;
}

// Add a new data item to the tree
template<class ItemType>
// Adds a new node to the Binary Search Tree (BST)
bool LinkedBTree<ItemType>::add(const ItemType& newData) {
    LinkedBTreeNode<ItemType>* newNode = new LinkedBTreeNode<ItemType>(newData);
    if (isEmpty()) {
        // If tree is empty, the new node becomes the root
           rootPtr = newNode;
             } else {
                // Insert into the appropriate position
    
        rootPtr = balancedAdd(rootPtr, newNode);
     }

    return true;
}

// Remove an entry from the tree
template<class ItemType>
bool LinkedBTree<ItemType>::remove(const ItemType& data) {
    //Create a bool to see if the removeal of a b tree is sucessful
    bool isSuccessful = false;

    //Remove the value and store it into a tree
    rootPtr = removeValue(rootPtr, data, isSuccessful);

    return isSuccessful;
}

// Clear the entire tree
template<class ItemType>
void LinkedBTree<ItemType>::clear() {
    destroyTree(rootPtr);
    rootPtr = nullptr;
}


template<class ItemType>
ItemType LinkedBTree<ItemType>::getRootData() const {

// Get the data stored in the root of the tree
    return rootPtr->getItem();
}

// Check if the tree contains a specific entry
template<class ItemType>
bool LinkedBTree<ItemType>::contains(const ItemType& anEntry) const {

    bool isSuccessful = false;

    //Find the node with the entry
    findNode(rootPtr, anEntry, isSuccessful);

    return isSuccessful;
}

// Get the height of the tree
template<class ItemType>
int LinkedBTree<ItemType>::getHeight() const {

    return getHeightHelper(rootPtr);
}

// Get the total number of nodes in the tree
template<class ItemType>
int LinkedBTree<ItemType>::getNumberOfNodes() const {

    return getNumberOfNodesHelper(rootPtr);
}


// Find and return an entry in the tree
template<class ItemType>
ItemType LinkedBTree<ItemType>::getEntry(const ItemType& anEntry) const {
    bool isSuccessful = false;
    LinkedBTreeNode<ItemType>* nodePtr = findNode(rootPtr, anEntry, isSuccessful);
    if (!isSuccessful) {
        throw std::runtime_error("Entry not found.");
    }

    return nodePtr->getItem();
}

// Helper: Recursively find the height of the tree
template<class ItemType>
int LinkedBTree<ItemType>::getHeightHelper(LinkedBTreeNode<ItemType>* subTreePtr) const {
    if (subTreePtr == nullptr) {

        return 0;
    }
    int leftHeight = getHeightHelper(subTreePtr->getLeftChildPtr());
    int rightHeight = getHeightHelper(subTreePtr->getRightChildPtr());

    return 1 + std::max(leftHeight, rightHeight);
}

// Helper: Recursively count the number of nodes in the tree
template<class ItemType>
int LinkedBTree<ItemType>::getNumberOfNodesHelper(LinkedBTreeNode<ItemType>* subTreePtr) const {
    if (subTreePtr == nullptr) {

        return 0;
    }

    return 1 + getNumberOfNodesHelper(subTreePtr->getLeftChildPtr()) +
           getNumberOfNodesHelper(subTreePtr->getRightChildPtr());
}

// Helper: Insert a new node into the tree in a balanced way
template<class ItemType>
LinkedBTreeNode<ItemType>* LinkedBTree<ItemType>::balancedAdd(
    LinkedBTreeNode<ItemType>* subTreePtr, LinkedBTreeNode<ItemType>* newNodePtr) {
    if (subTreePtr == nullptr) {

        return newNodePtr; // Base case: Insert the node here
    }

    // Compare the number of nodes in each subtree to maintain balance
    int leftHeight = getNumberOfNodesHelper(subTreePtr->getLeftChildPtr());
    int rightHeight = getNumberOfNodesHelper(subTreePtr->getRightChildPtr());


    if (leftHeight <= rightHeight) {
        //set the left to be the aftermath of the balence add of the leftchild ptr and the next ptr
        subTreePtr->setLeftChildPtr(balancedAdd(subTreePtr->getLeftChildPtr(), newNodePtr));
    } 
    else
     {
        //Rightptr instead
        subTreePtr->setRightChildPtr(balancedAdd(subTreePtr->getRightChildPtr(), newNodePtr));
    }

    return subTreePtr;
}


template<class ItemType>
    LinkedBTreeNode<ItemType>* LinkedBTree<ItemType>::removeValue(LinkedBTreeNode<ItemType>* subTreePtr, const ItemType target, bool& isSuccessful) {


    if (subTreePtr == nullptr) {
        isSuccessful = false; //Basecase and Value not found

        return nullptr;
    }

    //target found
    if (target == subTreePtr->getItem()) {

        subTreePtr = MoveValuesUpTree(subTreePtr); // Remove the node
        isSuccessful = true;

        return subTreePtr;


    } else if (target < subTreePtr->getItem()) {
        subTreePtr->setLeftChildPtr(removeValue(subTreePtr->getLeftChildPtr(), target, isSuccessful));
    } else {
        subTreePtr->setRightChildPtr(removeValue(subTreePtr->getRightChildPtr(), target, isSuccessful));
    }

    return subTreePtr;
}

// Helper: Move values up the tree after a node is removed
template<class ItemType>
LinkedBTreeNode<ItemType>* LinkedBTree<ItemType>::MoveValuesUpTree(LinkedBTreeNode<ItemType>* subTreePtr) {
    if (subTreePtr->getLeftChildPtr() == nullptr && subTreePtr->getRightChildPtr() == nullptr) {
        delete subTreePtr;

        //return null
        return nullptr;
    } 
    
    //if the left ptr is null
    else if (subTreePtr->getLeftChildPtr() == nullptr) 
        {
             LinkedBTreeNode<ItemType>* tempPtr = subTreePtr->getRightChildPtr();
           delete subTreePtr;

            //Return right child
            return tempPtr;
    }

     else if (subTreePtr->getRightChildPtr() == nullptr)
      {
        LinkedBTreeNode<ItemType>* tempPtr = subTreePtr->getLeftChildPtr();
        delete subTreePtr;

        //Return Left Child
            return tempPtr;
    } else {
        ItemType newRootData;

        //finding and removing the leftmost node of the right 
        subTreePtr->setRightChildPtr(removeLeftmostNode(subTreePtr->getRightChildPtr(), newRootData));
        subTreePtr->setItem(newRootData);


        return subTreePtr;
    }
}

// Helper: Destroy the tree recursively
template<class ItemType>
void LinkedBTree<ItemType>::destroyTree(LinkedBTreeNode<ItemType>* subTreePtr) {
    if (subTreePtr != nullptr) {
        destroyTree(subTreePtr->getLeftChildPtr());
        destroyTree(subTreePtr->getRightChildPtr());
        delete subTreePtr;
    }
}

// Helper: Find a node containing the target value
template<class ItemType>
LinkedBTreeNode<ItemType>* LinkedBTree<ItemType>::findNode(
    LinkedBTreeNode<ItemType>* subTreePtr, const ItemType& target, bool& isSuccessful) const {
    if (subTreePtr == nullptr) {
        isSuccessful = false; // Value not found

        return nullptr;
    } else if (target == subTreePtr->getItem()) {
        isSuccessful = true; // Value found

        //return the value
        return subTreePtr;
    } 
    //target is less than subitem
    else if (target < subTreePtr->getItem()) 
    {
    //find node to the left
       return findNode(subTreePtr->getLeftChildPtr(), target, isSuccessful);
    }
    //right instead
     else
    {
        return findNode(subTreePtr->getRightChildPtr(), target, isSuccessful);
    }
}

template<class ItemType>
LinkedBTreeNode<ItemType>* LinkedBTree<ItemType>::removeLeftmostNode(
    LinkedBTreeNode<ItemType>* subTreePtr, ItemType& inorderSuccessor) {
    if (subTreePtr->getLeftChildPtr() == nullptr) {
        // SubtreePtr is the leftmost node
        inorderSuccessor = subTreePtr->getItem();

        //Remove this node
        return removeNode(subTreePtr); 
    } else {
        // Continue traversing left
        subTreePtr->setLeftChildPtr(removeLeftmostNode(subTreePtr->getLeftChildPtr(), inorderSuccessor));

        return subTreePtr;
    }
}

template<class ItemType>
LinkedBTreeNode<ItemType>* LinkedBTree<ItemType>::removeNode(
    LinkedBTreeNode<ItemType>* nodeToRemove) {
    // If the node to remove is a leaf
    if (nodeToRemove->isLeaf()) {
        delete nodeToRemove;
        return nullptr;
    } 


    // If the node has only a right child
    else if (nodeToRemove->getLeftChildPtr() == nullptr) {
        LinkedBTreeNode<ItemType>* nodeToConnect = nodeToRemove->getRightChildPtr();

        delete nodeToRemove;

        return nodeToConnect;
    } 
    // If the node has only a left child
    else if (nodeToRemove->getRightChildPtr() == nullptr) {

        LinkedBTreeNode<ItemType>* nodeToConnect = nodeToRemove->getLeftChildPtr();

        delete nodeToRemove;

        return nodeToConnect;
    }

    return nullptr; 
}

template<class ItemType>
LinkedBTree<ItemType>::LinkedBTree() : rootPtr(nullptr) {}

template<class ItemType>
LinkedBTree<ItemType>::~LinkedBTree() {
    clear(); 
}
