#define _POSIX_C_SOURCE 200112L
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#define N 128
#define B 32
int main(void){double *a=NULL,*b=NULL,*c=NULL,*d=NULL; if(posix_memalign((void**)&a,64,N*N*sizeof(double))||posix_memalign((void**)&b,64,N*N*sizeof(double))||posix_memalign((void**)&c,64,N*N*sizeof(double))||posix_memalign((void**)&d,64,N*N*sizeof(double)))return 1;for(int i=0;i<N*N;i++){a[i]=i%13;b[i]=i%7;c[i]=d[i]=0;}for(int i=0;i<N;i++)for(int j=0;j<N;j++)for(int k=0;k<N;k++)c[i*N+j]+=a[i*N+k]*b[k*N+j];for(int ii=0;ii<N;ii+=B)for(int kk=0;kk<N;kk+=B)for(int jj=0;jj<N;jj+=B)for(int i=ii;i<ii+B;i++)for(int k=kk;k<kk+B;k++)for(int j=jj;j<jj+B;j++)d[i*N+j]+=a[i*N+k]*b[k*N+j];for(int i=0;i<N*N;i++)if(fabs(c[i]-d[i])>1e-9)return 2;free(a);free(b);free(c);free(d);puts("Aligned tiled and naive results match");return 0;}
