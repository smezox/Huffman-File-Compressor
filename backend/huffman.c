#include "huffman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define N 256
#define MAXN 512
#define MAX_CODE 256
#define MAX_NAME 255

typedef struct { uint64_t f; int s,l,r; } Node;
typedef struct { int a[MAXN],n; Node *v; } Heap;
static char err[256];

const char*huff_error(void){return err[0]?err:"unknown error";}
static void E(const char*s){snprintf(err,sizeof err,"%s",s);}
static int less(Node*a,Node*b){return a->f!=b->f?a->f<b->f:a->s<b->s;}
static void sw(int*a,int*b){int t=*a;*a=*b;*b=t;}
static void push(Heap*h,int x){int i=h->n++;h->a[i]=x;while(i){int p=(i-1)/2;if(!less(&h->v[h->a[i]],&h->v[h->a[p]]))break;sw(&h->a[i],&h->a[p]);i=p;}}
static int pop(Heap*h){int x=h->a[0];h->n--;if(h->n){h->a[0]=h->a[h->n];for(int i=0;;){int l=i*2+1,r=l+1,m=i;if(l<h->n&&less(&h->v[h->a[l]],&h->v[h->a[m]]))m=l;if(r<h->n&&less(&h->v[h->a[r]],&h->v[h->a[m]]))m=r;if(m==i)break;sw(&h->a[i],&h->a[m]);i=m;}}return x;}
static int tree(uint64_t*f,Node*v){Heap h={{0},0,v};int n=0;for(int i=0;i<N;i++)if(f[i]){v[n]=(Node){f[i],i,-1,-1};push(&h,n++);}if(!h.n)return -1;while(h.n>1){int a=pop(&h),b=pop(&h);v[n]=(Node){v[a].f+v[b].f,-1,a,b};push(&h,n++);}return pop(&h);}
static void codes(Node*v,int x,char c[N][N],char*p,int d){if(v[x].s>=0){if(!d)p[d++]='0';p[d]=0;strcpy(c[v[x].s],p);return;}p[d]='0';codes(v,v[x].l,c,p,d+1);p[d]='1';codes(v,v[x].r,c,p,d+1);}
static int u64w(FILE*f,uint64_t x){unsigned char b[8];for(int i=0;i<8;i++)b[i]=(unsigned char)(x>>(8*i));return fwrite(b,1,8,f)==8;}
static int u64r(FILE*f,uint64_t*x){unsigned char b[8];if(fread(b,1,8,f)!=8)return 0;*x=0;for(int i=0;i<8;i++)*x|=(uint64_t)b[i]<<(8*i);return 1;}

static const char *sym(int s, char *out, size_t cap){
    if(s==32) snprintf(out,cap,"SPACE");
    else if(s==9) snprintf(out,cap,"TAB");
    else if(s==10) snprintf(out,cap,"\\n");
    else if(s==13) snprintf(out,cap,"\\r");
    else if(s>=33 && s<=126){out[0]=(char)s;out[1]=0;}
    else snprintf(out,cap,"0x%02X",(unsigned)s);
    return out;
}

/* Tiny growable string builder used only for the educational process JSON. */
typedef struct { char *p; size_t n, cap; } Str;
static int grow(Str *s,size_t add){
    if(s->n+add+1<=s->cap)return 1;
    size_t c=s->cap?s->cap:4096;while(c<s->n+add+1)c*=2;
    char *p=(char*)realloc(s->p,c);if(!p)return 0;s->p=p;s->cap=c;return 1;
}
static int app(Str*s,const char*fmt,...){
    va_list ap,aq;va_start(ap,fmt);va_copy(aq,ap);int k=vsnprintf(NULL,0,fmt,aq);va_end(aq);
    if(k<0){va_end(ap);return 0;}if(!grow(s,(size_t)k)){va_end(ap);return 0;}vsnprintf(s->p+s->n,(size_t)k+1,fmt,ap);va_end(ap);s->n+=(size_t)k;return 1;
}
static void json_str(Str*s,const char*x){
    app(s,"\"");for(;*x;x++){unsigned char c=(unsigned char)*x;if(c=='"'||c=='\\')app(s,"\\%c",c);else if(c=='\n')app(s,"\\n");else if(c=='\r')app(s,"\\r");else if(c=='\t')app(s,"\\t");else if(c<32)app(s," ");else app(s,"%c",c);}app(s,"\"");
}

