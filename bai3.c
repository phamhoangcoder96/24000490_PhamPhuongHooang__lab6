/* bai3.c - Expression tree: infix->postfix (shunting-yard), build tree from postfix, evaluate, print infix with minimal parentheses
   Note: basic implementation supports integers, + - * / and parentheses.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct ENode { char tok[32]; struct ENode *left, *right; } ENode;
ENode* newENode(const char* t){ ENode* p=(ENode*)malloc(sizeof(ENode)); strncpy(p->tok,t,31); p->tok[31]=0; p->left=p->right=NULL; return p; }
int isOp(char c){ return c=='+'||c=='-'||c=='*'||c=='/'; }
int prec(char op){ if(op=='+'||op=='-') return 1; if(op=='*'||op=='/') return 2; return 0; }

char** tokenize(const char* s, int* cnt){
    int len=strlen(s);
    char** arr = malloc(256*sizeof(char*)); *cnt=0;
    int i=0;
    while(i<len){
        if(isspace((unsigned char)s[i])){ i++; continue; }
        if(isdigit((unsigned char)s[i]) || (s[i]=='-' && i+1<len && isdigit((unsigned char)s[i+1]) && (i==0 || s[i-1]=='(' || isspace((unsigned char)s[i-1])))){
            int j=i+1; while(j<len && isdigit((unsigned char)s[j])) j++;
            int L=j-i; char* t=malloc(L+1); memcpy(t,s+i,L); t[L]=0; arr[(*cnt)++]=t; i=j;
        } else { char* t=malloc(2); t[0]=s[i]; t[1]=0; arr[(*cnt)++]=t; i++; }
    }
    return arr;
}

char* infixToPostfix(const char* s){
    char** tok; int tn; tok = tokenize(s,&tn);
    char* out = malloc(8192); out[0]=0;
    char st[512]; int top=-1;
    for(int i=0;i<tn;i++){
        char* t = tok[i];
        if(isdigit((unsigned char)t[0]) || (t[0]=='-' && isdigit((unsigned char)t[1]))){
            strcat(out, t); strcat(out, " ");
        } else if(isOp(t[0])){
            while(top>=0 && isOp(st[top]) && ( (prec(st[top])>prec(t[0])) || (prec(st[top])==prec(t[0]) ) )){
                char tmp[3] = { st[top--], 0 }; strcat(out,tmp); strcat(out," ");
            }
            st[++top] = t[0];
        } else if(t[0]=='('){
            st[++top] = '(';
        } else if(t[0]==')'){
            while(top>=0 && st[top] != '('){
                char tmp[3] = { st[top--], 0 }; strcat(out,tmp); strcat(out," ");
            }
            if(top>=0 && st[top]=='(') top--;
        }
        free(t);
    }
    free(tok);
    while(top>=0){
        if(st[top]!='(' && st[top]!=')'){ char tmp[3] = { st[top], 0 }; strcat(out,tmp); strcat(out," "); }
        top--;
    }
    return out;
}

ENode* buildExprTree(const char* postfix){
    char* cp = strdup(postfix);
    char* p = strtok(cp," ");
    ENode* stack[1024]; int top=-1;
    while(p){
        if(isOp(p[0]) && p[1]==0){
            ENode* r = newENode(p);
            r->right = stack[top--];
            r->left = stack[top--];
            stack[++top] = r;
        } else {
            stack[++top] = newENode(p);
        }
        p = strtok(NULL," ");
    }
    ENode* root = (top>=0)? stack[top] : NULL;
    free(cp);
    return root;
}

int eval(ENode* r){
    if(!r) return 0;
    if(!isOp(r->tok[0]) || r->tok[1]!=0) return atoi(r->tok);
    int L = eval(r->left), R = eval(r->right);
    char op = r->tok[0];
    if(op=='+') return L+R;
    if(op=='-') return L-R;
    if(op=='*') return L*R;
    if(op=='/') return L/R;
    return 0;
}

void printInfix(ENode* r){
    if(!r) return;
    if(!isOp(r->tok[0]) || r->tok[1]!=0){ printf("%s", r->tok); return; }
    int p = prec(r->tok[0]);
    if(r->left && isOp(r->left->tok[0]) && prec(r->left->tok[0]) < p){
        printf("("); printInfix(r->left); printf(")");
    } else printInfix(r->left);
    printf(" %s ", r->tok);
    if(r->right && isOp(r->right->tok[0]) && (prec(r->right->tok[0]) < p || (prec(r->right->tok[0])==p && (r->tok[0]=='-' || r->tok[0]=='/')))){
        printf("("); printInfix(r->right); printf(")");
    } else printInfix(r->right);
}

int main(){
    const char* inf = "3 + 4 * (2 - 1) - 5 / (1+1)";
    printf("Infix: %s\n", inf);
    char* post = infixToPostfix(inf);
    printf("Postfix: %s\n", post);
    ENode* root = buildExprTree(post);
    printf("Evaluated = %d\n", eval(root));
    printf("Minimal-parentheses infix: ");
    printInfix(root); printf("\n");
    free(post);
    return 0;
}