#include "server.h"
#include <stdlib.h>
int main(int argc,char**argv){int p=8080;if(argc>1)p=atoi(argv[1]);return run_server(p);}
