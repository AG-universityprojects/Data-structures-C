#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>//for parser


// gcc t4_test.c -o t4_test
// .\t4_test.exe t4_ign.csv
typedef struct rev rev;//remove the need to write struct every timr
struct rev{
    int score;//stores the score fo game
    char game[200];//game name
    char platform[200];//platform name
    int year;//year of released game
};

int next_field(FILE *help, char *field_str, int max_len) {//parser reads in str up to a comma or end of line
    
    memset(field_str, '\0', max_len);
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
void swap(rev *num1, rev*num2){//swaps rev values
  rev temp=*num2;
  *num2=*num1;
  *num1=temp;
}

void insertionSort(rev* arr[], int size)//insertion sort used inseetion sort used as efficient as quicksort mostly and puts games in descending score and are put into alphabetical order
{
  int temp_val = arr[0]->score;
  for (int i = 0; i < size; i++)
  {
    temp_val = arr[i]->score;
    for (int j = i - 1; j >= 0; j--)
    {
      if (arr[j]->score < temp_val)
      {
        swap(arr[j],arr[j+1]);
      }
      else
      {
        j = 0;
      }
    }
  }
}


void printReviews(rev* GameReviews[],int size){//prints table of top 10 games
  printf("\nTop 10 games of 20yrs:\n");
  printf("|%-3s| %-50s| %-20s| %-5s| %-5s| \n", "N.", "Game", "Platforms",
         "Score", "Year");
  for (int j = 0; j < 93; j++)
    printf("-");
  printf("\n");
  int i=0;
  int k=0;
  while((i < size)&&(k<10)) {
    if((i+1<size)&&(strcmp(GameReviews[i]->game,GameReviews[i+1]->game)==0)){//checks if game name is the same as the one before
      printf("|%2s | %-50s| %-20s| %-5d| %-5d| \n", " ", " ",GameReviews[i]->platform, //if so only prints console and release date
            GameReviews[i]->score, GameReviews[i]->year);
      k--;
    }else{
      printf("|%2d | %-50s| %-20s| %-5d| %-5d| \n", k + 1, GameReviews[i]->game,
            GameReviews[i]->platform, GameReviews[i]->score, GameReviews[i]->year);
    }
    i++;
    k++;
  }
}
void freeMem(rev*GameReviews[], int size){//releases memory from the Game reviews array pointer
  for(int i=0; i < size; i++ )
    free(GameReviews[i]);
}

int main(int tot_arg, char* input_arg[])
{
    rev* reviews[19000];
    rev holder;
    int r,n=60;
    int index_reviews = 0;
    FILE *help;
    r=0;
    if(tot_arg<2){
        printf("Argument not recieved");
    }else{
        if(help == NULL)
        perror("File not found!");
        else{ 
            help = fopen(input_arg[1],"r");
            char array[n];
            while(r!=1){
                r=next_field( help, array, n );
            }
            while(feof(help)==0){

              for(int i=0;i<4;i++){ 
              next_field( help, array, n );
                switch(i){

                    case 0: reviews[index_reviews]=(rev*)malloc(sizeof(rev));strcpy(reviews[index_reviews]->game,array);break;//allocates memory and stores game name
                    case 1: strcpy(reviews[index_reviews]->platform,array);break;//stores platform name
                    case 2: reviews[index_reviews]->score = atoi(array);break;//stores the score of game
                    case 3: reviews[index_reviews]->year = atoi(array);break;// converts the year into years
                }
              }
              index_reviews++;//increases the index
            }
   }
   fclose(help);
   
  }
  insertionSort(reviews,index_reviews);//sorting in descending order
  printReviews(reviews,index_reviews);//prints table
  freeMem(reviews,index_reviews);//releases memory
    
}