char *huff_build_process_json(const char *infile){
    FILE *in=fopen(infile,"rb");
    uint64_t f[N]={0},orig=0;
    Node v[MAXN]; char c[N][N]={{0}},p[N]; int root,distinct=0;
    if(!in)return NULL;
    int ch;while((ch=fgetc(in))!=EOF){f[(unsigned char)ch]++;orig++;}
    int read_ok = !ferror(in);
    fclose(in);
    if(!read_ok)return NULL;
    root=tree(f,v);if(root>=0)codes(v,root,c,p,0);
    for(int i=0;i<N;i++)if(f[i])distinct++;

    Str s={0};
    if(!app(&s,"{\"originalSize\":%llu,\"distinctSymbols\":%d,\"frequency\":[",(unsigned long long)orig,distinct))goto fail;
    int first=1;
    for(int i=0;i<N;i++)if(f[i]){
        char label[32];sym(i,label,sizeof label);if(!first)app(&s,",");first=0;
        app(&s,"{\"byte\":%d,\"symbol\":",i);json_str(&s,label);app(&s,",\"frequency\":%llu,\"code\":",(unsigned long long)f[i]);json_str(&s,c[i]);app(&s,"}");
    }
    uint64_t encodedBits=0;
    for(int i=0;i<N;i++)if(f[i] && c[i][0]) encodedBits += f[i]*(uint64_t)strlen(c[i]);
    if(!app(&s,"],\"encodedBits\":%llu,\"merges\":[",(unsigned long long)encodedBits))goto fail;
    /* Re-run the heap construction so we can record the exact greedy merge sequence. */
    Heap h={{0},0,v};int n=0,step=0;
    for(int i=0;i<N;i++)if(f[i]){v[n]=(Node){f[i],i,-1,-1};push(&h,n++);}
    first=1;
    while(h.n>1){int a=pop(&h),b=pop(&h);v[n]=(Node){v[a].f+v[b].f,-1,a,b};
        char A[32],B[32];
        if(v[a].s>=0)sym(v[a].s,A,sizeof A);else snprintf(A,sizeof A,"Node %d",a);
        if(v[b].s>=0)sym(v[b].s,B,sizeof B);else snprintf(B,sizeof B,"Node %d",b);
        if(!first)app(&s,",");
        first=0;
        app(&s,"{\"step\":%d,\"left\":",++step);json_str(&s,A);app(&s,",\"leftFreq\":%llu,\"right\":",(unsigned long long)v[a].f);json_str(&s,B);app(&s,",\"rightFreq\":%llu,\"sum\":%llu}",(unsigned long long)v[b].f,(unsigned long long)v[n].f);
        push(&h,n++);
    }
    if(!app(&s,"],\"tree\":["))goto fail;
    if(root>=0){
        for(int i=0;i<n;i++){
            if(i)app(&s,",");
            if(v[i].s>=0){char label[32];sym(v[i].s,label,sizeof label);app(&s,"{\"id\":%d,\"freq\":%llu,\"leaf\":true,\"symbol\":",i,(unsigned long long)v[i].f);json_str(&s,label);app(&s,",\"byte\":%d,\"code\":",v[i].s);json_str(&s,c[v[i].s]);app(&s,"}");}
            else app(&s,"{\"id\":%d,\"freq\":%llu,\"leaf\":false,\"left\":%d,\"right\":%d}",i,(unsigned long long)v[i].f,v[i].l,v[i].r);
        }
    }
    if(!app(&s,"],\"encodedPreview\":") )goto fail;
    /* Show the first 256 encoded bits exactly as produced by the codes. */
    FILE *pin=fopen(infile,"rb"); size_t preview=0; int commaDummy=0;
    app(&s,"\"");
    if(pin){ while(preview<256 && (ch=fgetc(pin))!=EOF){ const char*q=c[(unsigned char)ch]; for(int k=0;q[k] && preview<256;k++,preview++) app(&s,"%c",q[k]); } fclose(pin); }
    app(&s,"\""); (void)commaDummy;
    if(!app(&s,"}") )goto fail;
    return s.p;
fail: free(s.p); return NULL;
}
void huff_free_process_json(char *p){free(p);}

int huff_compress(const char* infile, const char* outf, const char* orig_name, HStats* st) {
    FILE *in = fopen(infile, "rb"), *out;
    uint64_t f[N] = {0}, orig = 0;
    Node v[MAXN];
    char c[N][N] = {{0}}, p[N];
    int root;
    err[0] = 0;
    if (!in) { E("cannot open input"); return 1; }

    int ch;
    while ((ch = fgetc(in)) != EOF) { f[(unsigned char)ch]++; orig++; }
    if (ferror(in)) { E("read error"); fclose(in); return 2; }
    root = tree(f, v);

    out = fopen(outf, "wb");
    if (!out) { E("cannot create output"); fclose(in); return 3; }

    if (fwrite("HUF2", 1, 4, out) != 4 || !u64w(out, orig)) {
        E("header write error"); goto bad;
    }
    unsigned short nameLen = (unsigned short)(orig_name ? strlen(orig_name) : 0);
    if (nameLen > MAX_NAME) nameLen = MAX_NAME;
    unsigned char nb[2] = {(unsigned char)(nameLen & 255), (unsigned char)(nameLen >> 8)};
    if (fwrite(nb, 1, 2, out) != 2 || (nameLen && fwrite(orig_name, 1, nameLen, out) != nameLen)) {
        E("filename header error"); goto bad;
    }
    for (int i = 0; i < N; i++) {
        if (!u64w(out, f[i])) { E("frequency write error"); goto bad; }
    }
    if (root >= 0) codes(v, root, c, p, 0);

    rewind(in);
    unsigned char ob = 0;
    int bits = 0;
    while ((ch = fgetc(in)) != EOF) {
        char *q = c[(unsigned char)ch];
        for (int k = 0; q[k]; k++) {
            ob = (unsigned char)((ob << 1) | (q[k] == '1'));
            if (++bits == 8) {
                if (fputc(ob, out) == EOF) { E("data write error"); goto bad; }
                ob = 0; bits = 0;
            }
        }
    }
    if (bits) {
        ob = (unsigned char)(ob << (8 - bits));
        if (fputc(ob, out) == EOF) { E("final write error"); goto bad; }
    }
    fclose(in); fclose(out);

    FILE *s = fopen(outf, "rb");
    if (!s) { E("cannot inspect output"); return 5; }
    fseek(s, 0, SEEK_END);
    uint64_t sz = (uint64_t)ftell(s);
    fclose(s);
    if (st) {
        st->original_size = orig;
        st->compressed_size = sz;
        st->ratio = orig ? 100.0 * sz / orig : 0;
        st->saved = orig ? 100.0 * (orig > sz ? orig - sz : 0) / orig : 0;
    }
    return 0;

bad:
    fclose(in); fclose(out); remove(outf); return 4;
}

