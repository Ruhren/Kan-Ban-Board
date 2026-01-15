#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>
#include "function.h"


int ascii()
{
    FILE *file = fopen("ascii.txt", "r");
    if(file == NULL) {
        printf("Ascii art can't load \n");
      return   1;  
    }
    
    char line[1000];  // Buffer to store each line
    while (fgets(line, sizeof(line), file)) {  // Read line by line
        printf("%s", line);  // Print each line
    }
    
    fclose(file);  // Close the file
    return 0;

}//ascii art printer
bool clear_Buffer() {
    int c;
    bool extra=false;
    while ((c = getchar()) != '\n' && c != EOF){
        extra=true;
    }// Flush input buffer

    return extra;
}//error handling

int validate(const char *promt, int min, int max ) {
    int input;
    while (1==1) {
        printf("%s\n",promt);
        if( scanf("%d",&input) != 1 ) {
            //non integer input like character
            printf("Invalid input \n");
            clear_Buffer();
            continue;
        }

        if (clear_Buffer()) {//if there is extra values detedvted
            printf("Invalid input!\n");
            continue; 
        }
         
        if(input>=min && input<=max) {
            return input;
        } else{ printf("Invalid input. Please enter a value between %d and %d.\n", min, max);}
    }
    }//validation function-error handling

int menuFunction(void) {

    int choice;

    printf("Menu:\n");
    printf("1. Display Board\n");
    printf("2. Load Board from a File\n");
    printf("3. Edit List\n");
    printf("4. Edit Board\n");
    printf("5. Save Board to a File\n");
    printf("6. Quit\n");

    choice=validate("Enter your choice(1-6):",1,6);

    return choice;
}//menu function

HeaderPtr ExampleBoardCreation(){
    //creating an example, Header 1
    // sam - Pen, Pencil , Book
    struct item *samItem1 = malloc(sizeof(struct item));
    strcpy(samItem1->itemName, "Pen");

    samItem1->nextItem = NULL ;

    struct item *samItem2 = malloc(sizeof(struct item)) ;
    strcpy(samItem2->itemName, "Pencil");
    samItem2->nextItem = NULL ;

    struct item *samItem3 = malloc(sizeof(struct item)) ;
    strcpy(samItem3->itemName, "Book");
    samItem3->nextItem = NULL ;

    //creating inner linked list for sam's items

    samItem1->nextItem = samItem2;
    samItem2->nextItem = samItem3;
    
    struct header *sam = malloc(sizeof(struct header));
    strcpy(sam->headerName, "Sam");
    sam->itemPointer = samItem1;
    sam->nextPointerHeader = NULL ;

    //Tim - Car polish , spare wheels 

    struct item *timItem1 = malloc(sizeof(struct item));
    strcpy(timItem1->itemName, "Car polish");
    timItem1->nextItem = NULL ;

    struct item *timItem2 = malloc(sizeof(struct item));
    strcpy(timItem2->itemName, "Spare wheels");
    timItem2->nextItem = NULL ;

    timItem1->nextItem = timItem2;//creating inner linked list for tim's items

    struct header *tim = malloc(sizeof(struct header));
    strcpy(tim->headerName, "Tim");
    tim->itemPointer = timItem1;
    tim->nextPointerHeader = NULL ;
    
    sam->nextPointerHeader = tim ;//linking sam to tim

    //Kate - CPU , 8GB RAM
    struct item *kateItem1 = malloc(sizeof(struct item));
    strcpy(kateItem1->itemName, "CPU");
    kateItem1->nextItem = NULL ;

    struct item *kateItem2 = malloc(sizeof(struct item));
    strcpy(kateItem2->itemName, "8 GB RAM");
    kateItem2->nextItem = NULL ;

    kateItem1->nextItem = kateItem2 ; //creating inner linked list for kate's items

    struct header *kate = malloc(sizeof(struct header));
    strcpy(kate->headerName, "Kate");
    kate->itemPointer = kateItem1;
    kate->nextPointerHeader = NULL ;

    tim->nextPointerHeader = kate ;// linking tim to kate

    return sam;
}

void line() {
    for(int a=0;a<50;a++)
    {
        printf("-");
        
    }
    printf("\n");
}//formating function for kan-ban dispay

