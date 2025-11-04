#ifndef RECCHECK
//if you want to add any #includes like <iostream> you must do them here (before the next endif)

#endif

#include "equal-paths.h"
using namespace std;


// You may add any prototypes of helper functions here

bool equalPaths(Node * root)
{
    // Add your code below

    // Base case to check if root is null (empty)
    if (root == nullptr){
      // No leaves so no depths to compare
      return true;
    }

    // Create a variable to stop the depth of the first leaf node
    int depth = -1;

    // Call helper function
    return comparePaths(root, 0, depth);

}

// Helper function
bool comparePaths(Node* node, int currentLength, int& leafDepth){
  // Base case
  if(node == nullptr){
    return true;
  }

  // Leaf node case
  if(node->left == nullptr && node->right == nullptr){
    if(leafDepth == -1){
      // Set depth of the first leaf node
      leafDepth = currentLength;
      return true;
    }else{
      // Compare leaf node depth with the others
      return currentLength == leafDepth;
    }
  }

  // Perform recursion to check left and right subtrees
  bool isLeftSame = comparePaths(node->left, currentLength + 1, leafDepth);
  bool isRightSame = comparePaths(node->right, currentLength + 1, leafDepth);

  // Check if left and right subtrees have the same leaf depth
  return isLeftSame && isRightSame;

}

