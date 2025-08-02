#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "project.h"
#include <ctype.h>
// Variable to simplify following amount of countries in array
int countryCount = 0;

char* getAString()
{    
    char *str, c;
    int i = 0;
    str = (char*)malloc(1*sizeof(char));

    while(c = getc(stdin),c!='\n')
    {
      str[i] = c;
      i++;
      str = realloc(str,(i+1)*sizeof(char));
    }
    str[i] = '\0';
    return str;
}

// Gets input and list of counries as parametr and adds new country at end if it is not in list or longer than 20 characters. Else reports error and returns array wtih no changes.
COUNTRY * addCounrty(char *buf, COUNTRY *array){
    char command;
    char *name = malloc((strlen(buf)+1) * sizeof(char));
    if (sscanf(buf, "%c %s", &command, name) !=2){
        printf("A should be followed by exactly 1 argument.\n"); // If counrty wasnt given returns array with no changes
    }
    else{
        
        int nameFound = 0;
        for (int i =0; i<countryCount; i++){
        if(strcmp(name, array[i].name)==0){
            printf("Nation '%s' is already in the database.\n", name); //if country already in table returns array with no changes
            nameFound = 1;
        }
    }
    if (!nameFound){ // if country is not in table
    array = realloc(array, (countryCount+1)* sizeof(COUNTRY));
    array[countryCount].name = malloc((strlen(name) + 1) * sizeof(char));
    strcpy(array[countryCount].name, name);
    array[countryCount].golds = 0;
    array[countryCount ].silvers = 0;
    array[countryCount].bronzes = 0;
    countryCount++;
    printf("SUCCESS\n");
        
    }
    }
    free(name);
    return array;
}

// Gets input and list of counries as parametr and changes amount of medals. Returns 1 on Success and 0 if fails
int UpdateMedals(char *buf, COUNTRY *array){
    char command;
    char *name = malloc((strlen(buf)+1) * sizeof(char));
    int change_golds;
    int change_silvers;
    int change_bronzes;
    // checks if input has command and 4 arguments
    if (sscanf(buf, "%c %s %d %d %d", &command, name, &change_golds, &change_silvers, &change_bronzes) != 5){
        printf("M should be followed by exactly 4 arguments.\n");
        free(name);
        return 0;
    }else{
        //searchs for country in array
    for (int i =0; i<countryCount; i++){
        if(strcmp(name, array[i].name)==0){ // if country found
            array[i].golds+=change_golds;
            array[i].silvers+= change_silvers;
            array[i].bronzes+= change_bronzes;
            printf("SUCCESS\n");
            free(name);
            return 1;
        }
    }
    // if country is not in table
    printf("No such nation in table\n");
    free(name);
    return 0;
    }
}

// Compare two countries by medals
int country_compare(const void *a, const void *b)
{
    const COUNTRY *country_a = a;
    const COUNTRY *country_b = b;
    // compare gold medals
    int result = country_a->golds - country_b->golds;
    if (result != 0)
        {return -result;}
    // If amounts of gold medals are same
    else{
        // compares silver medals
        result = country_a->silvers - country_b->silvers;
        if (result != 0)
        {return -result;}
        // if amounts of silvers are same, compares bronzes
        else{
            return -(country_a->bronzes - country_b->bronzes);
        }
    }
}

//Gets list of countries as parametr, sorts it using country_compare function and prints sorted array.
int PrintTable(COUNTRY *array){
    qsort(array, countryCount, sizeof(COUNTRY), country_compare); 
    for (int i =0; i < countryCount; i++){
        printf("%s %d %d %d \n", array[i].name, array[i].golds, array[i].silvers, array[i].bronzes);
    }
    printf("SUCCESS\n");
    return 1;
}

// Gets input and list of counries as parametr and writes list to file from input or creates new file and names it like in input.
int WriteToFile(char *buf, COUNTRY *array){
    char command;
    char *filename = malloc((strlen(buf)+1) * sizeof(char));
    sscanf(buf, "%c %s", &command, filename);
  FILE *file = fopen(filename,"w+");
  for (int i =0; i < countryCount; i++){
	  fprintf(file, "%s %d %d %d\n", array[i].name, array[i].golds, array[i].silvers, array[i].bronzes);
  }
  printf("SUCCESS\n");
  fclose(file);
  free(filename);
return 1;
}

// My function from homework that counts number of lines in file
int line_count(const char *filename)
{
    FILE *fptr = fopen(filename,"r");
    int current;
    int previous;
    int count = 0;
  if (fptr == NULL)
  {return 0;}
  if (NULL != fptr) {
    fseek (fptr, 0, SEEK_END);
    int size = ftell(fptr);
    if (0 == size) {
        return 0;
    }
    else{
        fseek(fptr, 0, SEEK_SET);
    }
}
  while ((current = fgetc(fptr)) != EOF)
    {
      if (current == '\n'){
    count++;}
    previous = current;
    }
    if (current == EOF && previous != '\n'){
        count++;
    }
  fclose(fptr);
  return count;
}    

// Gets input and array of counries as parametr, copies text file to array
COUNTRY * ReadFromFile(char *buf, COUNTRY *array)
{
    char command;
    char *filename = malloc((strlen(buf)+1) * sizeof(char));
    sscanf(buf, "%c %s", &command, filename);
    FILE *file = fopen(filename,"r");

    if (file == NULL){
        printf("Cannot open file %s for reading.\n", filename);
        free(filename);
		return array;
	}else{
    int lines = line_count(filename);// Lines in file 
    array = realloc(array, lines * sizeof(COUNTRY));
	char string[100] ;
	char name[51];
	int gold;
	int silver;
    int bronze;

    for (int i =0; i < lines ; i++){
	fgets(string,100,file); //gets parametrs from lines
	sscanf(string,"%s %d %d %d", name, &gold, &silver, &bronze);
    // replaces parametrs
    array[i].name = malloc((strlen(name) + 1) * sizeof(char));
	strcpy(array[i].name, name);
	array[i].golds = gold;
	array[i].silvers = silver;
    array[i].bronzes = bronze;
	}
    countryCount = lines;
	fclose(file);
    printf("SUCCESS\n");
    free(filename);
	return array;
    }
}
int main(void) {
    // The magic starts here
    int programmOn = 1;
    COUNTRY *array = calloc((countryCount),sizeof(COUNTRY));
    
    printf("To Add New Nation input it in format 'A 'Your Counrty''\n");
        printf("To UPDATE Medals for Nation input  in format 'M 'Your Counrty' 'number of golds to + add or - to remove' 'silvers' 'bronzes''\n");
        printf("To Print Existing Table input 'L'\n");
        printf("To Export Existing Table input 'W 'name of file''\n");
        printf("To Import Existing Table input 'O 'name of file''\n");
        printf("To Exit input 'Q'\n");
    while (programmOn)
    {
        char *buf = getAString();
        switch(buf[0]) {
	case 'A':
		array = addCounrty(buf, array);
        break;
	case 'M':
        UpdateMedals(buf, array);
		break;
	case 'L':
        PrintTable(array);
		break;
	case 'W':
    WriteToFile(buf, array);
		break;
    case 'O':
        array = ReadFromFile(buf, array);
		break;
    case 'Q':
        for (int i = 0; i < countryCount; i++){
            free(array[i].name);
        }
        free(array);
        free(buf);
        programmOn = 0; // stops loop
        printf("SUCCESS\n");
        exit(0);           
	default:
		printf("Invalid command %c\n", buf[0]);
		break;
	}
    }
    return 0;
}