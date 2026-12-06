#include "text.h"

// 二叉链
typedef struct BinaryTreeNode {
	struct BinaryTreeNode* left; // 指向左孩子的指针
	struct BinaryTreeNode* right; // 指向右孩子的指针
	BTDataType data; // 数据元素
}BTNode;

// 三叉链
typedef struct BinaryTreeNode {
	struct BinaryTreeNode* left; // 指向左孩子的指针
	struct BinaryTreeNode* right; // 指向右孩子的指针
	struct BinaryTreeNode* parent; // 指向双亲的指针
	BTDataType data; // 数据元素
}BTNode;