void printList( HeaderPtr startPtr )
{
    // if list is empty 
    if ( startPtr == NULL ) {
        printf( "List is empty.\n\n" );
     } 
    else {
        line();
        printf( "The Kan-ban board is:\n" );

    // while not the end of the list 
    //int i=1;
    while ( startPtr != NULL ) {
        printf( "%s:\n", startPtr->headerName);
        // printing items
        ItemPtr tempItem = startPtr->itemPointer;//since the function is directly changing the pointer, the 2nd call onwards will have undefined behaqviour, tempItem will make sure it is not directly manifulated
        //int j=1;
        while( tempItem != NULL)
        {
            printf("    %s\n", tempItem->itemName);
            tempItem = tempItem->nextItem;// assigning the new item node to be printed next
            //j++;
        }
        startPtr = startPtr->nextPointerHeader;
        //i++;
     } 
      line();
     } 
} 

void readFromFile(HeaderPtr startHeader) {
    printList(startHeader);
                  /*
                  //NOTE: im pretty sure the code below frees the memory but its nit being executed as the function is being exited
  
                  // freeing up the memory
                  // this while loop will run through each header, going through its items first before going on to the next header
                  while (currentHeader != NULL) {
  
                      currentItem = currentHeader->itemPointer; // get the first "carriage" of the items for the currentHeader
  
                      // this while loop will run through the items, freeing up the memory
                      while (currentItem != NULL) {
                          struct item *tempItem = currentItem; // this tempItem will allow us to free the currentItem while still using the currentItem's nextItem so we can free THAT in the next iteration
  
                          currentItem = currentItem->nextItem; // holds the nextItem for the next iteration
  
                          free(tempItem); // frees the memory of the currentItem that we dealt with in this iteration of the while loop
                      }
  
                      // same idea as above but just with the headers
                      struct header *tempHeader = currentHeader;
                      currentHeader = currentHeader->nextPointerHeader;
                      free(tempHeader);
                  }
                   */
  
  }
  
  HeaderPtr loadFile(char *fileName) {
      FILE *file = fopen(fileName, "r");
      HeaderPtr currentHeader;
      HeaderPtr head;
      HeaderPtr newHeader;
  
                ItemPtr currentItem;
                ItemPtr newItem;
  
                  char name[100];
  
                  int numberOfNames = 0;
  
                  // need to put this into a function where the file pointer is passed and the head is returned
  
                  char line[100]; // this array will store every line/row of the file when reading it
                  
  
                  while (fgets(line, sizeof(line), file)) // will keep running until an eof is reached (end of file)
                  {
                        //printf("1st %s",line);
                      line[strcspn(line, "\n")] = '\0'; // removes the newline ('\n') from the current line => (e.g: Nick'\n' --> Nick)
  
                      //printf("2st %s",line);
                      // if a line doesn't have a '\t' or space as it's first character then we know that it is a header (Nick or Tim etc)
                      if (line[0] != '\t' && line[0] != ' ') {
                          newHeader = malloc(sizeof(struct header)); // we have reached a new header so we need to create the memory for said header
                          // check to see if the memory allocation has failed
                          if (newHeader == NULL) {
                              printf("Memory allocation failed(names)\n");
                              exit(0);
                          }
  
                          strcpy(name, line); // copy the line into name string
                          strcpy(newHeader->headerName, name); // copy the name string into the headerName[30] string under the header
  
                          newHeader->nextPointerHeader = NULL; // ensure that the last "carriage" will point to the NULL
                          newHeader->itemPointer = NULL; // not necessary but ensuring that the item for the last header is pointing to NULL
  
                          // during the first iteration of the while loop, we know that this header (e.g:Nick) will be start/head of the kanban so we assign this header to be the head
                          if (numberOfNames == 0) {
                              head = newHeader;
                          }
  
                          // linking the previous header(previousHeader) to the one which is being made(newHeader) as we know this can't be the head
                          else {
                              currentHeader->nextPointerHeader = newHeader;
                          }
                          currentHeader = newHeader; // the header we just made gets put back an index => leaving room for another header next
                          numberOfNames++; // increment numberOfNames so that the first if statement won't be entered on second+ iteration
                      }
  
  
                      // this else tackles the items (the first if statement checked to see if the current line was a header by looking to see if '\t' was first character of line
                      else {
  
                          //printf("DEBUG: %s\n", line); // debug to print the right items in the right format before assigning
  
                          char *itemName = line; // create a character array that will just point at the line without modifying it
  
                          // this while loop will scan through the line until a character is found(excluding '\t' and spaces)
                          while (*itemName == '\t' || *itemName == ' ') {
                              itemName++;
                          }
  
                          // this if statement will ensure that the new item will be linked to a header
                          if (currentHeader != NULL) {
  
                              newItem = malloc(sizeof(struct item)); // creates memory for a new item
  
                              // check to ensure that memory can be allocated
                              if (newItem == NULL) {
                                  printf("Memory allocation failed(item)\n");
                                  exit(0);
                              }
  
                              strcpy(newItem->itemName, itemName); // copying the line we are currently reading into the new item's name
                              newItem->nextItem = NULL; // assigning NULL to nextItem just in case it is the last item under this header
  
                              // this if statement will check if this is the first item for the current header and if so, the item we just created will be the entry item for the header
                              if (currentHeader->itemPointer == NULL) {
                                  currentHeader->itemPointer = newItem;
                              }
  
                              // this isn't the first item, so this line links the item we just created with the last item(currentItem)
                              else {
                                  currentItem->nextItem = newItem;
                              }
  
                              currentItem = newItem; // our item has been created so now we can solidify it in the list, leaving room for the next newItem
                          }
                      }
                  }
  
                  currentHeader = head; // the first head we made(Nick) is now the starting point of our Kanban
  
                  return currentHeader;
  }
  
  
  

