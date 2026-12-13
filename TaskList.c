#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h> 
#include <strings.h>

#ifdef _WIN32

	#include <windows.h> // Required for Sleep() on Windows 

#endif

#define MAX_STORAGE 50
#define MAX_CHARACTERS 300

// Definimos los códigos ANSI como macros para poder usarlos como LOCATE.
//=======================================================================

#define CLEAR_SCREEN "\033[2J"
#define RESET_CURSOR "\033[H"
#define COLOR_RESET  "\033[0m"
#define COLOR_BOLD   "\033[1m"
#define COLOR_BLUE   "\033[34m"

// Estilos

#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define UNDERLINE   "\033[4m"

// Colores Estándar

#define BLACK       "\033[30m"
#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"

// Colores Brillantes (se ven mejor en muchas consolas modernas)

#define B_BLACK     "\033[90m"
#define B_RED       "\033[91m"
#define B_GREEN     "\033[92m"
#define B_YELLOW    "\033[93m"
#define B_BLUE      "\033[94m"
#define B_MAGENTA   "\033[95m"
#define B_CYAN      "\033[96m"
#define B_WHITE     "\033[97m"

// Colores de fondo.....

#define BG_BLACK    "\033[40m"
#define BG_RED      "\033[41m"
#define BG_GREEN    "\033[42m"
#define BG_YELLOW   "\033[43m"
#define BG_BLUE     "\033[44m"
#define BG_MAGENTA  "\033[45m"
#define BG_CYAN     "\033[46m"
#define BG_WHITE    "\033[47m"

//======================================================================

void locate();
void clean_screen();

// --- CONFIGURACIÓN CLOUDFLARE ---
//const char *CF_API_TOKEN = "##########################";
//const char *CF_ACCOUNT_ID = "########################";
//const char *CF_NAMESPACE_ID = "#####################";
//const char *CF_KEY_NAME = "#######################";

FILE *fptr; // Declares the file pointer globally

char TaskNote [MAX_STORAGE][MAX_CHARACTERS];

//STATUS 0: GENERAL | STATUS 1: DONE | STATUS 2: PRIORITY | STATUS 3: RECYCLE BIN
unsigned char TaskStatus[MAX_STORAGE]; 


int TaskNumber = 0;
int Opcion = 0;
char input;
char UserInput0[50];
int Language = 0; // 0 English, 1 Spanish

//Functions

void AddTask();
void PrintNotes();
void MainMenu();
void PrintLeftMenu();
void ClearScreen();
void WaitKey();
void FlushBuffer();
void CheckFile();
void SaveData();
void Load();
void MarkAsDone();
void DeleteTask();
void DeleteFiles();
void DeleteAllTasks();
void MarkAsPriority();
void ShowDate();
void RecycleBin();
void ShowVariables();
void SleepOneSec();

int ReadTaskOrExitCommand(int col, int row);

int main() {
		
		CheckFile();
		MainMenu();
			
	}
	
