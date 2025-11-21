#ifndef LINKED_BTREE
#define LINKED_BTREE

#include "TreeInterface.h"
#include "LinkedBTreeNode.h"
using namespace std;

template<class ItemType>
class LinkedBTree: public TreeInterface<ItemType>{
    
    protected:

    LinkedBTreeNode<ItemType>* rootPtr;
    
    protected:

    
    int getHeightHelper(LinkedBTreeNode<ItemType>* subTreePtr) const;
    int getNumberOfNodesHelper(LinkedBTreeNode<ItemType>* subTreePtr) const;
    LinkedBTreeNode<ItemType>* balancedAdd(LinkedBTreeNode<ItemType>* subTreePtr, LinkedBTreeNode<ItemType>* newNodePtr);
    LinkedBTreeNode<ItemType>* removeValue(LinkedBTreeNode<ItemType>* subTreePtr, const ItemType target, bool& isSuccessful);
    LinkedBTreeNode<ItemType>* MoveValuesUpTree(LinkedBTreeNode<ItemType>* subTreePtr);
    LinkedBTreeNode<ItemType>* findNode(LinkedBTreeNode<ItemType>* subTreePtr, const ItemType& target, bool& isSuccessful) const;
    void destroyTree(LinkedBTreeNode<ItemType>* subTreePtr);
    
    public:

    LinkedBTreeNode<ItemType>* removeNode(LinkedBTreeNode<ItemType>* nodeToRemove);

    LinkedBTreeNode<ItemType>* removeLeftmostNode(
        LinkedBTreeNode<ItemType>* subTreePtr, ItemType& inorderSuccessor);

    LinkedBTree();
    
    bool isEmpty() const;
    int getHeight() const;
    int getNumberOfNodes() const;
    ItemType getRootData() const;
    bool add(const ItemType& newData);
    bool remove(const ItemType& data);
    void clear();
    ItemType getEntry(const ItemType& anEntry) const;
    bool contains(const ItemType& anEntry) const;
    ~LinkedBTree();
    
};  // End of block

#include "LinkedBTree.cpp"

#endif