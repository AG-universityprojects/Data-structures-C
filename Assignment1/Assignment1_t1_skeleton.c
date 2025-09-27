//.\Assignment1_t1_skeleton.exe names.csv
#include<stdio.h>
#include<stdlib.h>
#include <string.h> //for strcpy and strcmp
#include <ctype.h>  //for isalnum

#define MAX_STRING_SIZE 20 //max length of a string
#define ARRAY_SIZE 59  //best be prime
#define NAME_PROMPT "Enter term to get frequency or type \"quit\" to escape\n>>> " //you can use this string as your invitation to the user
#define NEW_LINE_PROMPT ">>> " //you can use this string as your invitation to the user where the user should input the name

typedef struct Element Element;
struct Element{
    char str[MAX_STRING_SIZE];
	int occurance;
};

Element* hashTable[ARRAY_SIZE];
int collisions = 0;
int num_terms = 0;

int hash_function(char* s){
    int hash = 0;
    while(*s){
       hash = (hash + *s - 'A') %ARRAY_SIZE;
        s++;
    }
    return hash;
}

Element* createNewElement(char* name){
    Element* now = (Element*)malloc(sizeof(Element)); //allocated memory for a new element
	strcpy(now->str,name);//storing name in new element
	now->occurance = 1;
	return now;//returning pointer of element
}


// returns the element with name name or NULL if the element is not present
Element* search (char* name){
	int index = hash_function(name); //finds the index of na,me
	while (index<ARRAY_SIZE)
	{
		if((hashTable[index]->str!=NULL)&&(strcmp(hashTable[index]->str,name)==0)){ 
			return hashTable[index];
		}
		index++;
	}
	


    return NULL;
}

//searches the name in the array, if it is there increment its count, if not, add it
void insert(char* name){
	int failsafe = 0; // makes sure that if no space is found in the hashtable the func can still quit out of it
	int index = hash_function(name); //hashing the index of name and storing it in index
	Element* ptr= search(name);
	if(ptr==NULL){ 
		num_terms++;
		while((index<ARRAY_SIZE)&&(hashTable[index]->str!=NULL)){
			index++;
			collisions++;
			if(index == ARRAY_SIZE){
				index = 0;
				if(failsafe >= 1){
					collisions-= 2*ARRAY_SIZE+2+index;
					return;//stops from inserting a value if we don't have space
				}
			failsafe++;
			}
		}
		hashTable[index]= createNewElement(name);//Creating a new element which stores variable at hashtables index
	}else if(strcmp(ptr->str,name)==0) {

		ptr->occurance++;//increases occurance;
	}
}

// prints the number of occurences, or 0 if not in the file
void printNumberOfOccurences(char* name){
	int index = 0;
	int occurrances = 0;
	Element* ptr = search(name);
	if( ptr == NULL){ 
	}else{ 
    	occurrances = ptr->occurance;
	}
	printf("%s %d\n",name,occurrances);
}


// From assignment 0
// Reads strings of alpha numeric characters from input file. Truncates strings which are too long to string_max-1
void next_token ( char *buf, FILE *f, int string_max ) {
	
	// start by skipping any characters we're not interested in
	buf[0] = fgetc(f);
	while ( !isalnum(buf[0]) && !feof(f) ) { buf[0] = fgetc(f); }
	// read string of alphanumeric characters
	int i=1;
	for (;;) {
		buf[i] = fgetc(f);                // get next character from file
		if( !isalnum(buf[i]) ) { 
            if(buf[i]!=' '){ // we still want to keep spaces
                break; // only load letters and numbers
            }
        } 
		if( feof(f) ) { break; }          // file ended?
		if( i < (string_max-1) ) { ++i; } // truncate strings that are too long
	}
	buf[i] = '\0'; // NULL terminate the string
}


//  Reads the contents of a file and adds them to the hash table - returns 1 if file was successfully read and 0 if not.
int load_file ( char *fname ) {
	FILE *f;
	char buf[MAX_STRING_SIZE];

	// boiler plate code to ensure we can open the file
	f = fopen(fname, "r");
	if (!f) { 
		printf("Unable to open %s\n", fname);
		return 0; 
	}
	
	// read until the end of the file
	while ( !feof(f) ) {
		next_token(buf, f, MAX_STRING_SIZE);
		insert(buf);
	}
    
    printf("File %s loaded\n", fname);
    float load = (double)num_terms/ARRAY_SIZE;
    printf(" Capacity: %i\n Num Terms: %i\n Collisions : %i\n Load: %.2f\n", ARRAY_SIZE, num_terms, collisions,load);
	// always remember to close your file stream
	fclose(f);

	return 1;
}


int main ( int argc, char *argv[] ) {
	char userInp[MAX_STRING_SIZE];
	load_file(argv[1]);
	if(argc>1){ 
		printf("%s",NAME_PROMPT);
		scanf(" %[^\n]", userInp);
		while(strcmp(userInp, "quit")!=0){
			if(search(userInp)==NULL){
				printf("%s not in table\n",userInp);
			}else{

				printNumberOfOccurences(userInp);
			}
			printf("%s", NEW_LINE_PROMPT);
			scanf(" %[^\n]", userInp);

		}
	}
    return 0;
}