#include<stdio.h>
#include<stdlib.h>
#include <string.h> //for strcpy and strcmp
#include <ctype.h>  //for isalnum
#include <stdbool.h> //used by parser


#define MAX_STRING_SIZE 100 //max length of a string
#define ARRAY_SIZE 99991  //best be prime
#define NAME_PROMPT "Enter term to get frequency or type \"quit\" to escape\n>>> " //string used as invitation to the user
#define NEW_LINE_PROMPT ">>> " //string used as invitation to the user where the user should input the name

typedef struct listP listP;//stores all information except surname in linked list
struct listP{
    listP* link;
	int personID;
	char depositID[MAX_STRING_SIZE];
	int age;
    char name[MAX_STRING_SIZE];
	char type[MAX_STRING_SIZE];
	char gender[MAX_STRING_SIZE];
	char nationality[MAX_STRING_SIZE];
	char religion[MAX_STRING_SIZE];
	char occupation[MAX_STRING_SIZE];

};

typedef struct read read; //this struct is used to store the values read from next_field and insert them into different functions
struct read{
	int personID;
	char depositID[MAX_STRING_SIZE];
	int age;
	char surname[MAX_STRING_SIZE];
    char name[MAX_STRING_SIZE];
	char type[MAX_STRING_SIZE];
	char gender[MAX_STRING_SIZE];
	char nationality[MAX_STRING_SIZE];
	char religion[MAX_STRING_SIZE];
	char occupation[MAX_STRING_SIZE];
};

typedef struct Element Element;
struct Element{
    char str[MAX_STRING_SIZE];
	listP *person;
};

Element* hashTable[ARRAY_SIZE];
int collisions = 0;
int num_terms = 0;

int hash_function(char* s){
    int hash = 0;
	if(strcmp(s,"")==0)
		s=" ";
    while(*s){
       	hash = (hash + *s - 'A') %ARRAY_SIZE;
        s++;
    }
    return abs(hash);
}

int hash3(char* s){
	int hash = 0;
	if(strcmp(s,"")==0)
		s=" ";
	while(*s){
		hash = 1 + (hash + *s-'A') % (ARRAY_SIZE-1);
		s++;
	}
	return abs(hash);
}

void copyList(listP* person, read values){//copies variables from values to person
		person->age = values.age;
		person->personID = values.personID;
		strcpy(person->depositID,values.depositID);
		strcpy(person->name,values.name);
		strcpy(person->nationality,values.nationality);
		strcpy(person->occupation,values.occupation);
		strcpy(person->religion,values.religion);
		strcpy(person->type,values.type);
		strcpy(person->gender,values.gender);
	}

void addPerson(listP** person,read values){
	listP* current = (listP*)malloc(sizeof(listP));//allocates memory for person
	copyList(current,values);
	current->link=*person;
	*person = current;
}

void freeMem(listP** head){//used to free memory after deletion
	listP* current= *head;
    listP* previous;
    while(current!=NULL){
        previous=current;
        current= current->link;
        free(previous);
    }
}

Element* createNewElement(read values){
    Element* now = (Element*)malloc(sizeof(Element)); //allocated memory for a new element
	strcpy(now->str,values.surname);//storing surname in new element
	now->person= NULL;
	addPerson(&(now->person),values);
	return now;//returning pointer of element
}

// returns the element with surname surname or NULL if the element is not present
Element* search (char* surname){
	int index = hash_function(surname); //finds the index of surname
	int i = 1;
    if((hashTable[index]->str!=NULL)&&(strcmp(hashTable[index]->str,surname)==0)){
        return hashTable[index];
    }
	while (hashTable[index]->str!=NULL)
	{
		if(strcmp(hashTable[index]->str,surname)==0){ 
			return hashTable[index];
		}
		index = (hash_function(surname) +i*hash3(surname))%ARRAY_SIZE;//double hashing used to find values
		i++;
	}
    return NULL;
}

//searches the surname in the array, if it is there increment its count, if not, add it
void insert(read new_person){
	int i = 0; 
	int index = hash_function(new_person.surname); //hashing the index of surname and storing it in index
	Element* ptr= search(new_person.surname);
	if(ptr==NULL){ 
		num_terms++;//increases term numbers
		while(hashTable[index]->str!=NULL){
			i++;
			index = (hash_function(new_person.surname)+i*hash3(new_person.surname)) % ARRAY_SIZE;
			collisions++;
		}
		hashTable[index]= createNewElement(new_person);//Creating a new element which stores variable at hashtables index
	}else{
		addPerson(&(ptr->person),new_person);//inserts person in the list
	}
}

// prints the number of occurences, or 0 if not in the file
void printNumberOfOccurences(char* surname){
	Element* ptr = search(surname);
	if( ptr == NULL){ 
	}
	printf("Person ID Deposition ID Surname   Forename  Age Person Type Gender  Nationality Religion Occupation\n");//string printed everytime a person is searched
	listP current;
	current.link = ptr->person;
	while(current.link!=NULL){//as long as listP is not null keep printing
		current=*current.link;
		printf("%6d%14s    %-10s%-10s%-4d%-12s%-8s%-12s%-9s%-10s\n",current.personID,current.depositID,ptr->str,current.name,current.age,current.type,current.gender,current.nationality,current.religion,current.occupation);
		
	}
}




// From assignment 0
// Reads strings of alpha numeric characters from input file. Truncates strings which are too long to string_max-1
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


//  Reads the contents of a file and adds them to the hash table - returns 1 if file was successfully read and 0 if not.
int load_file ( char *fname ) {
	FILE *f;
	char buf[MAX_STRING_SIZE];
	int it=0;

	// boiler plate code to ensure we can open the file
	f = fopen(fname, "r");
	if (!f) { 
		printf("Unable to open %s\n", fname);
		return 0; 
	}
	read people;
	// read until the end of the file
	char c = fgetc(f);
	while (c != '\n')
		c = fgetc(f);
	while ( !feof(f) ) {
		for(int i=0;i<10;i++){
		next_field(f, buf, MAX_STRING_SIZE);
		switch(i){ //switches case according to what info was read and stores it
			case 0: people.personID = atoi(buf); break;
			case 1: strcpy(people.depositID,buf); break;
			case 2: strcpy(people.surname,buf); break;
			case 3: strcpy(people.name,buf); break;
			case 4: people.age = atoi(buf); break;
			case 5: strcpy(people.type,buf); break;
			case 6: strcpy(people.gender,buf); break;
			case 7: strcpy(people.nationality,buf); break;
			case 8: strcpy(people.religion,buf); break;
			case 9: strcpy(people.occupation,buf); break;
		}
		}
		insert(people);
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
	if(argc>1){ //makes sure that csv file was input
		int index=0;
		printf("%s",NAME_PROMPT);
		scanf(" %[^\n]", userInp);
		while(strcmp(userInp, "quit")!=0){//checks that user input is not quit
			if(search(userInp)==NULL){
				printf("%s not in table\n",userInp);
			}else{

				printNumberOfOccurences(userInp);
			}
			printf("%s", NEW_LINE_PROMPT);
			scanf(" %[^\n]", userInp);

		}
		while(index<ARRAY_SIZE){//frees all hashtablememory
			if(hashTable[index]!=NULL)
				freeMem(&(hashTable[index]->person));
			index++;
		}
	}
    return 0;
}