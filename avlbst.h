#ifndef AVLBST_H
#define AVLBST_H

#include <iostream>
#include <exception>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include "bst.h"

struct KeyError { };

/**
* A special kind of node for an AVL tree, which adds the balance as a data member, plus
* other additional helper functions. You do NOT need to implement any functionality or
* add additional data members or helper functions.
*/
template <typename Key, typename Value>
class AVLNode : public Node<Key, Value>
{
public:
    // Constructor/destructor.
    AVLNode(const Key& key, const Value& value, AVLNode<Key, Value>* parent);
    virtual ~AVLNode();

    // Getter/setter for the node's height.
    int8_t getBalance () const;
    void setBalance (int8_t balance);
    void updateBalance(int8_t diff);

    // Height methods
    int getHeight() const {return height;}
    void setHeight(int h) {height = h;}

    // Getters for parent, left, and right. These need to be redefined since they
    // return pointers to AVLNodes - not plain Nodes. See the Node class in bst.h
    // for more information.
    virtual AVLNode<Key, Value>* getParent() const override;
    virtual AVLNode<Key, Value>* getLeft() const override;
    virtual AVLNode<Key, Value>* getRight() const override;

protected:
    int8_t balance_;    // effectively a signed char
    int height;
};

/*
  -------------------------------------------------
  Begin implementations for the AVLNode class.
  -------------------------------------------------
*/

/**
* An explicit constructor to initialize the elements by calling the base class constructor
*/
template<class Key, class Value>
AVLNode<Key, Value>::AVLNode(const Key& key, const Value& value, AVLNode<Key, Value> *parent) :
    Node<Key, Value>(key, value, parent), balance_(0), height(1)
{

}

/**
* A destructor which does nothing.
*/
template<class Key, class Value>
AVLNode<Key, Value>::~AVLNode()
{

}

/**
* A getter for the balance of a AVLNode.
*/
template<class Key, class Value>
int8_t AVLNode<Key, Value>::getBalance() const
{
    return balance_;
}

/**
* A setter for the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::setBalance(int8_t balance)
{
    balance_ = balance;
}

/**
* Adds diff to the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::updateBalance(int8_t diff)
{
    balance_ += diff;
}

/**
* An overridden function for getting the parent since a static_cast is necessary to make sure
* that our node is a AVLNode.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getParent() const
{
    return static_cast<AVLNode<Key, Value>*>(this->parent_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getLeft() const
{
    return static_cast<AVLNode<Key, Value>*>(this->left_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getRight() const
{
    return static_cast<AVLNode<Key, Value>*>(this->right_);
}


/*
  -----------------------------------------------
  End implementations for the AVLNode class.
  -----------------------------------------------
*/


template <class Key, class Value>
class AVLTree : public BinarySearchTree<Key, Value>
{
public:
    virtual void insert (const std::pair<const Key, Value> &new_item); // TODO
    virtual void remove(const Key& key);  // TODO
protected:
    virtual void nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2);

    // Add helper functions here
    Node<Key, Value>* rightRotate(Node<Key, Value>* n1);
    Node<Key, Value>* leftRotate(Node<Key, Value>* n1);
    int8_t getBalance(Node<Key, Value>* node);
    void setBalance(Node<Key, Value>* node, int8_t balance);
    int accessHeight(Node<Key, Value>* node);
    void updateHeight(Node<Key, Value>* node);
    int calculateHeight(Node<Key, Value>* node);
    void balanceUp(Node<Key, Value>* start);
    

};

/*
 * Recall: If key is already in the tree, you should 
 * overwrite the current value with the updated value.
 */
template<class Key, class Value>
void AVLTree<Key, Value>::insert (const std::pair<const Key, Value> &new_item)
{
    // TODO

    // Empty tree case
    if(this->root_ == nullptr){
      this->root_ = new AVLNode<Key, Value>(new_item.first, new_item.second, nullptr);
      return;
    }

    // Create nodes to track current and parent nodes
    Node<Key, Value>* current = this->root_;
    AVLNode<Key, Value>* parent = nullptr;

    // Locate insertion point with looping
    while(current != nullptr){
      parent = static_cast<AVLNode<Key, Value>*>(current);
      if(new_item.first < current->getKey()){
        current = current->getLeft();
      }else if (new_item.first > current->getKey()){
        current = current->getRight();
      }else{
        current->setValue(new_item.second);
        return;
      }
    }

    // Create AVL Node and cast the parent
    //AVL<Node, Value>* avlParent = static_cast<AVLNode<Key, Value>*>(parent);
    AVLNode<Key, Value>* newNode = new AVLNode<Key, Value>(new_item.first, new_item.second, parent);

    // Add new node to parent and check if it goes to the left or right
    if(new_item.first < parent->getKey()){
      parent->setLeft(newNode);
    }else{
      parent->setRight(newNode);
    }

    // Call BST parent class for insert
    //BinarySearchTree<Key, Value>::insert(new_item);

    // Get the position of the key of the node pair
    //Node<Key, Value>* current = this->internalFind(new_item.first);

    // Call balance helper function
    balanceUp(newNode);
    
}