void RecycleBin() {
	
	RecycleBinIni:
	
	ClearScreen();

	// Dibujamos una especie de interfaz
		
	locate(2, 1);
	printf(COLOR_BOLD BG_GREEN WHITE "=== GESTOR DE TAREAS v0.2 ===" COLOR_RESET);
	
	//ClearScreen();

	locate(1, 3);	
	printf(BOLD GREEN "1. Delete a Task");
	printf("\n2. Empty Recycle Bin");
	printf("\n7. Exit");
	
	int LinesAdded = 1;
	
	printf(RESET_CURSOR);	
	locate (40, LinesAdded);
			
	printf(BG_BLUE WHITE "RECYCLE BIN:");
	printf(COLOR_RESET);
	
	LinesAdded = 3;
	
	for (int i = 0; i < MAX_STORAGE; i ++){

		if (strcmp(TaskNote[i], "") != 0) {
				
			locate (40, (LinesAdded));
			
			if (TaskStatus[i] == 3) {
				
				printf(WHITE "[%d] %s", i, TaskNote[i]);
				LinesAdded ++;
			
			}
		
		}
	
	}
		
		locate(1, 11);
		printf(B_GREEN "Choose an option: ");
		scanf("%d", &Opcion);
		
		switch (Opcion) {
			
			case 1: 
			
				//======================================================================
	
				locate (1, 11);
				printf(GREEN "Write task number >> ");
				scanf("%d", &Opcion);
		
				if (Opcion <= MAX_STORAGE && TaskStatus[Opcion] == 3) {
			
					strcpy(TaskNote[Opcion], "");
					TaskStatus[Opcion] = 0;
					TaskNumber --;
			
					printf("\nTask %d was eliminated from RECYCLE BIN.", Opcion);
					SaveData();
					SleepOneSec();
					
				} else { 
					
					locate (1, 12); 
					printf(GREEN "[X] Invalid Entry!");
					WaitKey();
				
				}
					
				break;
			
			case 2:
			
				printf("\n");
				printf ("Are you sure you want to empty the recycle bin? \n");
				printf("Write YES to confirm the action: ");
				scanf("%4s", UserInput0);
							
				if (strcasecmp(UserInput0, "YES") == 0) {
					
					for (int i = 0; i < MAX_STORAGE; i++) {
						
						if (TaskStatus[i] == 3) {
						
							strcpy(TaskNote[i], "");
							TaskStatus[i] = 0;
							TaskNumber --;
						
						}
								
					}
					
					printf("\n");
					printf("The recycle bin has been emptied. ");
					SleepOneSec();
					SaveData();
					return;
					
				} else {
						
					printf("\n"); 
					printf("The action ha been canceled...");
						
					}
				
				WaitKey();
				break;
			
			case 7: 
			
				break;
				
			default:
			
					goto RecycleBinIni;
					break;					
			
			}
	
	if (Opcion != 7) {goto RecycleBinIni;}

}
	

void ShowDate() {
	
	//https://www.w3schools.com/c/c_date_time.php
	
	time_t now = time(NULL);         // Get current time
	struct tm *t = localtime(&now);  // Convert to local time structure
	
	locate (111, 1);
	
	switch (Language) {
		
		case 0:
		
			printf(WHITE "%d/", t->tm_mon + 1);
			printf(WHITE "%d/", t->tm_mday);
			printf(WHITE "%d", t->tm_year + 1900);
			break;

		case 1:

			printf(WHITE "%d/", t->tm_mday);		
			printf(WHITE "%d/", t->tm_mon + 1);
			printf(WHITE "%d", t->tm_year + 1900);
			break;
		
	}
	
	//printf("Year: %d\n", t->tm_year + 1900);  // Add 1900 to get the actual year
	//printf("Month: %d\n", t->tm_mon + 1);     // Months are numbered from 0 to 11, so add 1 to match real month numbers (1-12)
	//printf("Day: %d\n", t->tm_mday);
	//printf("Hour: %d\n", t->tm_hour);
	//printf("Minute: %d\n", t->tm_min);
	//printf("Second: %d\n", t->tm_sec);
	
	return; 
		
	}
	
