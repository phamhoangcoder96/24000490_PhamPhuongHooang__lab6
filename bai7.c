/* bai7.c - Trie for lowercase a-z, autocomplete up to k suggestions; simple demo */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHA 26
typedef struct Trie { int end; struct Trie* nxt[ALPHA]; } Trie;
Trie* newTrie(){ Trie* t = (Trie*)calloc(1,sizeof(Trie)); return t; }
void insertTrie(Trie* r, const char* s){ for(int i=0;s[i];++i){ int c = tolower((unsigned char)s[i]) - 'a'; if(c<0||c>=ALPHA) continue; if(!r->nxt[c]) r->nxt[c] = newTrie(); r = r->nxt[c]; } r->end = 1; }

void dfsCollect(Trie* node, char* buf, int depth, char** out, int* found, int k){
    if(!node || *found>=k) return;
    if(node->end){ buf[depth]=0; out[*found] = strdup(buf); (*found)++; if(*found>=k) return; }
    for(int c=0;c<ALPHA;c++){
        if(node->nxt[c]){ buf[depth] = 'a'+c; dfsCollect(node->nxt[c], buf, depth+1, out, found, k); if(*found>=k) return; }
    }
}

int autocomplete(Trie* root, const char* prefix, char** out, int k){
    Trie* p = root;
    char clean[256]; int idx=0;
    for(int i=0; prefix[i]; ++i) if(isalpha((unsigned char)prefix[i])) clean[idx++]=tolower((unsigned char)prefix[i]);
    clean[idx]=0;
    for(int i=0;i<idx;i++){ int c = clean[i]-'a'; if(!p->nxt[c]) return 0; p = p->nxt[c]; }
    char buf[256]; for(int i=0;i<idx;i++) buf[i]=clean[i];
    int found=0;
    dfsCollect(p, buf, idx, out, &found, k);
    return found;
}

int main(){
    Trie* t = newTrie();
    const char* words[] = {"hoa","hoang","homeland","hoan","hobby","hello","hero","house","how","hope"};
    for(int i=0;i<10;i++) insertTrie(t, words[i]);
    char* out[10]; int found = autocomplete(t, "ho", out, 5);
    printf("Trie autocomplete for 'ho' (up to 5): found=%d\n", found);
    for(int i=0;i<found;i++){ printf("%s\n", out[i]); free(out[i]); }
    return 0;
}