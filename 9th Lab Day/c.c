#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *left;
    struct node *right;
};
struct node *root = NULL;
struct node *create_node(char x){
    struct node *newnode;
    newnode = (struct node*) malloc (sizeof(struct node));
    newnode -> data = x;
    newnode -> left = NULL;
    newnode -> right = NULL;
    return newnode;
}
void traverse(struct node *root){
    if ( root == NULL)
        return;
    traverse (root -> left);
    printf("%d ", root -> data);
    traverse(root -> right);
}
struct node *inserBST(struct node *root, int value){
    if(root == NULL){
        return create_node(value);
    }
    if(root -> data < value){
        root -> right = inserBST(root -> right , value);
    }
    else if(root -> data > value){
        root -> left = inserBST(root -> left, value);
    }
    return root;
}
struct node *findmax(struct node *root){
    while(root -> right != NULL){
        root = root -> right;
    }
    return root;
}
struct node *deleteBST(struct node *root, int value){
    if(root == NULL){
        return root;
    }
    if(root -> data < value){
        root -> right = deleteBST(root -> right , value);
    }
    else if(root -> data > value){
        root -> left = deleteBST(root -> left, value);
    }
    else{
        if(root -> left == NULL && root -> right == NULL){
            struct node *temp = root -> left;
            free(root);
            return temp;
        }
        else if(root -> left == NULL){
            struct node *temp = root -> right;
            free(root);
            return temp;
        }
        else if(root ->right == NULL){
            struct node *temp = root -> left;
            free(root);
            return temp;
        }
        else{
            struct node *temp = findmax(root -> left);
            root -> data = temp -> data;
            root -> left = deleteBST(root -> left, temp -> data);
        }
    }
    
    return root;
}


int main(){
    root = inserBST(root, 10);
    inserBST(root, 2);
    inserBST(root, 5);
     inserBST(root, 22);
     inserBST(root, 17);
     inserBST(root, 1);
     inserBST(root, 35);
     inserBST(root, 40);

    traverse(root);
    
    deleteBST(root, 10);
    printf("After Delete: \n");

    traverse(root);
    return 0;
}
