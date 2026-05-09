#include "LMC.h"

struct LMC lmc;

void initializeLMC(int debugModeToggle){

    lmc.opcodes[0] = "HLT";
    lmc.opcodes[1] = "ADD";
    lmc.opcodes[2] = "SUB";
    lmc.opcodes[3] = "STA";
    lmc.opcodes[4] = "UNUSED";
    lmc.opcodes[5] = "LDA";
    lmc.opcodes[6] = "BRA";
    lmc.opcodes[7] = "BRZ";
    lmc.opcodes[8] = "BRP";
    lmc.opcodes[9] = "INP/OUT";

    lmc.zeroFlag = 1;
    lmc.negativeFlag = 0;
    lmc.accumulator = 0;

    lmc.debugMode = debugModeToggle;

    
}

void loadProgram(const char * filename){

    FILE * file = fopen(filename, "r");

    if(file == NULL){
        printf("Error opening file [%s]! Program terminating...\n", filename);
        exit(0);
    }else{
        printf("Successfully opened file [%s].\n", filename);
    }

    // a string that can hold 5 characters
    // captures null terminator '\0' and newline char
    char line[5];
    int mailboxCounter = 0;
    while(fgets(line, 5, file) != NULL){
        line[3] = '\0'; //end string with a null terminator
        lmc.mailboxes[mailboxCounter++] = atoi(line);
    }

    fclose(file);

}

void runProgram(){ 

    if(lmc.debugMode == 1){
        printLMC();
        printMailboxes();
    }

    while(1){
        fetch();
        decode();
        execute();

        if(lmc.debugMode == 1){
            printf("\nPress enter to continue...\n");
            getchar();  // pauses the program until the user presses <enter>
        }
    }
}

void fetch(){ 

    if(lmc.debugMode == 1){
        printf("fetching instruction: %2d\n", lmc.instructionCounter);
    }

    lmc.currentInstruction = lmc.mailboxes[lmc.instructionCounter]; 
    lmc.instructionCounter++;
    //get next instruction from mailbox at instruction counter
    //increment instruction counter


}

void decode(){ 
    //convert the three-digit instruction into a task to do
    //get opcode and operand
    
    int digits[3];
    for(int i = 2; i >= 0; i--){
        if(i == 0){
            digits[0] = lmc.currentInstruction % 10;
        }
        else{                                                   //Gets each digit one by one from currectInstruction integer through arithmitic, and puts it in one by one in an array
        digits[i] = lmc.currentInstruction % 10;
        lmc.currentInstruction = lmc.currentInstruction / 10;
        }
    }

    lmc.opcode = digits[0];
    lmc.operand = (digits[1] * 10) + digits[2];

    //debug print out
    if(lmc.debugMode == 1){
        printf("opcode: %d (%s), operand: %2d\n", lmc.opcode, lmc.opcodes[lmc.opcode], lmc.operand);
    }
}

void execute(){ 

    //perform the task of the the opcode and operand
    switch(lmc.opcode){
        case 0:
            printf("Exiting program...");
            exit(0);
            break;
        case 1:
            int add1 = lmc.accumulator;
            int add2 = lmc.mailboxes[lmc.operand];      //Adds accumulator from number in mailbox
            lmc.accumulator = add1 + add2;
            if(lmc.accumulator > 999){
                lmc.accumulator = 999;
            }
            break;
        case 2:
            int sub1 = lmc.accumulator;
            int sub2 = -(lmc.mailboxes[lmc.operand]);       //Subtracts using addition by flipping the logic, and making the first additive a negative number
            lmc.accumulator = sub2 + sub1;
            break;
        case 3:
            lmc.mailboxes[lmc.operand] = lmc.accumulator;       //puts whatever is in the accumulator into the mailbox
            break;
        case 5:
            lmc.accumulator = lmc.mailboxes[lmc.operand];
            break;                                                  //Puts whatever is in the mailbox, gets put into the accumulator
        case 6:
            lmc.instructionCounter = lmc.operand;
            break;                                  //Sets the instruction counter to a mailbox
        case 7:
            if(lmc.zeroFlag == 1){
                lmc.instructionCounter = lmc.operand;
            }                                           //sets instruction counter to mailbox if the zero flag is set
            break;
        case 8:
            if(lmc.negativeFlag == 0){
                lmc.instructionCounter = lmc.operand;       //sets instruction counter to mailbox if negative flag is set
            }           
            break;
        case 9:
            if(lmc.operand == 1){
                printf("Enter input and press enter: ");
                scanf("%d", &lmc.accumulator);
                getchar(); // remove the newline char
            }else if(lmc.operand == 2){
                printf("Output: %3d\n", lmc.accumulator);
            }
            break;
    };

    /*************************/
    //set flags here
    /*************************/
    if(lmc.accumulator == 0){
        lmc.zeroFlag = 1;
    }
    else{
        lmc.zeroFlag = 0;
    }
    if(lmc.accumulator < 0){            //Flags that are set if the number in the accumulator is 0 or a negative number
        lmc.negativeFlag = 1;
    }
    else{
        lmc.negativeFlag = 0;
    }


    if(lmc.debugMode == 1){
        
        printMailboxes();
        printLMC();
    }
    
}

void printLMC(){ 

    printf("+------------- LMC -------------+\n");
    printf("| Accumulator: [%3d]            |\n", lmc.accumulator);
    printf("| Instruction Counter: [%2d]     |\n", lmc.instructionCounter);
    printf("| Flags:                        |\n");
    printf("|   Negative Flag: %d            |\n", lmc.negativeFlag);
    printf("|   Zero Flag %d                 |\n", lmc.zeroFlag);
    printf("+-------------------------------+\n");
}

void printMailboxes(){
    printf("\nMemory Contents [mailbox:data]");
    for(int i = 0; i < 100; i++){
        if(i % 10 == 0){
            printf("\n");
        }
        printf("[%2d:%3d] ", i, lmc.mailboxes[i]);
    }
    printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
}

