#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILES 100
#define CONTENT_SIZE 1024
int createFile(char filename[]);
int openFile(char filename[]);
int writeFile(char filename[], char buf[]);
int readFile(char filename[]);
int searchFile(char filename[]);
int closeFile(char filename[]);
int shuffle(int index);
int reset(int index);

int count = 0; //number of open files (in array)

typedef struct {
    char filename[48];
    char content[CONTENT_SIZE];
    int isOpen;
    int fileExist;
} File;

File our_system[MAX_FILES];

int createFile(char filename[]) {
    if (count >= MAX_FILES) { //full array
	return 1;
    }
    if (searchFile(filename) != -1) { //existing name
	return 2;
    }

    //create new file
    strcpy(our_system[count].filename, filename);
    memset(our_system[count].content, 0, CONTENT_SIZE);
    our_system[count].isOpen = 1;
    our_system[count].fileExist = 1;

    count++;
    return 0; //should not reach here unless there is an error.
}

int openFile(char filename[]) {
    int index = searchFile(filename); //search for file index in array
    if (index == -1) {
	return 1;
    }
    if (our_system[index].isOpen == 1) {
        return 2;
    }
    
    our_system[index].isOpen = 1;
    return 0;
}

int writeFile(char filename[], char buf[]) {
    int index = searchFile(filename); //search for file index in array
    if (index == -1) {
	return 1;
    }
    if (our_system[index].isOpen != 1) { //file is not open
    	return 2;
    }
    strncpy(our_system[index].content, buf, CONTENT_SIZE - 1); //do we want to add new line
    return 0;
}

int readFile(char filename[]) {
    int index = searchFile(filename); //search for file index in array
    if (index == -1) {
	return 1;
    }
    if (our_system[index].isOpen != 1) { //file is not open
	return 2;
    }
    
    printf("String read: \n%s\n", our_system[index].content);
    return 0;
}

int searchFile(char filename[]) {
    int index = 0;
    while (index < count) {
	if (our_system[index].fileExist && strcmp(our_system[index].filename, filename) == 0) {
	    return index;
	}
	index++;
    }
    
    return -1;
}

int closeFile(char filename[]) {
    int index = searchFile(filename);
    if (index == -1) {
	return 1;
    }
    if (our_system[index].isOpen == 0) {
        return 2;
    }
    
    our_system[index].isOpen = 0;
    
    return 0;
}

int deleteFile(char filename[]) {
    int index = searchFile(filename);

    if (index == -1) {
	return 1;
    }
    
    shuffle(index);
    count--;

    return 0;
}

int shuffle(int index) {
    our_system[index] = our_system[count-1];
    reset(count);
    return 0;
}

int reset(int index) {
    strcpy(our_system[index].filename, "");
    memset(our_system[index].content, 0, CONTENT_SIZE); //to make sure evrything is zeroed out
    our_system[index].isOpen = -1;
    our_system[index].fileExist = 0;
    return 0;
}

int main() {
    int choice;
    int result;
    char filename[48];
    
    //initialize system
    int i;
    for (i = 0; i < MAX_FILES; i++) {
	reset(i);
    }

    while (1) {
        printf("\n--- File Manager ---\n1. Create File\n2. Open\n3. Write\n4. Read\n5. Search\n6. Close\n7. Delete\n8. Exit\nChoice: ");
        scanf(" %d", &choice);
	if (choice >= 1 && choice <=7) {
	     printf("Enter file name:\n");
	     //fgets(filename, sizeof(filename), stdin);
	     scanf(" %s", filename);
	}

        switch (choice) {
            case 1:
		result = createFile(filename);
		if (result == 0) {
		    printf("File created successfully.\n");
		} else if (result == 1) {
		    printf("File system is full. Cannot create a new file.\n");
		} else if (result == 2) {
		    printf("This file already exists in the file system. Why are you trying to make files with the same name. YOU'LL ONLY GET CONFUSED!!!\n");
		} else {
		    printf("Error! How did we get here?\n");
		}
		break;
	    case 2:
		result = openFile(filename);
		if (result == 0) {
		    printf("This file has been reopened.\n");
		} else if (result == 1) {
		    printf("This file does not exist in the file system. Why are you trying to reopen a file that does not exist ;-;\n");
		} else if (result == 2) {
		    printf("This file is not closed. Why are you trying to open a file that is already open ;-;\n");
		} else {
		    printf("Error! How did we get here?\n");
		}
		break;
	    case 3:
		printf("What to write into this file?\n");
		char buf[200];
		//fgets(buf, sizeof(buf), stdin);
		scanf(" %[^\n]", buf);
		result = writeFile(filename, buf);
		if (result == 0) {
		    printf("This file has been written into.\n");
		} else if (result == 1) {
		    printf("This file does not exist in the file system. Why are you trying to write to an inexistent file ;-;\n");
		} else if (result == 2) {
		    printf("This file is not open. You cannot write into a closed file...\n");
		} else {
		    printf("Error! How did we get here?\n");
		}
		break;
	    case 4:
		result = readFile(filename);
		if (result == 0) {
		    printf("This file has been read from.\n");
		} else if (result == 1) {
		    printf("This file does not exist in the file system. Why are you trying to read from an inexistent file ;-;\n");
		} else if (result == 2) {
		    printf("This file is not open. You cannot read from a closed file...\n");
		} else if (result == -1) {
		    printf("Unable to read file...");	    
		} else {
		    printf("Error! How did we get here?\n");
		}
		break;
            case 5:
		result = searchFile(filename);
		if (result == -1) {
		    printf("This file does not exist in the file system.\n");
		} else {
		    printf("This file exists in the file system.\n");
		}
		break;
            case 6:
		result = closeFile(filename);
		if (result == 0) {
		    printf("This file has been closed.\n");
		} else if (result == 1) {
		    printf("This file does not exist in the file system. Why are you trying to close a file that does not exist ;-;\n");
		} else if (result == 2) {
		    printf("This file is not open. Why are you trying to close a file that is not open ;-;\n");
		} else {
		    printf("Error! How did we get here?\n");
		}
		break;
	    case 7:
		result = deleteFile(filename);
		if (result == 0) {
		    printf("This file has been deleted.\n");
		} else if (result == 1) {
		    printf("This file does not exist in the file system. Why are you trying to delete a file that does not exist ;-;\n");
		}
		break;
	    case 8:
		exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

