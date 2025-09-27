#include "bstdb.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

//gcc -Wall -g src/task2.c src/bstdb.c src/db/profiler.c src/db/database.c src/db/listdb.c -o task2 -lm
//.\task.exe

typedef struct Tree_Node{
    char author[40], title[40];
    int word_count, ID;
    struct Tree_Node *left, *right;
} Tree_Node;

Tree_Node* root;
int ARRAY_SIZE, Left_Nodes, Right_Nodes, collisions_1,node_depth_max,DENOMINATOR,NUMERATOR,TRAVERSED,CALLED;

int
bstdb_init ( void ) {
	ARRAY_SIZE = 120011;
	Left_Nodes = 0;
	Right_Nodes = 0;
	collisions_1 = 0;
	root = NULL;
	node_depth_max = 0;
	DENOMINATOR = 2;
	NUMERATOR = 1;
	TRAVERSED = 0;
	CALLED = 0;
	if(root != NULL)
		return 0;
	return 1;
}

void createLeaves(Tree_Node** branch,int index, char author[], char title[], int word_count, char side){
    Tree_Node* current= *branch;
    if(side=='r'){
        current->right = (Tree_Node*)malloc(sizeof(Tree_Node));
        current = current->right;
    }else{
        current->left = (Tree_Node*)malloc(sizeof(Tree_Node));
        current = current->left;
    }
    current->word_count = word_count;
	current->ID = index;
	if(author == NULL){
		strcpy(current->author,"\0");
	}else{
		strcpy(current->author,author);
	}
	strcpy(current->title,title);
    current->left = NULL;
    current->right = NULL;
}

int indexfunc(){
	double index = (((double)INT_MAX/DENOMINATOR)*NUMERATOR);
	NUMERATOR += 2;
	if(DENOMINATOR<NUMERATOR){
		NUMERATOR=1;
		DENOMINATOR*=2;
	}
	return (int)index;
    }

void node_balance(int index){

	if(index < root->ID){
			Left_Nodes++;
		}else{
			Right_Nodes++;
		}
}

int
bstdb_add ( char *name, int word_count, char *author ) {
	int index = indexfunc();
	int node_depth = 1;
	Tree_Node* current= root;
	int k=0;
    if(current == NULL){
        current = (Tree_Node*)malloc(sizeof(Tree_Node));
		if(current==NULL)
			free(current);
		if(author==NULL){
			strcpy(current->author,"\0");

		}else{
			strcpy(current->author,author);
			}
		strcpy(current->title,name);
        current->word_count = word_count;
		current->ID = index;
        current->left = NULL;
        current->right = NULL;
        root=current;
		return index;
    }else{
        while(current!=NULL){
            if(current->ID <index){
                if(current->right!=NULL){
                    current= current->right;
					node_depth++;
                }else{
                    createLeaves(&current,index,author,name,word_count,'r');
					node_balance(index);
					if(node_depth_max < node_depth)
						node_depth_max = node_depth;
                    return index;
                }
            }else if(current->ID == index){
                index = indexfunc();
				k++;
				collisions_1++;
				current = root;
				node_depth=0;
            }else {
                if(current->left!=NULL){
                    current= current->left;
					node_depth++;
                }else{
                    createLeaves(&current,index,author,name,word_count,'l');
					node_balance(index);
					if(node_depth_max < node_depth)
						node_depth_max = node_depth;
                    return index;
                }
            }
        }
    }
	return -1;
}

int
bstdb_get_word_count ( int doc_id ) {
	Tree_Node* current = root;
	CALLED++;
    while(current != NULL){
		TRAVERSED++;
        if(current->ID == doc_id)
        	return current->word_count;

        else if(current->ID > doc_id){
            current = current->left;

        }else{
            current = current->right;
        }
    }
	return -1;
}

char*
bstdb_get_name ( int doc_id ) {

	CALLED++;
	Tree_Node* current = root;
    while(current != NULL){
		TRAVERSED++;
        if(current->ID == doc_id)
        	return current->title;

        else if(current->ID > doc_id){
            current = current->left;
			
        }else{
            current = current->right;
        }
    }
	return 0;
}

void print_table(int balance, int node_imb, double mean){
	printf("Stats:\n");
	printf("| %-50s| %-5s| \n", "Description", "Data");
	for (int j = 0; j < 70; j++)
    	printf("-");
  	printf("\n");
	printf("| %-50s| %4d%%| \n", "Tree balance (50% is balanced)", balance);
	if(balance > 50)
		printf("| %-50s| %5d|\n", "The tree leans left by this many nodes", node_imb);
	else if(balance == 50)
		printf("| %-50s| %5s| \n", "BST is perfectly centered", " ");
	else
		printf("| %-50s| %5d| \n", "The tree leans right by this many nodes", node_imb);
	printf("| %-50s| %5d| \n","Total index collisions",collisions_1);
	printf("| %-50s| %5d| \n","The max node depth",node_depth_max);
	printf("| %-50s| %5.2f| \n","The mean nodes traversed to find a value",mean);

}

void
bstdb_stat ( void ) {
	int balance = Left_Nodes*100/(Right_Nodes + Left_Nodes);
	int node_imbalance = abs(Left_Nodes-Right_Nodes)/2;
	double meanTNode = (double)TRAVERSED/CALLED;
	print_table(balance, node_imbalance, meanTNode);
}
void tree_delete(Tree_Node* branch){
	if (branch!=NULL){ 
        tree_delete(branch->left);
        tree_delete(branch->right);
        free(branch);
    }
	
}

void
bstdb_quit ( void ) {

	if (root!=NULL){ 
        tree_delete(root->left);
        tree_delete(root->right);
        free(root);
		root = NULL;
    }
}