// Helper function for accessing height
template<class Key, class Value>
int AVLTree<Key, Value>::accessHeight(Node<Key, Value>* node){
  // For empty subtree
  if (node == nullptr){
    return -1;
  }

  // Cast node to AVL node and get height
  AVLNode<Key, Value>* avlNode = static_cast<AVLNode<Key, Value>*>(node);
  return avlNode->getHeight();
}

// Helper function for updating height
template<class Key, class Value>
void AVLTree<Key, Value>::updateHeight(Node<Key, Value>* node){
  if (node == nullptr){
    return;
  }

  // Case node to AVL and create variable
  AVLNode<Key, Value>* avlNode = static_cast<AVLNode<Key, Value>*>(node);

  // Access left and right heights
  int leftHeight = accessHeight(node->getLeft());
  int rightHeight = accessHeight(node->getRight());

  // Update height with the maximum of the left and right heights plus one
  avlNode->setHeight(1 + std::max(leftHeight, rightHeight));

  // Update balance
  avlNode->setBalance(leftHeight - rightHeight);
}


// Helper function for calculating height
template<class Key, class Value>
int AVLTree<Key, Value>::calculateHeight(Node<Key, Value>* node){

  return accessHeight(node);
}


// Helper function for balancing
template<class Key, class Value>
void AVLTree<Key, Value>::balanceUp(Node<Key, Value>* start){


  // Create and set current node to where it starts
  AVLNode<Key, Value>* current = static_cast<AVLNode<Key, Value>*>(start);

  // Loop through to find position
  while(current != nullptr){


    // Begin with updating heights
    updateHeight(current);

    // Create variable to see if rebalance is needed
    int balance = current->getBalance();

    // Store parent before rotation
    AVLNode<Key, Value>* parent = static_cast<AVLNode<Key, Value>*>(current->getParent());

    //std::cout << "checking node" << current->getKey() << " height: " << current->getHeight() << "balance: " << balance << std::endl;

    // Left rotation
    if(balance > 1){

      //std::cout << "left heavy " << balance << std::endl;

      // Get balance of left child

      int leftChildBalance = getBalance(current->getLeft());

      //std::cout << "left child balance: " << leftChildBalance << std::endl;

      // Check for left left structure
      if(leftChildBalance >= 0){
        //std::cout << "left left" << std::endl;

        current = static_cast<AVLNode<Key, Value>*>(rightRotate(current));
      }else{

        //std::cout << "left right" << std::endl;
       
        current->setLeft(leftRotate(current->getLeft()));
  
        
        current = static_cast<AVLNode<Key, Value>*>(rightRotate(current));
      }

      //std::cout << "after rotation current: " << current->getKey() << std::endl;

      if(current->getParent() == nullptr){
        this->root_ = current;
      }
      updateHeight(current);
      current = parent;
      continue;

    }
    // Right rotation
    else if(balance < -1){

      //std::cout << "right heave balance: " << balance << std::endl;

      // Get balance of right child
      int rightChildBalance = getBalance(current->getRight());

      //std::cout << "right child balance: " << rightChildBalance << std::endl;

      // Check for right right structure
      if(rightChildBalance <= 0){

        //std::cout << "right right" << std::endl;

        current = static_cast<AVLNode<Key, Value>*>(leftRotate(current));
      }else{

          //std::cout << "right left" << std::endl;
          current->setRight(rightRotate(current->getRight()));
    
          current = static_cast<AVLNode<Key, Value>*>(leftRotate(current));
      }

      //std::cout << "after rotation current: " << current->getKey() << std::endl;
  
    

      // Update root pointer
      if(current->getParent() == nullptr){
        this->root_ = current;
        //std::cout << "updated root: " << current->getKey() << std::endl;
      }

      updateHeight(current);

      // Update current to its parent for going up the AVL tree
      current = parent;
      continue;
    }


    current = parent;

    //std::cout << "balance complete" << std::endl;

  }
    

}

// Helper function for right rotation
template<class Key, class Value>
Node<Key, Value>* AVLTree<Key, Value>::rightRotate(Node<Key, Value>* node1){
  if(node1 == nullptr){
    return nullptr;
  }

  // Case to AVL Node
  AVLNode<Key, Value>* n1 = static_cast<AVLNode<Key, Value>*>(node1);
  if(n1->getLeft() == nullptr){
    return n1;
  }

  // Perform rotation
  AVLNode<Key, Value>* n2 = static_cast<AVLNode<Key, Value>*>(n1->getLeft());
  n1->setLeft(n2->getRight());
  n2->setRight(n1);

  // Update parent pointers
  n2->setParent(n1->getParent());
  n1->setParent(n2);
  if(n1->getLeft() != nullptr){
    n1->getLeft()->setParent(n1);
  }

  // Update parent's child pointer
  if(n2->getParent() != nullptr){
    if(n2->getParent()->getLeft() == n1){
      n2->getParent()->setLeft(n2);
    }else{
      n2->getParent()->setRight(n2);
    }
  }

  // Update heights
  updateHeight(n1);
  updateHeight(n2);

  // Calculate heights with balance
  //int n1leftHeight = calculateHeight(n1->getLeft());
  //int n1rightHeight = calculateHeight(n1->getRight());
  //n1->setBalance(n1rightHeight - n1leftHeight);

  //int n2leftHeight = calculateHeight(n2->getLeft());
  //int n2rightHeight = calculateHeight(n2->getRight());
  //n2->setBalance(n2rightHeight - n2leftHeight);

  return n2;
}

