#include <stdio.h>
#include <stdlib.h>
#include<stdbool.h>
#include<string.h>
#include "function.h"


int main(void) {

    printf("Welcome to kanban Board \n");


    ascii();//ascii art

   

    int choice=0;
    HeaderPtr start = NULL;
    
    int choice_display;
    FILE *file;
    char filename[100];
     int guardForSwitch1 = 0;
     start= ExampleBoardCreation();
   
    

    while(choice != 6){

         choice=menuFunction();
        
        switch(choice){
            case 1:
            //display board
            
            printf("press 1 to display example kan-ban\n"
                "press 2 to display kan-ban from board\n");
                scanf("%d",&choice_display);//asking to see what board to be printed
                while ((getchar()) != '\n'); // Flush stdin
            if(choice_display == 1){

                
                printList(start);
            }
            else {
            //prints from file

                if (!guardForSwitch1) {
                puts("!! You need to input filename in (2). !!\n");
                break;
                }

                printList(start);
                //fclose(file);  // close the file
            }
            break;
            case 2:
            //load board from file
            
            guardForSwitch1 = 1;
            printf("Enter the file name: ");
            fgets(filename, 100, stdin);
            filename[strcspn(filename, "\n")] = 0;

            start = loadFile(filename);
            if (start == NULL) {
                printf("Error: could not open file %s\n", filename);
                break;
            }
            break;
            case 3:
            // edit list
            editList(&start);

            break;
            case 4:
            //edit board 
            
            EditBoard(&start);

            break;
            case 5:
            // save board to a file
             saveFile(start);

            break;
            case 6:
            //quit
            exit(0);
            
        }
        
        
        
    }
}

