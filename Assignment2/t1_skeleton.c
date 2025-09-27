#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "t1.h"


//Fills the array with ascending, consecutive numbers, starting from 0.
void fill_ascending(int *array, int size)
{
    int max,index_max;
    srand(time(NULL));
    for(int i =0; i<size; i++){
        array[i] = rand();
    }

    for(int i=0; i<size; i++){
        max = array[0];
        index_max = 0;
        for(int j=0; j<size-i; j++){
            
            if(max < array[j]){
                
                max = array[j];
                index_max = j;
            }
            if(j == size-i-1){

                array[index_max] = array[j];
                array[j] = max;
            }
        }
    }
    
}
//Fills the array with descending numbers, starting from size-1
void fill_descending(int *array, int size)
{   
    int max,index_max;
    srand(time(NULL));
    for(int i =0; i<size; i++){
        array[i] = rand();
    }
     
    for(int i=0; i<size; i++){
        max = array[0];
        index_max = 0;
        for(int j=0; j<size-i; j++){
            
            if(max > array[j]){
                
                max = array[j];
                index_max = j;
            }
            if(j == size-i-1){

                array[index_max] = array[j];
                array[j] = max;
            }
        }
    }
}

//Fills the array with uniform numbers.
void fill_uniform(int *array, int size)
{
    srand(time(NULL));
    int rndm = rand();
    for(int i = 0; i<size; i++){
        array[i] = rndm;
    }
}

//Fills the array with random numbers within 0 and size-1. Duplicates are allowed.
void fill_with_duplicates(int *array, int size)
{
    srand(time(NULL));
    for(int i=0; i<size; i++){
        array[i] = rand();
    }
    
}


//Fills the array with unique numbers between 0 and size-1 in a shuffled order. Duplicates are not allowed.
void fill_without_duplicates(int *array, int size)
{
    int rndm;
    srand(time(NULL));
    for(int i=0; i<size; i++){
        rndm = rand();
            for(int j = 0; j<size; j++){
                if(array[j]==rndm){
                    rndm=rand();
                    j=-1;
                }
            }
            array[i]=rndm;

    }
    
}

void printArray(int* arr, int size){
  int i;
  for(i=0; i<size;i++){
    printf("%d ", arr[i]);
  }
  printf("\n");
}