// Helper function for left rotation
template<class Key, class Value>
Node<Key, Value>* AVLTree<Key, Value>::leftRotate(Node<Key, Value>* node1){
  if(node1 == nullptr){
    return nullptr;
  }

  // Case to AVL Node
  AVLNode<Key, Value>* n1 = static_cast<AVLNode<Key, Value>*>(node1);
  if(n1->getRight() == nullptr){
    return n1;
  }

  // Perform rotation
  AVLNode<Key, Value>* n2 = static_cast<AVLNode<Key, Value>*>(n1->getRight());
  n1->setRight(n2->getLeft());
  n2->setLeft(n1);

  // Update parent pointers
  n2->setParent(n1->getParent());
  n1->setParent(n2);
  if(n1->getRight() != nullptr){
    n1->getRight()->setParent(n1);
  }

  // Update parent's child pointer
  if(n2->getParent() != nullptr){
    if(n2->getParent()->getLeft() == n1){
      n2->getParent()->setLeft(n2);
    }else{
      n2->getParent()->setRight(n2);
    }
  }

  // Update heights
  updateHeight(n1);
  updateHeight(n2);

  // Update heights
  //int n1leftHeight = calculateHeight(n1->getLeft());
  //int n1rightHeight = calculateHeight(n1->getRight());
  //n1->setBalance(n1rightHeight - n1leftHeight);

  //int n2leftHeight = calculateHeight(n2->getLeft());
  //int n2rightHeight = calculateHeight(n2->getRight());
  //n2->setBalance(n2rightHeight - n2leftHeight);

  return n2;
}

// Helper function for getting height
template<class Key, class Value>
int8_t AVLTree<Key, Value>::getBalance(Node<Key, Value>* node){
  if(node == nullptr){
    return 0;
  }
  AVLNode<Key, Value>* avlNode = static_cast<AVLNode<Key, Value>*>(node);
  return avlNode->getBalance();
}

// Helper function for setting height
template<class Key, class Value>
void AVLTree<Key, Value>::setBalance(Node<Key, Value>* node, int8_t balance){
  if(node == nullptr){
    return;
  }
  AVLNode<Key, Value>* avlNode = static_cast<AVLNode<Key, Value>*>(node);
  avlNode->setBalance(balance);
}

/*
 * Recall: The writeup specifies that if a node has 2 children you
 * should swap with the predecessor and then remove.
 */
template<class Key, class Value>
void AVLTree<Key, Value>:: remove(const Key& key)
{
    // TODO




    // Find the node to remove based on key
    Node<Key, Value>* removeNode = this->internalFind(key);
    // Node does not exist
    if(removeNode == nullptr){
      return;
    }

    // BinarySearchTree<Key, Value>::remove(key);

    // if(this->root_ != nullptr){
    //   balanceUp(this->root_);
    //   //balanceUp(this->root_);
    // }


    // Store parent of removed node
    AVLNode<Key, Value>* removeNodeParent = static_cast<AVLNode<Key, Value>*>(removeNode->getParent());

    // // Keep track of the parent of the node
    AVLNode<Key, Value>* start = nullptr;

    // Check if node has two children and that swap is needed
    if(removeNode->getLeft() != nullptr && removeNode->getRight() != nullptr){
      // Ge the predecessor with left subtree
      AVLNode<Key, Value>* predecessor = static_cast<AVLNode<Key, Value>*>(removeNode->getLeft());
      // Get rightmost node of left subtree
      while(predecessor->getRight() != nullptr){
        //predecessor = predecessor->getRight();
        predecessor = static_cast<AVLNode<Key, Value>*>(predecessor->getRight());
      }


      AVLNode<Key, Value>* predecessorParent = static_cast<AVLNode<Key, Value>*>(predecessor->getParent());


      // Check if predecessor parent is the node to be removed
      if(predecessorParent == removeNode){
        // Start balancing with the predecessor of parent
        start = removeNodeParent;
      }else{
        // Start from predecessor parent
        start = predecessorParent;
      }

    }else{
      start = removeNodeParent;
    }


    // Call BST parent class for remove
    BinarySearchTree<Key, Value>::remove(key);

    if(start == nullptr && this->root_ != nullptr){
      start = static_cast<AVLNode<Key, Value>*>(this->root_);
    }

    // Call balance helper function
    if(start != nullptr){
      balanceUp(start);
    } 
 
}

template<class Key, class Value>
void AVLTree<Key, Value>::nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2)
{
    BinarySearchTree<Key, Value>::nodeSwap(n1, n2);
    int8_t tempB = n1->getBalance();
    n1->setBalance(n2->getBalance());
    n2->setBalance(tempB);
}


#endif
