/* bai2.c - build tree from heap-like array (-1 empty), traversals, BFS, leaf count, height */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int key; struct Node *left, *right; } Node;
Node* newNode(int k){ Node* p=(Node*)malloc(sizeof(Node)); p->key=k; p->left=p->right=NULL; return p; }

Node* buildFromArray(int A[], int n, int i){
    if(i>=n || A[i]==-1) return NULL;
    Node* r = newNode(A[i]);
    r->left = buildFromArray(A,n,2*i+1);
    r->right = buildFromArray(A,n,2*i+2);
    return r;
}

void NLR(Node* r){ if(!r) return; printf("%d ", r->key); NLR(r->left); NLR(r->right); }
void LNR(Node* r){ if(!r) return; LNR(r->left); printf("%d ", r->key); LNR(r->right); }
void LRN(Node* r){ if(!r) return; LRN(r->left); LRN(r->right); printf("%d ", r->key); }

/* simple queue for BFS */
typedef struct QNode{ Node* v; struct QNode* next; } QNode;
typedef struct Queue{ QNode *h,*t; } Queue;
void qinit(Queue* q){ q->h=q->t=NULL; }
void qpush(Queue* q, Node* v){ QNode* n=(QNode*)malloc(sizeof(QNode)); n->v=v; n->next=NULL; if(!q->t) q->h=q->t=n; else { q->t->next=n; q->t=n; } }
Node* qpop(Queue* q){ if(!q->h) return NULL; QNode* t=q->h; Node* v=t->v; q->h=t->next; if(!q->h) q->t=NULL; free(t); return v; }
int qempty(Queue* q){ return q->h==NULL; }

void BFS(Node* root){
    if(!root) return;
    Queue q; qinit(&q); qpush(&q, root);
    while(!qempty(&q)){
        Node* r = qpop(&q);
        printf("%d ", r->key);
        if(r->left) qpush(&q, r->left);
        if(r->right) qpush(&q, r->right);
    }
}

int countLeaves(Node* r){ if(!r) return 0; if(!r->left && !r->right) return 1; return countLeaves(r->left)+countLeaves(r->right); }
int height(Node* r){ if(!r) return 0; int hl=height(r->left), hr=height(r->right); return (hl>hr?hl:hr)+1; }

int main(){
    int A[] = {10,5,15,3,7,-1,18};
    int n = sizeof(A)/sizeof(A[0]);
    Node* root = buildFromArray(A,n,0);
    printf("NLR: "); NLR(root); printf("\n");
    printf("LNR: "); LNR(root); printf("\n");
    printf("LRN: "); LRN(root); printf("\n");
    printf("BFS: "); BFS(root); printf("\n");
    printf("Leaves = %d\n", countLeaves(root));
    printf("Height = %d\n", height(root));
    return 0;
}