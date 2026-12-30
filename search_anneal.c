#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
int n,r,N;
int col[64][64];
int sets[2500000][12]; int nsets;
int triIdx[64][64][64];
int *triSets[20000]; int triSetCnt[20000];
short *cnt; // nsets*r
long bad;
int main(int argc,char**argv){
 n=atoi(argv[1]);r=atoi(argv[2]);N=atoi(argv[3]); long iters=atol(argv[4]); unsigned seed=atoi(argv[5]);
 srand(seed);
 // enumerate sets
 int idx[12]; for(int i=0;i<n;i++)idx[i]=i;
 while(1){ memcpy(sets[nsets],idx,sizeof(int)*n); nsets++;
  int i; for(i=n-1;i>=0;i--){ if(idx[i]<N-n+i){idx[i]++; for(int j=i+1;j<n;j++)idx[j]=idx[j-1]+1; break;} }
  if(i<0)break; }
 // triples
 int ntri=0;
 for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++) triIdx[a][b][c]=ntri++;
 for(int t=0;t<ntri;t++){triSets[t]=malloc(sizeof(int)*500000);}
 // for each set, its triples: append set index
 for(int s=0;s<nsets;s++){
   for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=j+1;k<n;k++){
     int t=triIdx[sets[s][i]][sets[s][j]][sets[s][k]];
     triSets[t][triSetCnt[t]++]=s;
   }
 }
 cnt=calloc((size_t)nsets*r,sizeof(short));
 for(int a=0;a<N;a++)for(int b=a+1;b<N;b++) col[a][b]=col[b][a]=rand()%r;
 // init counts
 for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++){
   if(col[a][b]==col[a][c]&&col[a][b]==col[b][c]){
     int t=triIdx[a][b][c],cc=col[a][b];
     for(int q=0;q<triSetCnt[t];q++) cnt[(size_t)triSets[t][q]*r+cc]++;
   }
 }
 bad=0; for(long i=0;i<(long)nsets*r;i++) if(cnt[i]==0)bad++;
 long best=bad; int bestcol[64][64]; memcpy(bestcol,col,sizeof(col));
 printf("nsets=%d ntri=%d bad0=%ld\n",nsets,ntri,bad); fflush(stdout);
 double T0=atof(argv[6]),T1=atof(argv[7]);
 for(long it=0;it<iters;it++){
   double T=T0*pow(T1/T0,(double)it/iters);
   int a=rand()%N,b=rand()%N; if(a==b)continue; if(a>b){int t=a;a=b;b=t;}
   int old=col[a][b]; int nw=rand()%(r-1); if(nw>=old)nw++;
   // delta: triangles a,b,w
   long delta=0;
   // first pass compute delta using cnt (careful multiple triangles affect same set: apply sequentially and track)
   // We'll apply tentatively: for each w, destroy/create, updating cnt and bad; record to revert if reject.
   long badBefore=bad;
   for(int w=0;w<N;w++){ if(w==a||w==b)continue;
     int x=a,y=b,z=w; // sort
     int v[3]={a,b,w}; for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(v[i]>v[j]){int t=v[i];v[i]=v[j];v[j]=t;}
     int t=triIdx[v[0]][v[1]][v[2]];
     if(col[a][w]==old&&col[b][w]==old){
       for(int q=0;q<triSetCnt[t];q++){ size_t id=(size_t)triSets[t][q]*r+old; if(cnt[id]==1)bad++; cnt[id]--; }
     }
     if(col[a][w]==nw&&col[b][w]==nw){
       for(int q=0;q<triSetCnt[t];q++){ size_t id=(size_t)triSets[t][q]*r+nw; if(cnt[id]==0)bad--; cnt[id]++; }
     }
   }
   delta=bad-badBefore;
   if(delta<=0 || (double)rand()/RAND_MAX < exp(-delta/T)){
     col[a][b]=col[b][a]=nw;
     if(bad<best){best=bad;memcpy(bestcol,col,sizeof(col));printf("it=%ld bad=%ld T=%.3f\n",it,bad,T);fflush(stdout); if(bad==0)break;}
   } else {
     // revert cnt updates (inverse)
     for(int w=0;w<N;w++){ if(w==a||w==b)continue;
       int v[3]={a,b,w}; for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(v[i]>v[j]){int t=v[i];v[i]=v[j];v[j]=t;}
       int t=triIdx[v[0]][v[1]][v[2]];
       if(col[a][w]==old&&col[b][w]==old){
         for(int q=0;q<triSetCnt[t];q++){ size_t id=(size_t)triSets[t][q]*r+old; cnt[id]++; if(cnt[id]==1)bad--; }
       }
       if(col[a][w]==nw&&col[b][w]==nw){
         for(int q=0;q<triSetCnt[t];q++){ size_t id=(size_t)triSets[t][q]*r+nw; cnt[id]--; if(cnt[id]==0)bad++; }
       }
     }
   }
   if(it%200000==0&&it>0){printf("it=%ld bad=%ld best=%ld T=%.3f\n",it,bad,best,T);fflush(stdout);}
 }
 printf("BEST bad=%ld\n",best);
 for(int a=0;a<N;a++){for(int b=a+1;b<N;b++)printf("%d",bestcol[a][b]);}
 printf("\n");
 return 0;
}