void DeleteTask() {
	
	DeleteTaskIni:
	
	ClearScreen();
	PrintLeftMenu();
	ShowDate();
	
	locate(1, 12);	
	printf(WHITE "Type 'OK', 'DONE' or \n'END' to finish and go \nback to the previous \nsection.");
	
	int LinesAdded = 1;	
	printf(RESET_CURSOR);	
	
	Opcion = 0;
	
	locate (40, LinesAdded);
	
	printf(BG_RED WHITE "DO THIS FIRST:");
	printf(COLOR_RESET);
	
	LinesAdded = LinesAdded + 2;
	
	for (int i = 0; i < MAX_STORAGE; i ++){
		
		if (strcmp(TaskNote[i], "") != 0) {
			
			locate (40, LinesAdded);
			
			if (TaskStatus[i] == 2) {
				
				printf(WHITE "[%d] %s", i, TaskNote[i]);
				LinesAdded ++;
				
			}
			
		}
	
	}
	
	LinesAdded = LinesAdded + 1;

	locate (40, LinesAdded);
	printf(BG_BLUE WHITE "OTHER GENERAL TASKS:");
	printf(COLOR_RESET);
	
	LinesAdded = LinesAdded + 2;

	
	for (int i = 0; i < MAX_STORAGE; i ++){
		
		if (strcmp(TaskNote[i], "") != 0) {
			
			locate (40, LinesAdded);
			
			if (TaskStatus[i] == 0) {
				
				printf(WHITE "[%d] %s", i, TaskNote[i]);
				LinesAdded++;
				
				}	
		
		}
		
	}
	
	LinesAdded = LinesAdded + 1;
	
	locate (40, LinesAdded);
	printf(BG_CYAN WHITE "DONE AND FINISHED:");
	printf(COLOR_RESET);

	LinesAdded = LinesAdded + 2;
	
	for (int i = 0; i < MAX_STORAGE; i ++){
		
		if (strcmp(TaskNote[i], "") != 0) {
			
			locate (40, LinesAdded);
			
			if (TaskStatus[i] == 1) {
				
				printf(WHITE "[%d] %s", i, TaskNote[i]);
				LinesAdded++;
				
				}	
		
		}
		
	}

//==================================================================
//==================================================================
	
	int result = ReadTaskOrExitCommand(40, 1 + LinesAdded);

	if (result == -1) {
	
		return;
	}

	if (result == -2) {
	
		locate(40, 2 + LinesAdded);
		printf("[X] Invalid task number or command!");
		SleepOneSec();
		goto DeleteTaskIni;
	
	}

	Opcion = result;

	if (strcmp(TaskNote[Opcion], "") != 0 && TaskStatus[Opcion] != 3) {
	
		TaskStatus[Opcion] = 3;
		locate(40, 2 + LinesAdded);
		printf("Task %d was sent to the RECYCLE BIN.", Opcion);
		SleepOneSec();
		SaveData();
	
	} else {
	
		locate(40, 2 + LinesAdded);
		printf("[X] Invalid task number!");
		SleepOneSec();
	
	}

	goto DeleteTaskIni;
	return;
	
}
	
	
void MainMenu() {
	
	int loop1 = 0;
	
	do {
		
		ClearScreen();
		ShowDate();
		
		if (TaskNumber < 0) {TaskNumber = 0;}
		
		// Dibujamos una especie de interfaz
		
		locate(2, 1);
		printf(COLOR_BOLD BG_GREEN WHITE "=== FG TaskList v0.3 ===" COLOR_RESET);
	
		//ClearScreen();

		locate(1, 3);	
		printf(BOLD GREEN "1. Add Task");
		printf("\n2. Delete Task");
		printf("\n3. Mark as Done");
		printf("\n4. Mark as a Priority");
		printf("\n5. Delete all Tasks");
		printf("\n6. Delete Files");
		printf("\n7. Recycle Bin");
		printf("\n8. Exit");
		
		PrintNotes();
		
		locate(1, 11);
		printf(B_GREEN "\nChoose an option: ");
		scanf("%d", &Opcion);
		
		switch (Opcion) {
			
			case 1:
				
				AddTask();				
				break;
				
			case 2:
			
				DeleteTask();
				break;
			
			case 3:
			
				MarkAsDone();
				break;
			
			case 4:
			
				MarkAsPriority();
				break;
				
			case 5:
			
				DeleteAllTasks();
				break;
				
			case 6:
			
				DeleteFiles();
				break;
				
			case 7:
			
				RecycleBin();
				break;
			
			case 8:
				
				printf("Ending program...\n");
				printf(COLOR_RESET);	
				ClearScreen();
				loop1 = 7;
				break;
				
			case 555:
			
				ShowVariables();
				break;
			
			default:
				
				printf("\nInsert one of the options above.");
				WaitKey();
				break;			
			
			}
				
	} while (loop1 != 7);
	
	}
	
//CLS Function

void ClearScreen() {

//printf(CLEAR_SCREEN RESET_CURSOR);

#ifdef _WIN32
    
    //Windows
	system("cls");

#else
    
	//Unix-like systems
	system("clear");

#endif

}
	
void AddTask() {
	
	FlushBuffer();
	
	if (TaskNumber != MAX_STORAGE) {
		
		printf("Task: ");
		
		// Lee hasta 100 caracteres o hasta el salto de línea
		fgets(TaskNote[TaskNumber], MAX_CHARACTERS, stdin);

		if (strcmp(TaskNote[TaskNumber], "") != 0) {
		
			TaskStatus[TaskNumber] = 0;
			SaveData();
			TaskNumber ++;
				
		}
	
	} else {
		
		printf(BG_BLUE WHITE "\nMAXIMUM STORAGE LIMIT! Delete some \ntasks in order to continue adding  \nnew ones."); 
		WaitKey();
		printf(COLOR_RESET);
		
		}	
	
    return;
		
	}
	
