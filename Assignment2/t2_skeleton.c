#include <stdio.h>
#include "t2.h"

int number_comparisons = 0;
int number_swaps = 0;

void swap(int *num1, int*num2){//swaps ints
  int temp=*num2;//copies value pointed by pointer
  *num2=*num1;//copies value of num1 into num2
  *num1=temp;//copeis value of temp
  number_swaps++;
}

void selectionSort(int arr[], int size)
{
  int min_index, min;
  for (int i = 0; i < size-1; i++)//size-1 as it is alredy sorted at size-1 so no need for iteration again
  {
    min = arr[i];//min array initialised
    min_index = i;
    for (int j = 0 + i; j < size; j++)
    {
      if (min > arr[j])//if a smaller min found then swapped
      {
        min = arr[j];
        min_index = j;
      }
      number_comparisons++;
    }
    if(min_index!=i){//if min index was swapped then we swap
    
      arr[min_index] = arr[i];
      arr[i] = min;
      number_swaps++;
    }

  }
}

void insertionSort(int arr[], int size)
{
  int temp_val;// initialised temporary value
  for (int i = 0; i < size; i++)
  {
    temp_val = arr[i];//we make it equal to the array
    for (int j = i - 1; j >= 0; j--)//we do i-1 as we want ot check the values to the left of i
    {
      if (arr[j] > temp_val)//we check if the value to the left i are bigger than i
      {
        arr[j + 1] = arr[j];//if so they swap places
        arr[j] = temp_val;
        number_swaps++;
      }
      else
      {
        j = 0;// we break out of for loop
      }
      number_comparisons++;
    }
  }
}

void partition(int arr[], int leftBound, int rightBound){
  int itemLeftInd, itemLeft, itemRightInd, itemRight;
  int pivot = arr[rightBound - 1];//setting pivot as the end of function value
  int pivot_ind = rightBound - 1;//setting index of pivot as last
  itemLeftInd =leftBound;//sets boundaries so they can enter in the while loop
  itemRightInd = rightBound-1;
  while (itemLeftInd < itemRightInd){
    for (int i = leftBound; i < rightBound; i++){//loops until a value bigger than pivot is found or i becomes same size of right
      itemLeft = arr[i];//item left gets value of the array[i]
      itemLeftInd = i;
      number_comparisons++;
      if (arr[i] > pivot){//checks if pivot is less than arr[i]
        break;//if so ends loop
      }
    }
    for (int i = rightBound-1; i >= leftBound; i--){//loops until a value bigger than pivot is found or i becomes same size of right
      itemRight = arr[i];//item right gets value of the array[i]
      itemRightInd = i;
      number_comparisons++;
      if (arr[i] < pivot){//checks if pivot is more than arr[i]
        break;//if so ends loop
      }
    }
    if(itemLeftInd < itemRightInd)
      swap(&arr[itemLeftInd],&arr[itemRightInd]);//swap the smaller right num and the bigger left num
  }
  swap(&arr[itemLeftInd],&arr[pivot_ind]);//swap pivot with the left most number that is bigger than the pivot with pivot
  pivot_ind=itemLeftInd;//change pivot index
  if((rightBound-pivot_ind-1)>1){//check if there are enough numbers in the right partition i.e more than 1 value
    partition(arr,pivot_ind+1,rightBound);//call partition function and set boundaries for what the function can access
  }
  if(pivot_ind-leftBound>1){//check if there are enough numbers in the left partition i.e more than 1 value
    partition(arr,leftBound,pivot_ind);//call partition function and set boundaries for what the function can access
  }
}

void quickSort(int arr[], int size){
  
  int itemLeftInd, itemLeft, itemRightInd, itemRight;
  int pivot = arr[size - 1];//setting pivot as the end of function value
  int pivot_ind = size - 1;//setting index of pivot as last
  itemLeftInd =0;
  itemRightInd = size-1;

  while (itemLeftInd < itemRightInd){// while the 2 indexes don't cross
    for (int i = 0; i < size; i++){
        itemLeft = arr[i];//the left most item is copied until we reach the end of the array or we find a number bigger than the pivot
        itemLeftInd = i;
        number_comparisons++;
      if (arr[i] > pivot){
        break;//breaks out of loop
      }
    }
    for (int i = size-1; i >= 0; i--){
      itemRight = arr[i];//the right most item is copied until we reach the end of the array or we find a number smaller than the pivot
      itemRightInd = i;
      number_comparisons++;
      if (arr[i] < pivot){
        break;//breaks out of loop
      }
    }
    if(itemLeftInd < itemRightInd)//if the items haven't crossed swap the two numbers
      swap(&arr[itemLeftInd],&arr[itemRightInd]);//swap the smaller right num and the bigger left num
  }
  swap(&arr[itemLeftInd],&arr[pivot_ind]);//swap pivot with the left most number that is bigger than the pivot with pivot
  pivot_ind=itemLeftInd;//change pivot index
  if((size-pivot_ind-1)>1){//check if there are enough numbers in the right partition i.e more than 1 value
    partition(arr,pivot_ind+1,size);//call partition function and set boundaries for what the function can access
  }
  if(pivot_ind>1){//check if there are enough numbers in the left partition i.e more than 1 value
    partition(arr,0,pivot_ind);//call partition function and set boundaries for what the function can access
  }
}

