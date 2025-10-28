/* bai4.c - BST implemented with isBST check and inorder print */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct Node { int key; struct Node *left,*right; } Node;
Node* newNode(int k){ Node* p=(Node*)malloc(sizeof(Node)); p->key=k; p->left=p->right=NULL; return p; }
Node* insertBST(Node* r, int k){ if(!r) return newNode(k); if(k < r->key) r->left = insertBST(r->left, k); else if(k > r->key) r->right = insertBST(r->right, k); return r; }
Node* minNode(Node* r){ Node* p=r; while(p && p->left) p=p->left; return p; }
Node* deleteBST(Node* root, int k){ if(!root) return NULL; if(k < root->key) root->left = deleteBST(root->left, k); else if(k > root->key) root->right = deleteBST(root->right, k); else { if(!root->left){ Node* t=root->right; free(root); return t; } else if(!root->right){ Node* t=root->left; free(root); return t; } else { Node* succ = minNode(root->right); root->key = succ->key; root->right = deleteBST(root->right, succ->key); } } return root; }
void inorder(Node* r){ if(!r) return; inorder(r->left); printf("%d ", r->key); inorder(r->right); }
int isBSTUtil(Node* r, int minVal, int maxVal){ if(!r) return 1; if(r->key <= minVal || r->key >= maxVal) return 0; return isBSTUtil(r->left, minVal, r->key) && isBSTUtil(r->right, r->key, maxVal); }
int isBST(Node* r){ return isBSTUtil(r, INT_MIN, INT_MAX); }

int main(){
    Node* root=NULL; int arr[] = {50,30,70,20,40,60,80};
    for(int i=0;i<7;i++) root = insertBST(root, arr[i]);
    printf("Inorder (sorted): "); inorder(root); printf("\n");
    printf("isBST: %s\n", isBST(root) ? "Yes" : "No");
    root = deleteBST(root, 50);
    printf("After delete 50, inorder: "); inorder(root); printf("\n");
    return 0;
}