void PrintNotes() {
	
	int LinesAdded = 1;
	
	printf(RESET_CURSOR);	
	locate (40, LinesAdded);
			
	printf(BG_RED WHITE "DO THIS FIRST:");
	printf(COLOR_RESET);
	
	LinesAdded = LinesAdded + 2;
	
	for (int i = 0; i < MAX_STORAGE; i ++){

		if (strcmp(TaskNote[i], "") != 0) {
				
			locate (40, (LinesAdded));
			
			if (TaskStatus[i] == 2) {
				
				printf(WHITE "[!] %s", TaskNote[i]); 
				LinesAdded ++;
			
			}
		
		}
	
	}
	
	LinesAdded = LinesAdded + 1;
	locate (40, LinesAdded);
	
	printf(BG_BLUE WHITE "OTHER GENERAL TASKS:");
	printf(COLOR_RESET);
	
	LinesAdded = LinesAdded + 2;	
	
	for (int i = 0; i < MAX_STORAGE; i ++){
		
		if (strcmp(TaskNote[i], "") != 0) {
			
			locate (40, LinesAdded);
			
			if (TaskStatus[i] == 0) {
				
				printf(WHITE "* %s", TaskNote[i]);
				LinesAdded ++;	
			
			}
			
		}
	
	}	
	
	LinesAdded = LinesAdded + 1;
	locate (40, LinesAdded);
	
	printf(BG_CYAN WHITE "DONE AND FINISHED:");
	printf(COLOR_RESET);
	
	LinesAdded = LinesAdded + 2;
	
	for (int i = 0; i < MAX_STORAGE; i ++){
		
		if (strcmp(TaskNote[i], "") != 0) {

			locate (40, LinesAdded);
			
			if (TaskStatus[i] == 1) {
				
				printf(WHITE "[OK] %s", TaskNote[i]);
				LinesAdded++;
			
			}
		
		}
	
	}
	
	return;
	
}

void WaitKey() {
	
	// Loop until a key is pressed
	
	printf(BG_BLACK GREEN "\n\nInput 0 and press enter to continue.");
			
	do {
			
		input = getchar();
		
	} while (input == '\n'); // Ignore newline characters

	//printf("\n Key '%c' pressed. Program continues...\n", input);

	return;

}

void FlushBuffer() {
	
    int c; // Declaramos una variable para guardar temporalmente cada carácter
    while ((c = getchar()) != '\n' && c != EOF);
    
    return;
    
	//int c;: Usamos un int en lugar de un char porque la constante EOF (End Of File) suele ser -1, y un 
	//int puede representarlo correctamente.
	//getchar(): Esta función lee el siguiente carácter disponible en el búfer de entrada.
	
	//while (...): Es un bucle que se repite una y otra vez con una condición doble:
		//(c = getchar()) != '\n': "Sigue leyendo y guardando caracteres mientras lo que leas no sea un salto de línea". 
	//Es decir, limpia todo lo que el usuario escribió de más.
	
	//&& c != EOF: "Y también detente si llegas al final del archivo o hay un error". Esto evita que el bucle sea infinito 
	//si no hay más datos. 
	
	//; (punto y coma al final): Nota que el while no tiene cuerpo { }. Esto significa: "No hagas nada, solo sigue leyendo 
	//caracteres hasta que se cumpla la condición de parada".
	
}

void CheckFile() {
	
	//==================================================================
	// CREATES DATA FILE (IF IT DOESN'T EXIST)

	const char * filename = "TaskList.dat";

	// Check if the file exists

	if (access(filename, F_OK) != -1) {
		
		Load();
		
	} else {
			
			// File doesn't exist, create a new file
			
			fptr = fopen(filename, "w+");
			printf("File does not exist. New file created. \n");
			SleepOneSec();
			fclose(fptr);
		
		}

	// Check if the file was opened successfully
	if (fptr == NULL) 

	{
		
		printf("Error opening the file.\n");
		SleepOneSec();
		return; // indicate an error to the operating system

	}

	// Close the file
	//fclose(fptr);

	//==================================================================
	
	return;
	
}

