#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

void createLeaves(Tree_Node** branch, char data, char side){
    Tree_Node* current= *branch;
    if(side=='r'){
        current->right = (Tree_Node*)malloc(sizeof(Tree_Node));
        current = current->right;
    }else{
        current->left = (Tree_Node*)malloc(sizeof(Tree_Node));
        current = current->left;
    }
    current->count = 1;
    current->info = data;
    current->left = NULL;
    current->right = NULL;
}

void tree_insert(Tree_Node** root, char data){
    Tree_Node* current= *root;
    if(current == NULL){
        current = (Tree_Node*)malloc(sizeof(Tree_Node));
        current->info = data;
        current->count = 1;
        current->left = NULL;
        current->right = NULL;
        *root=current;
    }else{
        while(current!=NULL){
            if(current->info <data){
                if(current->right!=NULL){
                    current= current->right;
                }else{
                    createLeaves(&current,data,'r');
                    break;
                }
            }else if(current->info == data){
                current->count++;
                break;
            }else {
                if(current->left!=NULL){
                    current= current->left;
                }else{
                    createLeaves(&current,data,'l');
                    break;
                }
            }
        }

    }
}

Tree_Node* create_bst (char data[]){
    Tree_Node* new_root = NULL;
    while(*data){
        tree_insert(&new_root,*data);
        data++;
    }
    return new_root;
}

Tree_Node* tree_search(Tree_Node* root, char data){
    if(root != NULL){
        while(root != NULL){
            if(root->info == data)
            return root;
            else if(root->info > data){
                root = root->left;
            }else{
                root = root->right;
            }
        }
    }
    return NULL;
}

void tree_print_sorted(Tree_Node* root){
    if(root!=NULL){
        if(root->left != NULL){
            tree_print_sorted(root->left);
        }

        for(int i = 0; i < root->count; i++)
        printf("%c, ", root->info);

        if(root->right !=NULL){
            tree_print_sorted(root->right);
        }
    }
}

void tree_delete(Tree_Node* root){
    if (root!=NULL){ 
        
        tree_delete(root->left);
        tree_delete(root->right);
        free(root);
        root=NULL;
    }
}

