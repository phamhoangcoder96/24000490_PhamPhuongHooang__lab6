/* bai5.c - Reconstruct tree from preorder and inorder, compute stats */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int key; struct Node *left,*right; } Node;
Node* newNode(int k){ Node* p=(Node*)malloc(sizeof(Node)); p->key=k; p->left=p->right=NULL; return p; }

int findIndex(int arr[], int l, int r, int val){ for(int i=l;i<=r;i++) if(arr[i]==val) return i; return -1; }

Node* buildRec(int pre[], int preL, int preR, int in[], int inL, int inR){
    if(preL>preR || inL>inR) return NULL;
    int rootVal = pre[preL];
    Node* root = newNode(rootVal);
    int idx = findIndex(in, inL, inR, rootVal);
    if(idx==-1) return NULL;
    int leftSize = idx - inL;
    root->left = buildRec(pre, preL+1, preL+leftSize, in, inL, idx-1);
    root->right = buildRec(pre, preL+leftSize+1, preR, in, idx+1, inR);
    return root;
}

Node* buildTree(int pre[], int in[], int n){ return buildRec(pre,0,n-1,in,0,n-1); }

int countNodes(Node* r){ if(!r) return 0; return 1 + countNodes(r->left) + countNodes(r->right); }
int countLeaves(Node* r){ if(!r) return 0; if(!r->left && !r->right) return 1; return countLeaves(r->left)+countLeaves(r->right); }
int countDeg1(Node* r){ if(!r) return 0; int cnt = ((r->left && !r->right) || (!r->left && r->right)) ? 1:0; return cnt + countDeg1(r->left) + countDeg1(r->right); }
int height(Node* r){ if(!r) return 0; int hl=height(r->left), hr=height(r->right); return (hl>hr?hl:hr)+1; }

void printUnbalanced(Node* r){
    if(!r) return;
    int hl = height(r->left), hr = height(r->right);
    if(abs(hl-hr) > 1) printf("Node %d has |hL-hR| = %d\n", r->key, abs(hl-hr));
    printUnbalanced(r->left); printUnbalanced(r->right);
}

int main(){
    int pre[] = {3,9,20,15,7};
    int in[]  = {9,3,15,20,7};
    int n = 5;
    Node* root = buildTree(pre,in,n);
    printf("Nodes = %d\n", countNodes(root));
    printf("Leaves = %d\n", countLeaves(root));
    printf("Degree-1 nodes = %d\n", countDeg1(root));
    printf("Height = %d\n", height(root));
    printf("Nodes with |hL-hR| > 1:\\n");
    printUnbalanced(root);
    return 0;
}