void SaveData() {
	
	printf("\nSaving...");
	
	// Save the variable to a file
	fptr = fopen("TaskList.dat", "w+");
	
	if (fptr == NULL) {
		
		printf("Error opening file!\n");
		SleepOneSec();
		return;
	}

    // Write variables to the file
    //==================================================================
    
    // Config variables
    //=================
    
    fprintf(fptr, "%d\n", TaskNumber);
    
    // Values and Prices
    //=================

	for (int i = 0; i < MAX_STORAGE; i++) {
		fprintf(fptr, "%u ", TaskStatus[i]);
	}
	fprintf(fptr, "\n"); // <--- para que las tareas empiecen en una línea nueva	
	
	for (int i = 0; i < MAX_STORAGE; i++) {
		char cleanNote[MAX_CHARACTERS];
		strncpy(cleanNote, TaskNote[i], MAX_CHARACTERS);
		cleanNote[MAX_CHARACTERS - 1] = '\0';
		cleanNote[strcspn(cleanNote, "\r\n")] = '\0';
		fprintf(fptr, "%s\n", cleanNote);
	}
	    
	fclose(fptr);
	
}
	
// LOAD Function
void Load() {
	
	printf("Loading...");
	
	fptr = fopen("TaskList.dat", "r");
	
    // Load the variable from the file
	
	if (fptr == NULL) {
		
		printf("Error opening file!\n");
		SleepOneSec();
    	return;

	}
		
    // Read variables from the file
    //==================================================================
    
    // Config variables
    //=================

    if (fscanf(fptr, "%d", &TaskNumber) != 1) {
    	TaskNumber = 0;
    }
  
    // Tasks, TO DO list.
    //==================  

   	for (int i = 0; i < MAX_STORAGE; i++) {
   		if (fscanf(fptr, "%hhu", &TaskStatus[i]) != 1) {
   			TaskStatus[i] = 0;
   		}
   	} 
   	
   	// Consume todo lo que quede hasta el salto de línea tras los estados
   	int ch;
   	while ((ch = fgetc(fptr)) != '\n' && ch != EOF) {}
   	   		
   	for (int i = 0; i < MAX_STORAGE; i++) {
   		if (fgets(TaskNote[i], MAX_CHARACTERS, fptr) != NULL) {
   			TaskNote[i][strcspn(TaskNote[i], "\r\n")] = '\0';
   		} else {
   			TaskNote[i][0] = '\0';
   		}
   	}

	fclose(fptr);
	ClearScreen();
	    
}

void MarkAsDone() {
	
	MarkAsDoneIni:
	
	ClearScreen();
	PrintLeftMenu();
	ShowDate();
	
	locate(1, 13);	
	printf(WHITE "Type 'OK', 'DONE' or \n'END' to finish and go \nback to the previous \nsection.");
	
	int LinesAdded = 1;	
	printf(RESET_CURSOR);	
	
	Opcion = 0;
	
	locate (40, LinesAdded);
	
	printf(BG_RED WHITE "DO THIS FIRST:");
	printf(COLOR_RESET);
	
	LinesAdded = LinesAdded + 2;
	
	for (int i = 0; i < MAX_STORAGE; i ++){
		
		if (strcmp(TaskNote[i], "") != 0) {
			
			locate (40, LinesAdded);
			
			if (TaskStatus[i] == 2) {
				
				printf(WHITE "[%d] %s", i, TaskNote[i]);
				LinesAdded ++;
				
			}
			
		}
	
	}
	
	LinesAdded = LinesAdded + 1;

	locate (40, LinesAdded);
	printf(BG_BLUE WHITE "OTHER GENERAL TASKS:");
	printf(COLOR_RESET);
	
	LinesAdded = LinesAdded + 2;

	
	for (int i = 0; i < MAX_STORAGE; i ++){
		
		if (strcmp(TaskNote[i], "") != 0) {
			
			locate (40, LinesAdded);
			
			if (TaskStatus[i] == 0) {
				
				printf(WHITE "[%d] %s", i, TaskNote[i]);
				LinesAdded++;
				
				}	
		
		}
		
	}
		
	int result = ReadTaskOrExitCommand(40, 1 + LinesAdded);

	if (result == -1) {
	
		return;
	}

	if (result == -2) {
	
		locate(40, 2 + LinesAdded);
		printf("[X] Invalid task number or command!");
		WaitKey();
		goto MarkAsDoneIni;
	
	}

	Opcion = result;

	if (strcmp(TaskNote[Opcion], "") != 0 && TaskStatus[Opcion] != 3) {
	
		TaskStatus[Opcion] = 1; // STATUS 1 means DONE.
		locate(40, 2 + LinesAdded);
		printf("Task %d marked as finished.", Opcion);
		SleepOneSec();
		SaveData();
	
	} else {
	
		locate(40, 2 + LinesAdded);
		printf("[X] Invalid task number!");
		WaitKey();
	
	}

	goto MarkAsDoneIni;
		
}
	
