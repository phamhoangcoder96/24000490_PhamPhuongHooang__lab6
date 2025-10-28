/* bai1.c - BST basic: declare node, init, insert, search, delete, traversals */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

Node* newNode(int k){
    Node* p = (Node*)malloc(sizeof(Node));
    p->key = k; p->left = p->right = NULL;
    return p;
}

Node* insert(Node* r, int k){
    if(!r) return newNode(k);
    if(k < r->key) r->left = insert(r->left, k);
    else if(k > r->key) r->right = insert(r->right, k);
    return r;
}

Node* search(Node* r, int k){
    if(!r) return NULL;
    if(r->key == k) return r;
    if(k < r->key) return search(r->left, k);
    return search(r->right, k);
}

Node* minNode(Node* r){
    Node* p = r;
    while(p && p->left) p = p->left;
    return p;
}

Node* deleteNode(Node* root, int k){
    if(!root) return NULL;
    if(k < root->key) root->left = deleteNode(root->left, k);
    else if(k > root->key) root->right = deleteNode(root->right, k);
    else {
        if(!root->left){
            Node* t = root->right;
            free(root);
            return t;
        } else if(!root->right){
            Node* t = root->left;
            free(root);
            return t;
        } else {
            Node* succ = minNode(root->right);
            root->key = succ->key;
            root->right = deleteNode(root->right, succ->key);
        }
    }
    return root;
}

void NLR(Node* r){ if(!r) return; printf("%d ", r->key); NLR(r->left); NLR(r->right); }
void LNR(Node* r){ if(!r) return; LNR(r->left); printf("%d ", r->key); LNR(r->right); }
void LRN(Node* r){ if(!r) return; LRN(r->left); LRN(r->right); printf("%d ", r->key); }

int main(){
    Node* root = NULL;
    int keys[] = {50,30,70,20,40,60,80};
    for(int i=0;i<7;i++) root = insert(root, keys[i]);
    printf("NLR: "); NLR(root); printf("\n");
    printf("LNR: "); LNR(root); printf("\n");
    printf("LRN: "); LRN(root); printf("\n");
    int x = 40;
    printf("Search %d: %s\n", x, search(root,x)? "Found":"Not found");
    root = deleteNode(root, 50);
    printf("After delete 50, LNR: "); LNR(root); printf("\n");
    return 0;
}