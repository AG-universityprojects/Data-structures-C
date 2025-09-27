#include "t2.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

Graph* create_graph(int num_nodes){
    Graph *new_g = (Graph*)malloc(sizeof(Graph));
    new_g->num_nodes = num_nodes;
    for(int i = 0; i < num_nodes; i++){
        for(int j = 0; j < num_nodes; j++){
            if(j == i){
                new_g->matrix_edge[i][j] = -1;
            }else{
                new_g->matrix_edge[i][j] = 0;
            }
            
        }
    }
    return new_g;
} // creates a graph with num_nodes nodes, assuming nodes are stored in alphabetical order (A, B, C..)
void add_edge(Graph *g, int from, int to, int weight){
    g->matrix_edge[from][to] = weight;
    g->matrix_edge[to][from] = weight;
} // adds an undirected weighted edge between from and to

void path(Graph *g, int visit[], int short_p[]){
    int j,smallest = INT_MAX;
    int total;
    for(int i = 0; i < g->num_nodes; i++){
        if(visit[i] != 1){
            if(short_p[i] < smallest){
                smallest = short_p[i];
                j = i;
            }
        }
    }
    visit[j] = 1;
    for(int i = 0; i < g->num_nodes; i++){
        if(g->matrix_edge[j][i] > 0){
            total = short_p[j] + g->matrix_edge[j][i];
            if(short_p[i] > total){
                short_p[i] = total;
            }
        }
    }
}

void dijkstra(Graph* g, int origin){
    int short_p[g->num_nodes];
    int visit[g->num_nodes];
    int small,j;
    for(int i = 0; i < g->num_nodes; i++){
        short_p[i] = INT_MAX;
        visit[i] = 0;
    }
    short_p[origin] = 0;
    for(int i = 0; i < g->num_nodes; i++){
        path(g, visit, short_p);
    }
    for(int k = 0; k < g->num_nodes; k++){
        small = INT_MAX;
        for(int i = 0; i < g->num_nodes; i++){
            if(visit[i] != 0){
                if(short_p[i] < small){
                    small = short_p[i];
                    j=i;
                }
            }
        }
        visit[j] = 0;
        printf("%c ",j+'A');
    }
    printf("\n");
    for(int i = 0; i < g->num_nodes; i++){
        printf("The length of the shortest path between %c and %c is %d\n", origin + 'A', i + 'A',short_p[i]);
    }
    
} // implements the dijkstra algorithm and prints the order in which the nodes are made permament, and the length of the shortest path between the origin node and all the other nodes
void delete_graph(Graph* g){
    free(g);
    g = NULL;
}