void DeleteFiles() {
	
	printf("\n");
	printf ("Are you sure you want to delete all DATA FILES? \n");
	printf("Write YES to confirm the action: ");
	scanf("%4s", UserInput0);
				
	if (strcasecmp(UserInput0, "YES") == 0) {
		
		#ifdef _WIN32
	
			system("del TaskList.dat");

		#else
	
			system("rm TaskList.dat");  // Comando para Linux/Unix/macOS

		#endif
		
		for (int i = 0; i < MAX_STORAGE; i++) { //BORRA TODAS LAS TAREAS QUE FUERON CARGADAS.
			
			strcpy(TaskNote[i], "");
			TaskStatus[i] = 0;
					
		}
		
		printf("\n");
		printf("All DATA FILES have been deleted. ");
		printf("\n");
			
	} else {
			
		printf("\n"); 
		printf("The action ha been canceled... ");
			
		}
	
	WaitKey();
	CheckFile();
	
	return;
	
}

void DeleteAllTasks() {
		
	printf("\n");
	printf ("Are you sure you want to delete all the information stored? \n");
	printf("Write YES to confirm the action: ");
	scanf("%4s", asdUserInput0);
				
	if (strcasecmp(UserInput0, "YES") == 0) {
		
		for (int i = 0; i < MAX_STORAGE; i++) {
			
			strcpy(TaskNote[i], "");
			TaskStatus[i] = 0;
					
		}
		
		printf("\n");
		printf("All tasks have been deleted. ");
		printf("\n");
		
		TaskNumber = 0;
		
	} else {
			
		printf("\n"); 
		printf("The action ha been canceled... ");
			
		}
	
	WaitKey();
	return;
		
}

void MarkAsPriority() {
	
	MarkAsPriorityIni:
	
	ClearScreen();
	PrintLeftMenu();
	ShowDate();
	
	locate(1, 13);	
	printf(WHITE "Type 'OK', 'DONE' or \n'END' to finish and go \nback to the previous \nsection.");
	
	//==================================================================
	
	int LinesAdded;
	
	LinesAdded = 1;
	locate (40, LinesAdded);
	
	printf(BG_BLUE WHITE "OTHER GENERAL TASKS:");
	printf(COLOR_RESET);
	
	LinesAdded = LinesAdded + 2;	
	
	for (int i = 0; i < MAX_STORAGE; i ++){
		
		if (strcmp(TaskNote[i], "") != 0) {
			
			locate (40, LinesAdded);
			
			if (TaskStatus[i] == 0) {
				
				printf(WHITE "[%d] %s", i, TaskNote[i]);
				LinesAdded ++;	
			
			}
			
		}
	
	}
	
	//==================================================================
	
	int result = ReadTaskOrExitCommand(40, 1 + LinesAdded);

	if (result == -1) {
	
		return;
	
	}

	if (result == -2) {
	
		locate(40, 2 + LinesAdded);
		printf("[X] Invalid task number or command!");
		SleepOneSec();
		goto MarkAsPriorityIni;
	
	}

	Opcion = result;

	if (strcmp(TaskNote[Opcion], "") != 0 && TaskStatus[Opcion] == 0) {
		
		if (Opcion < MAX_STORAGE) {
		
			TaskStatus[Opcion] = 2; // STATUS 2 means PRIORITY.
			locate(40, 2 + LinesAdded);
			printf("Task %d marked as important and a priority.", Opcion);
			SleepOneSec();
			SaveData();
		
		}
	
	} else {
	
		locate(40, 2 + LinesAdded);
		printf("[X] Invalid task number!");
		SleepOneSec();
	
	}
	
	goto MarkAsPriorityIni;
	return;
	
	}
	
