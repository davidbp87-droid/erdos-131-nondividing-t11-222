#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long long rs;static unsigned rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs>>32;}
static int add_ok(int*A,int n,int x){int sums[2048];sums[0]=0;int tot=1<<n;
for(int mask=1;mask<tot;mask++){int b=__builtin_ctz(mask);sums[mask]=sums[mask^(1<<b)]+A[b];}
for(int mask=1;mask<tot;mask++)if(sums[mask]%x==0)return 0;
for(int i=0;i<n;i++){int a=A[i];for(int mask=0;mask<tot;mask++){if(mask>>i&1)continue;if((sums[mask]+x)%a==0)return 0;}}
return 1;}
static int cmp(const void*x,const void*y){return *(int*)x-*(int*)y;}
static int contains(int*A,int n,int x){for(int i=0;i<n;i++)if(A[i]==x)return 1;return 0;}
int main(int argc,char**argv){int M=atoi(argv[1]);rs=atol(argv[2]);
int bestmax=9999;
for(int restart=0;restart<100000;restart++){
int cand[512];double key[512];int nc=0;
for(int v=60;v<=M;v++){cand[nc]=v;key[nc]=v+(rnd()%1000)/1000.0*70.0;nc++;}
for(int i=0;i<nc;i++)for(int j=i+1;j<nc;j++)if(key[j]>key[i]){double tk=key[i];key[i]=key[j];key[j]=tk;int tv=cand[i];cand[i]=cand[j];cand[j]=tv;}
int A[16],n=0;
for(int i=0;i<nc&&n<11;i++)if(add_ok(A,n,cand[i]))A[n++]=cand[i];
if(n<10)continue;
// local search: swaps
for(int iter=0;iter<3000&&n<11;iter++){
 // try add any
 int added=0;
 for(int x=M;x>=40;x--){if(contains(A,n,x))continue;if(add_ok(A,n,x)){A[n++]=x;added=1;break;}}
 if(added)break;
 // remove random 1 or 2, refill greedily shuffled biased
 int rem=1+(rnd()%3==0);
 for(int k=0;k<rem&&n>0;k++){int i=rnd()%n;A[i]=A[--n];}
 // refill
 for(int i=nc-1;i>0;i--){int j=rnd()%(i+1);int t=cand[i];cand[i]=cand[j];cand[j]=t;}
 // bias: sort by v+noise desc partially via simple passes
 for(int i=0;i<nc&&n<11;i++){int x=cand[i];if(x<60)continue;if(contains(A,n,x))continue;if(add_ok(A,n,x))A[n++]=x;}
 if(n<9){/* refill more */for(int x=M;x>=40&&n<10;x--)if(!contains(A,n,x)&&add_ok(A,n,x))A[n++]=x;}
}
if(n==11){int B[16];memcpy(B,A,sizeof B);qsort(B,11,4,cmp);
printf("restart %d witness max %d:",restart,B[10]);for(int j=0;j<11;j++)printf(" %d",B[j]);printf("\n");fflush(stdout);
if(B[10]<bestmax)bestmax=B[10];if(bestmax<=210)return 0;}
if(restart%200==0){printf("restart %d bestmax %d\n",restart,bestmax);fflush(stdout);}
}
printf("bestmax %d\n",bestmax);}
