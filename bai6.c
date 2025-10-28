/* bai6.c - AVL tree with rotations LL, RR, LR, RL; prints rotations during inserts */
#include <stdio.h>
#include <stdlib.h>

typedef struct AVL { int key,h; struct AVL *left,*right; } AVL;
int H(AVL* r){ return r? r->h : 0; }
int max(int a,int b){ return a>b?a:b; }
AVL* newAVL(int k){ AVL* p=(AVL*)malloc(sizeof(AVL)); p->key=k; p->h=1; p->left=p->right=NULL; return p; }

AVL* rightRotate(AVL* y){
    AVL* x = y->left;
    AVL* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->h = max(H(y->left), H(y->right)) + 1;
    x->h = max(H(x->left), H(x->right)) + 1;
    return x;
}
AVL* leftRotate(AVL* x){
    AVL* y = x->right;
    AVL* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->h = max(H(x->left), H(x->right)) + 1;
    y->h = max(H(y->left), H(y->right)) + 1;
    return y;
}

int BF(AVL* r){ return r ? H(r->left) - H(r->right) : 0; }

AVL* insertAVL(AVL* node, int key){
    if(!node) return newAVL(key);
    if(key < node->key) node->left = insertAVL(node->left, key);
    else if(key > node->key) node->right = insertAVL(node->right, key);
    else return node;
    node->h = 1 + max(H(node->left), H(node->right));
    int bf = BF(node);
    if(bf > 1 && key < node->left->key){
        printf("Rotate Right (LL) at %d\n", node->key);
        return rightRotate(node);
    }
    if(bf < -1 && key > node->right->key){
        printf("Rotate Left (RR) at %d\n", node->key);
        return leftRotate(node);
    }
    if(bf > 1 && key > node->left->key){
        printf("Rotate Left-Right (LR) at %d\n", node->key);
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if(bf < -1 && key < node->right->key){
        printf("Rotate Right-Left (RL) at %d\n", node->key);
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

void preorder(AVL* r){ if(!r) return; printf("%d(h=%d) ", r->key, r->h); preorder(r->left); preorder(r->right); }

int main(){
    int keys[] = {10,20,30,40,50,25};
    AVL* root = NULL;
    for(int i=0;i<6;i++) root = insertAVL(root, keys[i]);
    printf("AVL Preorder (key(h)) : "); preorder(root); printf("\n");
    printf("AVL Height = %d\n", H(root));
    return 0;
}