// Nuestra función LOCATE multiplataforma
// Nota: En ANSI es (Fila, Columna)

void locate(int x, int y) {
	
    printf("\033[%d;%dH", y, x);

}

void clean_screen() {
	
    printf(CLEAR_SCREEN);
    printf(RESET_CURSOR);
    
}

void PrintLeftMenu() {
	
	ClearScreen();

	// Dibujamos una especie de interfaz
		
	locate(2, 1);
	printf(COLOR_BOLD BG_GREEN WHITE "=== GESTOR DE TAREAS v0.2 ===" COLOR_RESET);
	
	//ClearScreen();

	locate(1, 3);	
	printf(BOLD GREEN "1. Add Task");
	printf("\n2. Delete Task");
	printf("\n3. Mark as Done");
	printf("\n4. Mark as a Priority");
	printf("\n5. Delete all Tasks");
	printf("\n6. Delete Files");
	printf("\n7. Recycle Bin");
	printf("\n8. Exit");
	
	}

//SEGUIR CON ESTOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
	
void ShowVariables() {
	
	printf("\n\nMAX_STORAGE: %d", MAX_STORAGE);
	printf("\nTaskNumber: %d", TaskNumber);
	WaitKey();	
	
	}
	
void SleepOneSec() {
	
#ifdef _WIN32

    Sleep(700); // 700 ms

#else

	fflush(stdout);
	struct timespec ts = {0, 700000000L}; // 0 segundos, 700 ms en nanosegundos
	nanosleep(&ts, NULL);

#endif

}

int ReadTaskOrExitCommand(int col, int row) {
    
    char entry[32];    
    locate(col, row);
    printf("Write task number >> ");

    if (scanf("%31s", entry) != 1) {
        FlushBuffer();
        return -2;
    }

    if (strcasecmp(entry, "ok") == 0 ||
        strcasecmp(entry, "done") == 0 ||
        strcasecmp(entry, "end") == 0) {
        return -1;
    }

    char *endPtr = NULL;
    long num = strtol(entry, &endPtr, 10);

    if (*endPtr != '\0' || num < 0 || num >= MAX_STORAGE) {
        return -2;
    }

    return (int)num;
}

//NOTES

//TO DO
//=====

// - Que se puedan manejar funciones del programa a traves de comandos.
// - Apartado de HELP en donde se presente la lista de comandos.
// - Que se puedan volver a marcar tareas HECHAS como tareas NO REALIZADAS.
// - Agregar apartado "About Task List".
// - Que se pueda poner el programa en español.
// - Agregar apartado en donde se puedan ver los valores de las variables 
//   del programa, en donde se vea la capacidad de memoria del sistema, cantidad de
//   tareas guardadas, etc. 
// - Agregar automaticamente fecha y hora a las tareas.
// - Que se puedan restaurar tareas de la papelera de reciclage.
// - Que se puedan editar las tareas.
// - Sistema de TAGS para organizar las tareas.
// - Todavía hay un BUG en la carga de los datos.
// - Que se puedan clasificar las tareas en nivel de prioridad 1, 2 y 3.

//======================================================================

// Version 0.3
//============

// * Mejora general en los espacios y en la presentación de lista de tareas.

// * Refinada MarkAsPriority(): corregido límite de índice (< MAX_STORAGE), eliminado
//   llamado duplicado a SaveData() y validado TaskStatus == 0 para marcar solo tareas generales.
//   Actualizada MarkAsPriority() para usar ReadTaskOrExitCommand() y SleepOneSec(),
//   con validación de límites (< MAX_STORAGE), estado general (TaskStatus == 0) y
//   guardado único en SaveData().

// * Cuando hay muchas tareas no se ve el titulo de "Marked as DONE" (bug). REPARADO.

// * Menos errores al escribir: se valida mejor el número de tarea y el rango disponible, evitando que
//   entradas inválidas rompan el flujo o guarden cambios por error.
// * Guardado automático al vaciar la papelera: vaciar las tareas eliminadas ahora guarda el cambio
//   de inmediato en el archivo de datos.

