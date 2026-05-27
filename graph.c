 #include<stdio.h>
 #include<stdbool.h>

 #define N 4
 int totalSoln=0;

 void printSoln(int color[]){
    int i;
    totalSoln++;
    printf("\nsolution %d:",totalSoln);
    for(i=0; i<N; i++){
        printf("\nnode %d -> color %d", i+1, color[i]);
    }
 }

 bool isSafe(int v, bool graph[N][N],int color[], int c){
    int i; 
    for(i=0; i<N; i++){
        if(graph[v][i]&&color[i]==c){
            return false;
        }
    }
    return true;
 }

 void graphColoringUtil(bool graph[N][N], int m, int color[], int v){
    int c;
    if(v==N){
        printSoln(color);
        return;
    }for(c=1; c<=m; c++){
        if(isSafe(v,graph, color,c)){
            color[v]=c;
            graphColoringUtil(graph, m, color, v+1);
            color[v]=0;
        }
    }
 }

 void graphColoring(bool graph[N][N], int m){
    int i;
    int color[N];
    for(i=0; i<N; i++){
        color[i]=0;
    }
 graphColoringUtil(graph, m, color, 0);
 if(totalSoln==0){
    printf("No of solution exits: %d",m);
 }else{
    printf("total solution: %d",totalSoln);
 }
}


 int main(){
    bool graph[N][N]={
        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1,},
        {1, 0, 1, 0,}
    };
    int m=3;
    printf("adjacency matrix:\n");
    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            printf("%d",graph[i][j]);
        }
        printf("\n");
    }
    graphColoring(graph, m);
    return 0;
 }