void BoardEditName(HeaderPtr *startPtr) {

    char name[50];
    char nameChange[50];
    printf("Enter the name of the list to edit: \n");
    fgets(name, sizeof(name), stdin);//gets the name to be chnaged
    if (name[strlen(name) - 1] == '\n') {
        name[strlen(name) - 1] = '\0';
    }

    //printList(*startPtr);
    HeaderPtr currentPtr = *startPtr;//asking the start of the list to current pointer
    HeaderPtr foundPtr;
    int found=0;

    while(currentPtr != NULL) {
        if(strcmp(currentPtr->headerName,name) == 0) {
            foundPtr = currentPtr;
            found=1;
        }
        
        currentPtr = currentPtr->nextPointerHeader;//assigning the next header
    }//locating the header in the linked list

    if(found == 0)
    {
        printf("Can't find list \n");
    }
    else {
        printf("Enter new name for list '%s': \n",name);
        fgets(nameChange, sizeof(nameChange), stdin);// the new name
        if (nameChange[strlen(nameChange) - 1] == '\n') {
            nameChange[strlen(nameChange) - 1] = '\0';
        }
    
        
     strcpy(foundPtr->headerName,nameChange);//changing the name     
        
    }
}

void BoardAddList(HeaderPtr *startPtr) {

    char name[50];

    printf("Enter the name of the new list: \n");
    fgets(name, sizeof(name), stdin);//gets the name
    if (name[strlen(name) - 1] == '\n') {
                name[strlen(name) - 1] = '\0';
            }
    
    //logic for insert
    HeaderPtr newPtr = malloc(sizeof(struct header));//creates node
    if ( newPtr != NULL ) { //inserts the new header
        strcpy(newPtr->headerName, name);
        newPtr->itemPointer = NULL; // header name is assigned to user input name
        newPtr->nextPointerHeader=  NULL;// node does not link to another node 
        //printf("New node creades for %s\n",name);

        newPtr->nextPointerHeader = *startPtr;
        *startPtr = newPtr;//linking the new node at the start of the list
        //printf("New node added at the beginning\n");
    
    } else {
        printf( "%s not inserted. No memory available.\n", name );
    }
    
}

