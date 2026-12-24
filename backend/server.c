#include "server.h"
#include "huffman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#ifdef _WIN32
#include <winsock2.h>
#include <direct.h>
typedef SOCKET sock_t;
#define CLOSE closesocket
#else
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/stat.h>
typedef int sock_t;
#define CLOSE close
#endif
#define MAXBODY (32*1024*1024)
static int sendall(sock_t s,const void*b,size_t n){const char*p=(const char*)b;while(n){int k=(int)(n>65536?65536:n);int r=send(s,p,k,0);if(r<=0)return 0;p+=r;n-=r;}return 1;}
static void resp(sock_t s,int code,const char*type,const void*b,size_t n,const char*extra){char h[1024];int k=snprintf(h,sizeof h,"HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %zu\r\nAccess-Control-Allow-Origin: *\r\nAccess-Control-Allow-Headers: X-Filename, Content-Type\r\nAccess-Control-Allow-Methods: GET,POST,OPTIONS\r\nConnection: close\r\n%s\r\n",code,code==200?"OK":code==204?"No Content":"Error",type,n,extra?extra:"");sendall(s,h,(size_t)k);if(n)sendall(s,b,n);}
static void json(sock_t s,int code,const char*j){resp(s,code,"application/json; charset=utf-8",j,strlen(j),NULL);}
static const char*header(const char*h,const char*name){static char v[512];size_t n=strlen(name);for(const char*p=h;*p;){const char*e=strstr(p,"\r\n");size_t z=e?(size_t)(e-p):strlen(p);if(z>n+1){size_t i=0;while(i<n&&tolower((unsigned char)p[i])==tolower((unsigned char)name[i]))i++;if(i==n&&p[n]==':'){size_t a=n+1;while(a<z&&(p[a]==' '||p[a]=='\t'))a++;size_t m=z-a;if(m>=sizeof v)m=sizeof v-1;memcpy(v,p+a,m);v[m]=0;return v;}}if(!e)break;p=e+2;}return NULL;}
static void safe(const char*x,char*out,size_t cap,const char*def){size_t j=0;if(!x)x=def;for(;*x&&j+1<cap;x++){unsigned char c=(unsigned char)*x;if(isalnum(c)||c=='.'||c=='_'||c=='-')out[j++]=(char)c;}out[j]=0;if(!out[0])snprintf(out,cap,"%s",def);}
static void frontend(sock_t s,const char*name){char path[512];snprintf(path,sizeof path,"frontend/%s",name);FILE*f=fopen(path,"rb");if(!f){json(s,404,"{\"ok\":false,\"error\":\"frontend file missing\"}");return;}fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);unsigned char*b=(unsigned char*)malloc(n?n:1);if(n&&fread(b,1,(size_t)n,f)!=(size_t)n){fclose(f);free(b);json(s,500,"{\"ok\":false,\"error\":\"read error\"}");return;}fclose(f);const char*t=!strcmp(name,"index.html")?"text/html; charset=utf-8":!strcmp(name,"style.css")?"text/css":"application/javascript; charset=utf-8";resp(s,200,t,b,(size_t)n,NULL);free(b);}
static void download(sock_t s,const char*file){char n[256],p[512],h[1024];safe(file,n,sizeof n,"output.bin");snprintf(p,sizeof p,"data/%s",n);FILE*f=fopen(p,"rb");if(!f){json(s,404,"{\"ok\":false,\"error\":\"output not found\"}");return;}fseek(f,0,SEEK_END);long z=ftell(f);rewind(f);unsigned char*b=(unsigned char*)malloc(z?z:1);if(z)fread(b,1,(size_t)z,f);fclose(f);snprintf(h,sizeof h,"Content-Disposition: attachment; filename=\"%s\"\r\n",n);resp(s,200,"application/octet-stream",b,(size_t)z,h);free(b);}
static char *operation_json(int is_compress,HStats *st,const char*download_name,char*process){size_t cap=(process?strlen(process):0)+2048;char*j=(char*)malloc(cap);if(!j)return NULL;if(is_compress)snprintf(j,cap,"{\"ok\":true,\"originalSize\":%llu,\"compressedSize\":%llu,\"ratio\":%.2f,\"saved\":%.2f,\"download\":\"/api/download?file=%s\",\"process\":%s}",(unsigned long long)st->original_size,(unsigned long long)st->compressed_size,st->ratio,st->saved,download_name,process?process:"null");else snprintf(j,cap,"{\"ok\":true,\"originalSize\":%llu,\"compressedSize\":%llu,\"download\":\"/api/download?file=%s\"}",(unsigned long long)st->original_size,(unsigned long long)st->compressed_size,download_name);return j;}
static void client(sock_t s){unsigned char*buf=(unsigned char*)malloc(MAXBODY+8192);if(!buf)return;size_t used=0,head=0,cl=0;char*sep;while(used<8192){int n=recv(s,(char*)buf+used,8192-(int)used,0);if(n<=0){free(buf);return;}used+=(size_t)n;if((sep=strstr((char*)buf,"\r\n\r\n"))){head=(size_t)(sep-(char*)buf)+4;break;}}if(!head){free(buf);return;}char*line=strstr((char*)buf,"\r\n");if(!line){free(buf);return;}*line=0;char*sp=strchr((char*)buf,' ');if(!sp){free(buf);return;}*sp=0;char*method=(char*)buf;char*target=sp+1;sp=strchr(target,' ');if(!sp){free(buf);return;}*sp=0;char*headers=line+2;const char*c=header(headers,"Content-Length");if(c)cl=strtoull(c,NULL,10);if(cl>MAXBODY){json(s,413,"{\"ok\":false,\"error\":\"file too large\"}");free(buf);return;}while(used<head+cl){int want=(int)((head+cl-used)>65536?65536:(head+cl-used));int n=recv(s,(char*)buf+used,want,0);if(n<=0){free(buf);return;}used+=(size_t)n;}unsigned char*body=buf+head;
if(!strcmp(method,"OPTIONS")){resp(s,204,"text/plain",NULL,0,NULL);free(buf);return;}
if(!strcmp(method,"GET")){if(!strcmp(target,"/")||!strcmp(target,"/index.html"))frontend(s,"index.html");else if(!strcmp(target,"/style.css"))frontend(s,"style.css");else if(!strcmp(target,"/app.js"))frontend(s,"app.js");else if(!strncmp(target,"/api/download?file=",19))download(s,target+19);else if(!strcmp(target,"/api/health"))json(s,200,"{\"ok\":true,\"service\":\"huffman\"}");else json(s,404,"{\"ok\":false,\"error\":\"route not found\"}");free(buf);return;}
if(!strcmp(method,"POST")&&(!strcmp(target,"/api/compress")||!strcmp(target,"/api/decompress"))){int is_compress=!strcmp(target,"/api/compress");char fn[256],in[512],out[1024],jname[256],base[512];safe(header(headers,"X-Filename"),fn,sizeof fn,is_compress?"input.bin":"input.huf");unsigned id=(unsigned)time(NULL);snprintf(in,sizeof in,"data/in_%u_%s",id,fn);FILE*f=fopen(in,"wb");if(!f||fwrite(body,1,cl,f)!=cl){if(f)fclose(f);free(buf);json(s,500,"{\"ok\":false,\"error\":\"cannot save upload\"}");return;}fclose(f);
char *process=NULL;
if(is_compress){snprintf(out,sizeof out,"data/compressed_%u.huf",id);process=huff_build_process_json(in);}else{char original[256];if(!huff_original_filename(in,original,sizeof original))snprintf(original,sizeof original,"restored.bin");safe(original,jname,sizeof jname,"restored.bin");snprintf(base,sizeof base,"decompressed_%u_%s",id,jname);snprintf(out,sizeof out,"data/%s",base);}
HStats st;int rc=is_compress?huff_compress(in,out,fn,&st):huff_decompress(in,out,&st);remove(in);if(rc){char j[1024];snprintf(j,sizeof j,"{\"ok\":false,\"error\":\"%s\"}",huff_error());free(process);free(buf);json(s,400,j);return;}char*bn=strrchr(out,'/');bn=bn?bn+1:out;if(is_compress&&(!process)){process=(char*)malloc(128);if(process)strcpy(process,"{\"originalSize\":0,\"distinctSymbols\":0,\"frequency\":[],\"encodedBits\":0,\"merges\":[],\"tree\":[],\"encodedPreview\":\"\"}");}char*reply=operation_json(is_compress,&st,bn,process);free(process);if(!reply){free(buf);json(s,500,"{\"ok\":false,\"error\":\"response allocation failed\"}");return;}json(s,200,reply);free(reply);free(buf);return;}
json(s,404,"{\"ok\":false,\"error\":\"route not found\"}");free(buf);}
int run_server(int port){
#ifdef _WIN32
WSADATA w;if(WSAStartup(MAKEWORD(2,2),&w))return 1;_mkdir("data");
#else
mkdir("data",0755);
#endif
sock_t s=socket(AF_INET,SOCK_STREAM,0);if(s==(sock_t)-1)return 1;struct sockaddr_in a;memset(&a,0,sizeof a);a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_ANY);a.sin_port=htons((unsigned short)port);int yes=1;setsockopt(s,SOL_SOCKET,SO_REUSEADDR,(char*)&yes,sizeof yes);if(bind(s,(struct sockaddr*)&a,sizeof a)<0||listen(s,16)<0){printf("Could not start server on port %d\n",port);return 1;}printf("Huffman backend running at http://localhost:%d\n",port);fflush(stdout);for(;;){sock_t c=accept(s,0,0);if(c!=(sock_t)-1){client(c);CLOSE(c);}}return 0;}
