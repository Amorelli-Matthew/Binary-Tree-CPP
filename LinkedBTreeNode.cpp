
template<class ItemType>
LinkedBTreeNode<ItemType>* LinkedBTreeNode<ItemType>::getLeftChildPtr() const {
    return leftChildPtr;
}

template<class ItemType>
LinkedBTreeNode<ItemType>* LinkedBTreeNode<ItemType>::getRightChildPtr() const {
    return rightChildPtr;
}

template<class ItemType>
void LinkedBTreeNode<ItemType>::setLeftChildPtr(LinkedBTreeNode<ItemType>* leftPtr) {
    leftChildPtr = leftPtr;
}

template<class ItemType>
void LinkedBTreeNode<ItemType>::setRightChildPtr(LinkedBTreeNode<ItemType>* rightPtr) {
    rightChildPtr = rightPtr;
}

template<class ItemType>
ItemType LinkedBTreeNode<ItemType>::getItem() const {
    return item;
}

template<class ItemType>
void LinkedBTreeNode<ItemType>::setItem(const ItemType& newItem) {
    item = newItem;
}

template<class ItemType>
LinkedBTreeNode<ItemType>::LinkedBTreeNode(const ItemType& newItem, 
                                           LinkedBTreeNode<ItemType>* leftPtr, 
                                           LinkedBTreeNode<ItemType>* rightPtr)
    : item(newItem), leftChildPtr(leftPtr), rightChildPtr(rightPtr) {}

template<class ItemType>
LinkedBTreeNode<ItemType>::LinkedBTreeNode()
    : item(ItemType()), leftChildPtr(nullptr), rightChildPtr(nullptr) {}

template<class ItemType>
bool LinkedBTreeNode<ItemType>::isLeaf() const {

    return (getLeftChildPtr() == nullptr && getRightChildPtr() == nullptr);
}

template<class ItemType>
LinkedBTreeNode<ItemType>::LinkedBTreeNode(const ItemType& newItem)
    : item(newItem), leftChildPtr(nullptr), rightChildPtr(nullptr) {}
