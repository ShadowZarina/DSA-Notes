// Created by Adrian Zander Cauguiran

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} *BST;

int findHeight(struct Node *node);

struct Node *createNode (int data)
{
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// all funcs recursive, non-recursive
void insert (BST *root, int data)
{
    if(!*root)
    {
        *root = createNode(data);
        return;
    }
    
    if(data < (*root)->data)
        insert(&(*root)->left, data);
    else if(data > (*root)->data)
        insert(&(*root)->right, data);
}

void insert2 (BST *root, int data)
{
    while(*root)
    {
        if(data < (*root)->data)
        {
            root = &(*root)->left;
        }
        else if(data > (*root)->data)
        {
            root = &(*root)->right;
        }
        else
        {
            return;
        }
    }
    *root = createNode(data);
}

// recursive
bool member (BST root, int key)
{
    if(!root) return false;
    if(root->data == key) return true;
    return (key < root->data) ? member(root->left, key) : member(root->right, key);
}

// non-recursive
bool member2 (BST root, int key)
{
    if(!root) return false;
    if(root->data == key) return true;
    while(root)
    {
        if(key < root->data)
        {
            root = root->left;
        }
        else if(key > root->data)
        {
            root = root->right;
        }
        else
        {
            return true;
        }
    }
    return false;
}

void delete (BST *root, int key)
{
    // search 
    while(*root && (*root)->data != key)
    {
        if(key < (*root)->data)
            root = &(*root)->left;
        else if(key > (*root)->data)
            root = &(*root)->right;
    }
    if(!*root) return;
    
    // case 1: one child other child is NULL
    struct Node *toDelete = *root;
    if(!toDelete->left)
    {
        *root = toDelete->right;
        free(toDelete);
    }
    else if(!toDelete->right)
    {
        *root = toDelete->left;
        free(toDelete);
        
    }
    else
    {
        // case 2: 2 children
        struct Node **succ = &toDelete->right;
        struct Node **pred = &toDelete->left;
        
        if(findHeight(*pred) > findHeight(*succ))
        {
            while((*pred)->right)
            {
                pred = &(*pred)->right; 
            }
            toDelete->data = (*pred)->data;
            struct Node *temp = *pred;
            *pred = temp->left;
            free(temp);
        }
        
        else
        {
            while((*succ)->left)
            {
                succ = &(*succ)->left; 
            }
            toDelete->data = (*succ)->data;
            struct Node *temp = *succ;
            *succ = temp->right;
            free(temp);
        }
        
    }
}

void preorder (BST root)
{
    if(!root) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void preorder2 (BST root)
{
    if(!root) return;
    struct Node *stack[100];
    int top = -1;
    stack[++top] = root;
    
    while(top != -1)
    {
        struct Node *curr = stack[top--];
        printf("%d ", curr->data);
        // push right first so left is popped first
        if(curr->right)
            stack[++top] = curr->right;
        if(curr->left)
            stack[++top] = curr->left;
    }
}

void inorder (BST root)
{
    if(!root) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void inorder2 (BST root)
{
    if(!root) return;
    struct Node *stack[100];
    int top = -1;
    struct Node *curr = root;
    while(top != -1 || curr)
    {
        while(curr)
        {
            stack[++top] = curr;
            curr = curr->left;
        }
        
        curr = stack[top--];
        printf("%d ", curr->data);
        curr = curr->right;
    }
}

void postorder (BST root) // two stack traversal
{
    if(!root) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

void postorder2 (BST root)
{
    if(!root) return;
    struct Node *stack1[100];
    struct Node *stack2[100];
    int top1 = -1, top2 = -1;
    
    top1++;
    stack1[top1] = root;
    while(top1 != -1)
    {
        struct Node *curr = stack1[top1];
        top1--;
        top2++;
        stack2[top2] = curr;
        if(curr->left)
        {
            top1++;
            stack1[top1] = curr->left;
        }
        
        if(curr->right)
        {
            top1++;
            stack1[top1] = curr->right;
        }
    }
    
    while(top2 != -1)
    {
        printf("%d ", stack2[top2--]->data);
    }
}

int findHeight (struct Node *node)
{
    if(!node) return -1;
    int leftheight = findHeight(node->left);
    int rightheight = findHeight(node->right);
    
    if(leftheight < rightheight)
        return rightheight + 1;
    else
        return leftheight + 1;
}

int findDepth (BST root, int key)
{
    int depth = 0;
    struct Node* current = root;
    
    while (current)
    {
        if(key < current->data)
            current = current->left;
        else if(key > current->data)
            current = current->right;
        else if(current->data == key)
            return depth;
        depth++;
    }
    return -1;
}

void BFS (BST root)
{
    
    if(!root) return;
    
    const int capacity = 20;
    struct Node *queue[capacity];
    int front = 0;
    int rear = 0;
    queue[rear] = root;
    rear = (rear + 1) % capacity;
    while(front != rear)
    {
        struct Node *curr = queue[front];
        front = (front + 1) % capacity;
        printf("%d ", curr->data);
        if(curr->left)
        {
            queue[rear] = curr->left;
            rear = (rear + 1) % capacity;    
        }
        if(curr->right)
        {
            queue[rear] = curr->right;
            rear = (rear + 1) % capacity;
        }
    }
    
}

int countNodes (BST root)
{
    if(root == NULL) return 0;
    
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int countEdges (BST root)
{
    return (countNodes(root) > 0) ? countNodes(root) - 1 : 0;
}

void freeTree(BST *root)
{
    if (!root || !*root) return;

    freeTree(&(*root)->left);
    freeTree(&(*root)->right);

    free(*root);
    *root = NULL;
}

int main ()
{
    BST root = NULL;
    insert(&root, 30);
    insert(&root, 20);
    insert(&root, 40);
    insert2(&root, 15);
    insert2(&root, 25);
    insert2(&root, 35);
    insert2(&root, 50);
    insert2(&root, 26);;
    preorder(root);
    printf("\n");
    preorder2(root);
    printf("\n");
    inorder2(root);
    printf("\n");
    postorder(root);
    printf("\n");
    postorder2(root);
    printf("\n");
    printf("%d\n", findHeight(root)); // 2 distance from the deepest leaf
    printf("%d\n", findDepth(root, 50)); // distance from root
    BFS(root);
    freeTree(&root);
    
    return 0;
}