void BoardDeleteList(HeaderPtr *StartPtr) {

    char name[50];
    printf("Enter the name of the list to delete:\n");
    fgets(name, sizeof(name), stdin);//gets the name
    if (name[strlen(name) - 1] == '\n') {
                name[strlen(name) - 1] = '\0';
            }

            HeaderPtr temp = *StartPtr; //asigning the start of the list to a temp headerPtr to avoid errors
            int found=0;
            while(temp != NULL) {
                if(strcmp(temp->headerName,name) == 0) {
                    
                    found=1;
                }
                
                temp = temp->nextPointerHeader;//assigning the next header
            }//locating the board to be deleted

            if(found == 1) {

                // delete first node 
        if ( (strcmp((*StartPtr)->headerName,name) == 0) ) {
            HeaderPtr tempPtr = *StartPtr; // hold onto node being removed 
            *StartPtr = ( *StartPtr )->nextPointerHeader; // de-thread the node
            free( tempPtr ); // free the de-threaded node 
        
        } else {

            HeaderPtr previousPtr = *StartPtr;
             HeaderPtr currentPtr = (*StartPtr)->nextPointerHeader;
            
        
    

        // loop to find the correct location in the list 
         while ( currentPtr != NULL && (strcmp(currentPtr->headerName,name) != 0) ) {
            previousPtr = currentPtr; 
            currentPtr = currentPtr->nextPointerHeader; //next node
        } 

         //delete node at currentPtr
        if ( currentPtr != NULL ) {
         HeaderPtr tempPtr = currentPtr;
         previousPtr->nextPointerHeader = currentPtr->nextPointerHeader;
         free( tempPtr );
         
        } 
         }

            } else {printf("Can't find list \n");}

    
}

void EditBoard(HeaderPtr *startPtr ) {
   
    int choicee = 0;

    while(choicee != 4){
        
        printf("Options: \n");
        printf("1. Edit the name of a list \n");
        printf("2. Add a new list \n");
        printf("3. Delete a list \n");
        printf("4. Return to main menu \n");
        
        choicee=validate("Enter your option:",1,4);

        switch(choicee){

            case 1://editname
            BoardEditName(startPtr);
            printList(*startPtr);
            break;

            case 2://add new list
            
             BoardAddList(startPtr);
            printList(*startPtr);
            break;

            case 3://delete list
            
            BoardDeleteList(startPtr);
            printList(*startPtr);
            break;

            case 4://break into main
            break;
        }

    }
    

}

void freeBoard(HeaderPtr head) {
    HeaderPtr currentHeader = head;
    while (currentHeader != NULL) {
        // First, free all items in this header
        ItemPtr currentItem = currentHeader->itemPointer;
        while (currentItem != NULL) {
            ItemPtr tempItem = currentItem;
            currentItem = currentItem->nextItem;
            free(tempItem);
        }

        // Then, free the header itself
        HeaderPtr tempHeader = currentHeader;
        currentHeader = currentHeader->nextPointerHeader;
        free(tempHeader);
    }
}//initially used to clear current board to load the next, but not used in this program.

int saveFile(HeaderPtr head) {
    char filename[100];
    printf("Enter the file you want to save to \n");
    fgets(filename, 100, stdin);//asking the user where to save to
    filename[strcspn(filename, "\n")] = 0;

    FILE *file=fopen(filename,"w");//opening file to write

    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return 1;
    }

    while(head != NULL) {
        fprintf(file,"%s\n",head->headerName);//  prints the header
        ItemPtr tempItem = head->itemPointer;//storing the item point to a temp itemPtr to avoid errors
        while(tempItem != NULL) {
            
            fprintf(file,"  %s\n",tempItem->itemName);//prints the items
            tempItem = tempItem->nextItem;//assigns the next item as the current ptr
        }

        head = head->nextPointerHeader;//asigns the next header as the current header
    }

    fclose(file);//close file

}





