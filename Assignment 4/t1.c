#include "t1.h"
#include <stdio.h>
#include <stdlib.h>

//gcc t1_test.c t1.c -o t1 
//.\t1.exe
node * create_node(int num){

    node* temporary = (node*)malloc(sizeof(node));
    temporary->info = num;
    temporary->edge_links = NULL;
    return temporary;
}

Graph* create_graph(int num_nodes){
    Graph* tempgraph = (Graph*)malloc(sizeof(Graph));//memory allocated for graph
    tempgraph->num_nodes = num_nodes;
    tempgraph->array_node = malloc(num_nodes * sizeof(node*));//memory allocated for the array
    for(int i = 0; i<num_nodes; i++){
        tempgraph->array_node[i] = create_node(i);//memory allocated for nodes
    }
    return tempgraph;
    }// creates a graph with num_nodes nodes, assuming nodes are stored in alphabetical order (A, B, C..)

void add_edge(Graph *g, int from, int to){
    node *current = g->array_node[from];
        while (current->edge_links != NULL){

            current= current->edge_links;
        }
        current->edge_links = create_node(to);
        current=current->edge_links;
} // adds a directed edge

void bfs_addqueue(Graph* g, int origin, int visited[], node** queue){
    node* temp = *queue;
    for(int i = 0; i < g->num_nodes; i++){
        if(visited[i] == origin){
            return;
        }else if(visited[i] == -1){
            visited[i] = origin;
            break;
        }
    }
    if(queue == NULL){
        *queue = create_node(origin);
    }else{
        while(temp->edge_links != NULL){
            temp = temp->edge_links;
        }
        temp->edge_links = create_node(origin);
    }
}

void bfs(Graph* g, int origin){
    node* current=g->array_node[origin];
    int visited[g->num_nodes];
    node* queue = NULL;
    node* temp = queue;
    int k = 1;
    for(int i = 0; i < g->num_nodes; i++)
        visited[i] = -1;
        visited[0] = origin;
    while( current->edge_links != NULL){
        current = current->edge_links;
        if(queue == NULL){
            queue = create_node(current->info);
            visited[k] = current->info;
            temp = queue;
        }else{
            while(temp->edge_links != NULL){
                temp=temp->edge_links;
            }
            temp->edge_links = create_node(current->info);
            visited[k] = current->info;
        }
        k++;
    }
    while(queue != NULL){// goes through queue
        current = g->array_node[queue->info]; //intialise current as the first node in queue
        temp=queue;
        queue=queue->edge_links;
        free(temp);//unqueue first node
        while( current->edge_links != NULL){//going through all vertices connected to first node in queue
        current = current->edge_links;
        bfs_addqueue(g, current->info, visited, &queue);
    }
    }
    printf("BFS:");
    for(int i = 0; i < g->num_nodes; i++){
        if(visited[i] >= 0)
        printf(" %c",visited[i]+'A');
    }
    printf("\n");
} //implements breath first search and prints the results

void dfs_rec(Graph* g, int val, int* checked){
    node* current=g->array_node[val];
    for(int i = 0; i < g->num_nodes; i++){
        if(current->info == checked[i]){
            return;
        }else if(checked[i] == -1){
            checked[i] = current->info;
            break;
        }
    }
    while(current->edge_links != NULL){
        current = current->edge_links;
        dfs_rec(g,current->info,checked);
    }
    
}

void dfs(Graph* g, int origin){
    int marks[g->num_nodes];
    node* current=g->array_node[origin];
    for(int i = 0; i < g->num_nodes; i++)
        marks[i] = -1;
        marks[0] = origin;

    while(current->edge_links != NULL){
        current = current->edge_links;
        dfs_rec(g,current->info,marks);
    }
    printf("BFS:");
    for(int i = 0; i < g->num_nodes; i++){
        if(marks[i] >= 0)
        printf(" %c",marks[i]+'A');
    }
    printf("\n");
    


} //implements depth first search and prints the results

void delete_graph(Graph* g){
    node* temp, *prev;
    for(int i = 0; i<g->num_nodes; i++){
        temp = g->array_node[i];
        while(temp->edge_links != NULL){
            prev = temp;
            temp=temp->edge_links;
            free(prev);//freeing memory allocated for nodes
        }
        free(temp);
    }
    free(g->array_node);
    free(g);
    g = NULL;
} // delete the graph and all its data structures.