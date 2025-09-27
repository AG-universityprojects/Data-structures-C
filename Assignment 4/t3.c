#include "t3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> //for strcpy and strcmp
#include <stdbool.h> //used by parser
#include <limits.h>
//gcc t3_test.c t3.c -o t3
//.\t3.exe vertices.csv edges.csv
int const MAX_STRING_SIZE = 20;

typedef struct node{
    int StopId;
    char name[20];
    double Latitude,Longitude;
    int prev;
}node;


typedef struct Graph{
    int num_nodes;
    int **matrix_edge;
    node *array_nodes;
    int edges;
} Graph;

//GLOBAL VARIABLES
Graph* g = NULL;

Graph* create_graph(){
    Graph *new_g= (Graph*)malloc(sizeof(Graph));
    new_g->array_nodes = (node*)malloc(sizeof(node));
    new_g->matrix_edge = NULL;
    new_g->num_nodes = -1;
    return new_g;
}

void initialise_graph(int num_nodes){
    g->num_nodes = num_nodes;
    g->matrix_edge = (int**)calloc(g->num_nodes, sizeof(int*));
    for(int i = 0; i < num_nodes; i++){
        g->matrix_edge[i] = calloc(g->num_nodes, sizeof(int));
    }
    for(int i = 0; i < num_nodes; i++){ 
        for(int j = 0; j < num_nodes; j++){

            if(j == i){
                g->matrix_edge[i][j] = -1;
            }else{
                g->matrix_edge[i][j] = 0;
            }
            
        }
    }
}

int next_field(FILE *help, char *field_str, int max_len) {
    
    memset(field_str, '\0', max_len);//fills string to end val
    char x;
    bool quotes = 0;
    int i = 0;
    x=fgetc(help);
    while((EOF!=x)&&('\n'!=x)){
        if((x==',')&&(!quotes)){
            return 0;
        }else if(x == '"'){
            quotes=!quotes;
        }else{
        
            field_str[i] = x;
            i++;
        }
        x=fgetc(help);
    }
    return 1;
}

int load_vertices ( char *fname ){
    FILE *f;
	char buf[MAX_STRING_SIZE];
	int iter=0;

	// boiler plate code to ensure we can open the file
	f = fopen(fname, "r");
	if (!f) { 
		printf("Unable to open %s\n", fname);
		return 0; 
	}
	// read until the end of the file
    g = create_graph();
	char c = fgetc(f);
	while (c != '\n')
		c = fgetc(f);
	while ( !feof(f) ) {
		for(int i=0;i<4;i++){
            
		    next_field(f, buf, MAX_STRING_SIZE);
		    switch(i){ //switches case according to what info was read and stores it
			    case 0: g->array_nodes = realloc(g->array_nodes, (iter+1)*sizeof(node));g->array_nodes[iter].StopId = atoi(buf); break;
			    case 1: strcpy(g->array_nodes[iter].name, buf); break;
			    case 2: g->array_nodes[iter].Latitude = atof(buf); break;
                case 3: g->array_nodes[iter].Longitude = atof(buf); break;
		    }
		}
        iter++;
	}
    initialise_graph(iter);
	// always remember to close your file stream
	fclose(f);

	return 1;
} //loads the vertices from the CSV file of name fname

int search(int stopID){
    for(int i = 0; i < g->num_nodes; i++ ){
        if(stopID == g->array_nodes[i].StopId){
            return i;
        }
    }
    return 0;
}

int unsearch(int index){
    
    return g->array_nodes[index].StopId;
}

int load_edges ( char *fname ){
    FILE *f;
	char buf[MAX_STRING_SIZE];
	int iter=0;

	// boiler plate code to ensure we can open the file
	f = fopen(fname, "r");
	if (!f) { 
		printf("Unable to open %s\n", fname);
		return 0; 
	}
	// read until the end of the file
    int one, two, weight;
	char c = fgetc(f);
	while (c != '\n')
		c = fgetc(f);
	while ( !feof(f) ) {
		for(int i=0;i<3;i++){
            
		    next_field(f, buf, MAX_STRING_SIZE);
		    switch(i){ //switches case according to what info was read and stores it
			    case 0: one = atoi(buf); one = search(one); break;
			    case 1: two = atoi(buf); two = search(two); break;
			    case 2: weight = atoi(buf); break;
		    }
		}
        g->matrix_edge[one][two] = weight;
        g->matrix_edge[two][one] = weight;
        iter++;
	}
    g->edges = iter;
	// always remember to close your file stream
	fclose(f);

	return 1;
} //loads the edges from the CSV file of name fname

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
                g->array_nodes[i].prev = j;
            }
        }
    }
}

void printpath(int path[],int num){
    int l;
    for(int i = num-1; i >= 0; i--){
        l = path[i];
        printf("%4d %-19s %f %f\n", g->array_nodes[l].StopId, g->array_nodes[l].name, g->array_nodes[l].Latitude, g->array_nodes[l].Longitude);
    }
}

void shortest_path(int startNode, int endNode){
    int invert_path[g->num_nodes],short_p[g->num_nodes];
    int visit[g->num_nodes];
    int small,j,k = 1, prev_ind = search(endNode);
    for(int i = 0; i < g->num_nodes; i++){
        short_p[i] = INT_MAX;
        visit[i] = 0;
    }
    short_p[search(startNode)] = 0;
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

    }
    memset(invert_path,-1,g->num_nodes);
    invert_path[0] = prev_ind;
    while(startNode != unsearch(prev_ind)){
        prev_ind = g->array_nodes[prev_ind].prev;
        invert_path[k] = prev_ind;
        k++;
    }
    printf("Loaded %d vertices\n", g->num_nodes);
    printf("Loaded %d edges\n", g->edges);
    printpath(invert_path,k);
    }// prints the shortest path between startNode and endNode, if there is any
void free_memory ( void ){
    
    for(int i = 0; i < g->num_nodes; i++){
        free(g->matrix_edge[i]);
    }
    free(g->matrix_edge);
    free(g->array_nodes);
    free(g);
    g = NULL;
} // frees any memory that was used