int huff_original_filename(const char *infile, char *out, size_t cap) {
    if (!out || cap == 0) return 0;
    out[0] = 0;
    FILE *in = fopen(infile, "rb");
    if (!in) return 0;
    char magic[4]; uint64_t orig;
    if (fread(magic, 1, 4, in) != 4 || !u64r(in, &orig)) { fclose(in); return 0; }
    (void)orig;
    if (memcmp(magic, "HUF2", 4) == 0) {
        unsigned char b[2];
        if (fread(b, 1, 2, in) != 2) { fclose(in); return 0; }
        unsigned n = (unsigned)b[0] | ((unsigned)b[1] << 8);
        unsigned want = n;
        if (want >= cap) want = (unsigned)cap - 1;
        if (want && fread(out, 1, want, in) != want) { fclose(in); return 0; }
        out[want] = 0;
        fclose(in); return 1;
    }
    fclose(in);
    snprintf(out, cap, "restored.bin");
    return 1;
}

int huff_decompress(const char* infile, const char* outf, HStats* st) {
    FILE *in = fopen(infile, "rb"), *out;
    uint64_t f[N], orig = 0, sz = 0, done = 0;
    Node v[MAXN];
    int root, current, ch;
    if (!in) { E("cannot open compressed file"); return 1; }

    char magic[4];
    if (fread(magic, 1, 4, in) != 4 ||
        (memcmp(magic, "HUF1", 4) != 0 && memcmp(magic, "HUF2", 4) != 0)) {
        E("invalid HUF file"); fclose(in); return 2;
    }
    if (!u64r(in, &orig)) { E("corrupt header"); fclose(in); return 3; }
    if (memcmp(magic, "HUF2", 4) == 0) {
        unsigned char b[2];
        if (fread(b, 1, 2, in) != 2) { E("corrupt filename header"); fclose(in); return 3; }
        unsigned n = (unsigned)b[0] | ((unsigned)b[1] << 8);
        for (unsigned i = 0; i < n; i++) {
            if (fgetc(in) == EOF) { E("corrupt filename header"); fclose(in); return 3; }
        }
    }
    for (int i = 0; i < N; i++) {
        if (!u64r(in, &f[i])) { E("corrupt frequency table"); fclose(in); return 4; }
    }

    root = tree(f, v);
    out = fopen(outf, "wb");
    if (!out) { E("cannot create output"); fclose(in); return 5; }
    if (orig && root < 0) { E("invalid tree"); goto bad; }

    if (orig && v[root].s >= 0) {
        for (done = 0; done < orig; done++) {
            if (fputc(v[root].s, out) == EOF) { E("output write error"); goto bad; }
        }
    } else if (orig) {
        current = root;
        while (done < orig && (ch = fgetc(in)) != EOF) {
            for (int b = 7; b >= 0 && done < orig; b--) {
                current = ((unsigned char)ch >> b) & 1 ? v[current].r : v[current].l;
                if (current < 0) { E("corrupt bitstream"); goto bad; }
                if (v[current].s >= 0) {
                    if (fputc(v[current].s, out) == EOF) { E("output write error"); goto bad; }
                    done++; current = root;
                }
            }
        }
        if (done != orig) { E("truncated compressed data"); goto bad; }
    }

    fseek(in, 0, SEEK_END); sz = (uint64_t)ftell(in);
    fclose(in); fclose(out);
    if (st) {
        st->original_size = orig;
        st->compressed_size = sz;
        st->ratio = orig ? 100.0 * sz / orig : 0;
        st->saved = orig ? 100.0 * (orig > sz ? orig - sz : 0) / orig : 0;
    }
    return 0;

bad:
    fclose(in); fclose(out); remove(outf); return 6;
}