// * Agregada función ReadTaskOrExitCommand(int col, int row) para centralizar la lectura de índices válidos
//   y comandos de salida ("ok", "done", "end") con strcasecmp y strtol.
// * Salida rápida y uniforme: ahora puedes escribir "ok", "done" o "end" (en mayúsculas o minúsculas)
//   para volver atrás al marcar tareas como hechas o al borrarlas, con recordatorio visible en pantalla.

// * Agregada función SleepOneSec() multiplataforma (Sleep() en Windows, fflush + sleep() en POSIX) para
//   mostrar confirmaciones sin bloquear el flujo como WaitKey().
// * Pausas más ágiles y fluidas: las confirmaciones ahora esperan 0.7 segundos en vez de pedir pulsar
//   una tecla cada vez, manteniendo el mismo tiempo tanto en Windows como en Linux/macOS.

// * Interfaz más prolija y segura: se muestra la fecha en más pantallas, se actualizó el título a v0.3
//   y se evita que el contador de tareas baje de cero.

// * Guardado y carga más confiables: se corrigió el desfase al leer y guardar notas para que las tareas
//   no se corran o mezclen al abrir el programa.

// * Actualizada MarkAsDone() para usar ReadTaskOrExitCommand() y SleepOneSec(), validando tareas activas
//   (TaskStatus != 3) y evitando guardar cuando la entrada es inválida.
// * Incluidas las cabeceras <stdlib.h> y <strings.h> para dar soporte explícito a strtol() y strcasecmp().
// * Corregido bug en SaveData() y Load(): drenaje completo del salto de línea tras leer estados y 
//   limpieza de '\r\n' con strcspn para evitar desfase de datos al cargar.
// * Validación estricta de límites de arreglo (0 a MAX_STORAGE - 1) en DeleteTask() para evitar accesos fuera de rango.
// * Verificación de tareas existentes y estado activo (TaskStatus != 3) antes de enviar a la papelera de reciclaje en 
//   DeleteTask().

// * Validación de entrada numérica en scanf() con limpieza de búfer mediante FlushBuffer() en DeleteTask().
// * Guardado condicional en SaveData() ejecutado únicamente cuando la operación sobre la tarea es válida.

// Version 0.2
//============

// * Agregar FECHA en la parte superior del programa.
// * Optimized Memory: Switched TaskStatus from 'int' to 'unsigned char' (75% RAM savings per status).
// * Processing Efficiency: Removed system() calls, replaced with direct ANSI escape sequences for instant UI rendering.
// * Robust Persistence: Implemented safe loading with '%hhu' and manual buffer clearing (fgetc) to prevent data corruption.
// * Enhanced Data Structure: Added space-separated saving to ensure reliable data parsing during file loading.
// * Memory Safety: Fixed array boundary conditions (Off-by-one errors) in all deletion and clearing functions.
// * Advanced ANSI UI: Added a full suite of macros for professional colors (B_RED, BG_GREEN, etc.) and styles (BOLD, UNDERLINE).
// * Visual Categorization: Tasks are now dynamically filtered into three distinct blocks: "PRIORITY", "GENERAL", and "DONE".
// * Non-Linear Rendering: Utilized coordinate-based positioning (locate function) to create a multi-column dashboard layout.
// * Visual Feedback System: Implemented status-specific prefixes ([!], *, [OK]) and color coding for better task tracking.
// * Cross-Platform Compatibility: Fully portable terminal handling for modern Windows, Linux, and macOS environments.
// * Avisar cuando se alcance el limite de almacenamiento de tareas. [OK]
// - Nuevo nombre para el programa podría ser "FG TaskList".
// - Hacer una papelera de reciclage en donde se puedan almacenar tareas borradas.[OK]
// - Que se pueda vaciar la papelera de reciclage.[OK]
// - Extender limite de almacenamiento de tareas. EXTENDIDO A 50 TAREAS [OK]

// Version 0.1
//============

// * Add Task function added.
// * Print Notes function added.
// * MAX_STORAGE and MAX_CHARACTERS constants added.
// * Basic program structure created.
// * Data File creation (CheckFile Function).
// * Saving and Loading of text [tasks] and variables on SaveData and Load functions.
// * Useful functions ClearScreen(), WaitKey(), FlushBuffer(), etc.
// * Delete ALL tasks function added.
// * Delete DATA FILE function added.
// * Mark tasks as finished.


