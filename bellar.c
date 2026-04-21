#include <stdio.h>
#include <limits.h>

#define V 7
#define E 10
#define INF INT_MAX/2

struct Edge { int u, v, w; };

struct Edge edges[E] = {
    {1,2,6},
    {1,3,5},
    {1,4,5},
    {3,2,-2},   
    {4,3,-2},
    {2,5,-1},
    {3,5,1},
    {4,6,-1},
    {5,7,3},
    {6,7,3}
};

int table[V-1][V+1];

void bellmanFord(int src) {

    int dist[V+1], newDist[V+1], parent[V+1];

    for(int i=1;i<=V;i++){
        dist[i]=INF;
        parent[i]=-1;
    }
    dist[src]=0;

    for(int i=0;i<V-1;i++){

        for(int j=1;j<=V;j++)
            newDist[j]=dist[j];

        for(int j=0;j<E;j++){
            int u=edges[j].u;
            int v=edges[j].v;
            int w=edges[j].w;

            if(dist[u]!=INF && dist[u]+w < newDist[v]){
                newDist[v]=dist[u]+w;
                parent[v]=u;
            }
        }

        for(int j=1;j<=V;j++){
            dist[j]=newDist[j];
            table[i][j]=dist[j];
        }
    }

    printf("\nk\t1->1\t1->2\t1->3\t1->4\t1->5\t1->6\t1->7\n");
    for(int i=0;i<V-1;i++){
        printf("%d\t",i+1);
        for(int j=1;j<=V;j++){
            if(table[i][j]>=INF) printf("INF\t");
            else printf("%d\t",table[i][j]);
        }
        printf("\n");
    }

    printf("\nPaths:\n");
    for(int i=1;i<=V;i++){
        if(i==src) continue;

        int path[V], k=0, temp=i;
        while(temp!=-1){
            path[k++]=temp;
            temp=parent[temp];
        }

        for(int j=k-1;j>=0;j--){
            printf("%d",path[j]);
            if(j>0) printf("->");
        }
        printf(":%d\n",dist[i]);
    }
}

int main(){
    bellmanFord(1);
    return 0;
}