void editList( HeaderPtr *startPtr) {
    int choice = 0;
  char nameOfHeader[50];
  HeaderPtr found = *startPtr;

  printf("Enter the name of the list to edit: ");
  fgets(nameOfHeader, sizeof(nameOfHeader), stdin);
  nameOfHeader[strlen(nameOfHeader) - 1] = '\0';

  while (found != NULL) {

      if (strcmp(nameOfHeader, found->headerName) == 0) {
          //printf("Debug:We found the name\n");
           break;
      }

      else {
          found = found->nextPointerHeader;
      }
  }

  if (found == NULL) {
    printf("Can't find list.\n");
    return;
  }

  ItemPtr *foundItem = &found->itemPointer;

  while(choice != 4){

      printf("Options: \n");
      printf("1. Edit an item \n");
      printf("2. Add a new item \n");
      printf("3. Delete an item \n");
      printf("4. Return to main menu \n");

      choice=validate("Enter your option:",1,4);

      switch(choice){

          case 1://editname
          editItem(foundItem); // NOTE: this line produced warnig asking for '&', when i added it it worked
          printList(*startPtr);



          break;

          case 2://add new list
          
          addNewItem(foundItem);
          printList(*startPtr);



          break;

          case 3://delete list
          
          deleteItem(foundItem);
          printList(*startPtr);

          break;

          case 4://break into main
          break;



      }

  }
}

void editItem(ItemPtr *itemPointer) {
char name[50];
char nameChange[50];
printf("Enter the name of the item to edit: \n");
fgets(name, sizeof(name), stdin);//gets the name to be chnaged

if (name[strlen(name) - 1] == '\n') {
    name[strlen(name) - 1] = '\0';
}

ItemPtr currentPtr = *itemPointer;
ItemPtr foundPtr;
int found=0;

while(currentPtr != NULL) {
    if(strcmp(currentPtr->itemName,name) == 0) {
        foundPtr = currentPtr;
        found=1;
    }

    currentPtr = currentPtr->nextItem;//assigning the next header
}

if(found == 0)
{
    printf("Can't find list \n");
}
else {
    printf("Enter new name for list '%s': \n",name);
    fgets(nameChange, sizeof(nameChange), stdin);// the new name
    if (nameChange[strlen(nameChange) - 1] == '\n') {
        nameChange[strlen(nameChange) - 1] = '\0';
    }


 strcpy(foundPtr->itemName,nameChange);//changing the name

}

}
void addNewItem(ItemPtr *startPtr) {
  char name[50];

  printf("Enter the name of the new item: \n");
  fgets(name, sizeof(name), stdin);//gets the name
  if (name[strlen(name) - 1] == '\n') {
      name[strlen(name) - 1] = '\0';
  }

  //logic for insert
  ItemPtr newPtr = malloc(sizeof(struct item));//creates node
  if ( newPtr != NULL ) { //inserts the new header
      strcpy(newPtr->itemName, name);
      newPtr->nextItem=  NULL;// node does not link to another node
      //printf("New node creades for %s\n",name);

      newPtr->nextItem = *startPtr;
      *startPtr = newPtr;//linking the new node at the start of the list
      //printf("New node added at the beginning\n");

  } else {
      printf( "%s not inserted. No memory available.\n", name );
  }
}
void deleteItem(ItemPtr *startPtr) {
	char name[50];
    int found = 0;
    ItemPtr temp = *startPtr;
    printf("Enter the name of the list to delete:\n");
    fgets(name, sizeof(name), stdin);//gets the name
    if (name[strlen(name) - 1] == '\n') {
    	name[strlen(name) - 1] = '\0';
    }
    
    while (temp != NULL) {
      if (strcmp(temp->itemName, name) == 0) {
        found = 1;
      }
      temp=temp->nextItem;
    }
    

    if (found == 1) {
      // delete first node
    if ( (strcmp((*startPtr)->itemName,name) == 0) ) {
        ItemPtr tempPtr = *startPtr; // hold onto node being removed
        *startPtr = ( *startPtr )->nextItem; // de-thread the node
        free( tempPtr ); // free the de-threaded node

    }
   	else {
       ItemPtr previousPtr = *startPtr;
       ItemPtr currentPtr = (*startPtr)->nextItem;
       int found=0;



       // loop to find the correct location in the list
       while ( currentPtr != NULL && (strcmp(currentPtr->itemName,name) != 0) ) {
         previousPtr = currentPtr;
         currentPtr = currentPtr->nextItem; //next node
       }

       //delete node at currentPtr
       if ( currentPtr != NULL ) {
         ItemPtr tempPtr = currentPtr;
         previousPtr->nextItem = currentPtr->nextItem;
         free( tempPtr );
       }
    }
    }
    else {
        printf("Can't item \n");
    }
}
