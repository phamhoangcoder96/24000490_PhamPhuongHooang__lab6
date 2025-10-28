/* bai8.c - Simple benchmark: BST vs AVL (build time, height, comparisons in searches) */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node { int key; struct Node *left,*right; } Node;
Node* newNode(int k){ Node* p=(Node*)malloc(sizeof(Node)); p->key=k; p->left=p->right=NULL; return p; }
Node* insertBST(Node* r, int k){ if(!r) return newNode(k); if(k<r->key) r->left = insertBST(r->left,k); else if(k>r->key) r->right = insertBST(r->right,k); return r; }
int cmpCount;
int searchBSTCount(Node* r,int k){ if(!r) return 0; cmpCount++; if(r->key==k) return 1; if(k < r->key) return searchBSTCount(r->left,k); return searchBSTCount(r->right,k); }

typedef struct AVL { int key,h; struct AVL *left,*right; } AVL;
int H(AVL* r){ return r? r->h : 0; }
AVL* newAVL(int k){ AVL* p=(AVL*)malloc(sizeof(AVL)); p->key=k; p->h=1; p->left=p->right=NULL; return p; }
int max2(int a,int b){ return a>b?a:b; }
AVL* rightRotate(AVL* y){ AVL* x=y->left; AVL* T2=x->right; x->right=y; y->left=T2; y->h = 1 + max2(H(y->left), H(y->right)); x->h = 1 + max2(H(x->left), H(x->right)); return x; }
AVL* leftRotate(AVL* x){ AVL* y=x->right; AVL* T2=y->left; y->left=x; x->right=T2; x->h = 1 + max2(H(x->left), H(x->right)); y->h = 1 + max2(H(y->left), H(y->right)); return y; }
int BF(AVL* r){ return r? H(r->left)-H(r->right) : 0; }
AVL* insertAVL(AVL* node, int key){
    if(!node) return newAVL(key);
    if(key < node->key) node->left = insertAVL(node->left, key);
    else if(key > node->key) node->right = insertAVL(node->right, key);
    node->h = 1 + max2(H(node->left), H(node->right));
    int bf = BF(node);
    if(bf > 1 && key < node->left->key) return rightRotate(node);
    if(bf < -1 && key > node->right->key) return leftRotate(node);
    if(bf > 1 && key > node->left->key){ node->left = leftRotate(node->left); return rightRotate(node); }
    if(bf < -1 && key < node->right->key){ node->right = rightRotate(node->right); return leftRotate(node); }
    return node;
}
int searchAVLCount(AVL* r,int k){ if(!r) return 0; cmpCount++; if(r->key==k) return 1; if(k<r->key) return searchAVLCount(r->left,k); return searchAVLCount(r->right,k); }

int heightNode(Node* r){ if(!r) return 0; int hl=heightNode(r->left), hr=heightNode(r->right); return (hl>hr?hl:hr)+1; }
int heightAVL(AVL* r){ if(!r) return 0; int hl=heightAVL(r->left), hr=heightAVL(r->right); return (hl>hr?hl:hr)+1; }

double ms(clock_t t0, clock_t t1){ return 1000.0*(t1 - t0)/CLOCKS_PER_SEC; }

int main(){
    int n = 2000;
    int trials = 200;
    int *arr = malloc(n * sizeof(int));
    for(int i=0;i<n;i++) arr[i]=i+1; // worst-case: sorted insertion
    Node* bst = NULL; AVL* avl = NULL;
    clock_t t0 = clock();
    for(int i=0;i<n;i++) bst = insertBST(bst, arr[i]);
    clock_t t1 = clock();
    printf("BST build time: %.2f ms\n", ms(t0,t1));
    t0 = clock();
    for(int i=0;i<n;i++) avl = insertAVL(avl, arr[i]);
    t1 = clock();
    printf("AVL build time: %.2f ms\n", ms(t0,t1));
    printf("BST height = %d\n", heightNode(bst));
    printf("AVL height = %d\n", heightAVL(avl));
    srand(1234);
    cmpCount = 0; t0 = clock();
    for(int i=0;i<trials;i++){ int key = rand()%n + 1; searchBSTCount(bst,key); }
    t1 = clock();
    printf("BST search trials time: %.2f ms, comparisons = %d\n", ms(t0,t1), cmpCount);
    srand(1234);
    cmpCount = 0; t0 = clock();
    for(int i=0;i<trials;i++){ int key = rand()%n + 1; searchAVLCount(avl,key); }
    t1 = clock();
    printf("AVL search trials time: %.2f ms, comparisons = %d\n", ms(t0,t1), cmpCount);
    free(arr);
    return 0;
}