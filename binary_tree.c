#include<stdio.h>
#include<stdlib.h>
#include<math.h>

struct Node{
  int data;
  struct Node* left;
  struct Node* right;
};

//function to create a new node
struct Node* createNode(int data){
  struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
  newNode->data = data;
  newNode->left = NULL;
  newNode->right = NULL;
  return newNode;
}

// Queue implementation for Level Order
struct Queue {
    int front, rear, size;
    unsigned capacity;
    struct Node** array;
};

// Create a queue
struct Queue* createQueue(unsigned capacity) {
    struct Queue* queue = (struct Queue*)malloc(sizeof(struct Queue));
    queue->capacity = capacity;
    queue->front = queue->size = 0;
    queue->rear = capacity - 1;
    queue->array = (struct Node**)malloc(queue->capacity * sizeof(struct Node*));
    return queue;
}

int isEmpty(struct Queue* queue) {
    return (queue->size == 0);
}

void enqueue(struct Queue* queue, struct Node* item) {
    if (queue->size == queue->capacity) return; // queue full
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->array[queue->rear] = item;
    queue->size++;
}

struct Node* dequeue(struct Queue* queue) {
    if (isEmpty(queue)) return NULL;
    struct Node* item = queue->array[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return item;
}

void levelOrder(struct Node* root) {
    if (root == NULL) return;

    struct Queue* queue = createQueue(100); // capacity = 100 nodes
    enqueue(queue, root);

    while (!isEmpty(queue)) {
        int levelSize = queue->size;  // number of nodes at current level

        for (int i = 0; i < levelSize; i++) {
            struct Node* current = dequeue(queue);
            printf("%d ", current->data);

            if (current->left != NULL) enqueue(queue, current->left);
            if (current->right != NULL) enqueue(queue, current->right);
        }
         
    }
}

// Preorder Traversal (D->L->R)
void preorder(struct Node* root){
 if(root==NULL) return;  
 printf(" %d  ", root->data);
 preorder(root->left);
 preorder(root->right);
}

// Inorder Traversal (L->D->R)
void inorder(struct Node* root){
  if(root == NULL) return;
  inorder(root->left);
  printf(" %d ",root->data);
  inorder(root->right);
}

// Postorder Traversal (L->R->D)
void postorder(struct Node* root){
  if(root == NULL)return;
  postorder(root->left);
  postorder(root->right);
  printf(" %d ",root->data);
}

// Count total nodes in the tree
int countNodes(struct Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Count  no. of leaf nodes
int Countleaf(struct Node* root){
    if(root==NULL) return 0;
    else if(root->left==NULL && root->right==NULL)
    return 1;
    else 
    return Countleaf(root->left)+Countleaf(root->right);
}

// Count of N2 nodes 

int CntN2(struct Node* root){
    if(root==NULL) return 0;
    else if(root->left==NULL && root->right==NULL)
    return 0;         // <<-----only difference here  from count nodes is the addition of the 3rd else if condition and the change of return  0  from 1 in this else if condition .
     else if( root->left!=NULL && root->right!= NULL)
      return 1+CntN2(root->left)+CntN2(root->right);
     else 
      return CntN2(root->left) + CntN2(root->right);
}

// Count no. of N1 nodes
   int CntN1(struct Node* root){
    if(root==NULL) return 0;
    else if(root->left==NULL && root->right==NULL)
    return 0;         
     else if( root->left!=NULL && root->right!= NULL)
      return  CntN1(root->left)+CntN1(root->right);
     else 
      return 1 + CntN1(root->left) + CntN1(root->right);
}

 int max (int a , int b){
    return(a>b)?a:b;
 }
// Height of tree 
int Height(struct Node* root){
    if(root==NULL) return 0;
    else if(root->left==NULL && root->right==NULL)
    return 0;         
     else
     return 1 + max(Height(root->left) , Height(root->right));

}

//strictly binary tree

bool strictBinary(struct Node* root){
    if(root == NULL) re
}

int main(){
    struct Node* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);

    printf(" Preorder Traversal ");
    preorder(root);
    printf(" \n ");

    printf(" Inorder Traversal ");
    inorder(root);
    printf(" \n ");

    printf(" Postorder Traversal ");
    postorder(root);
    printf(" \n ");

    printf(" Level Order Traversal ");
    levelOrder(root);
    printf(" \n ");

    printf(" Total number of nodes = %d\n", countNodes(root));

    printf(" Total no. of leaf nodes = %d\n", Countleaf(root)); 

    printf(" Total no. of N2 nodes are %d\n", CntN2(root));

    printf(" Total no. of N1 nodes are %d\n", CntN1(root));

    printf("Height of the tree %d\n", Height(root));


    return 0;
}
