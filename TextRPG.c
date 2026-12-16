#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int RandomNumber(int value); // Función para encontrar valores aleatorios. 
int MaxNumber = 5; //MAX NUMBER para ser usado con números aleatorios.

int PLAYER_X = 1;
int PLAYER_Y = 1;
int running = 1; //El juego funciona o termina. 1 FUNCIONA. 0 TERMINA.
int next_x;
int next_y;
int NEXT_TILE;

//CHAR VARIABLES
char input[16];

//CONSTANTS

#define MAX_X 40  //BASE 40
#define MAX_Y 10 // BASE 10

//ARRAYS
int MAP_DATA [MAX_X * MAX_Y];

void CreateMap();
void PrintMap();
void TakeInput();
void ClearScreen();


int main() {
	
	
	srand((unsigned int)time(NULL)); // Inicializa la semilla aleatoria con la hora actual.
	CreateMap();
	
	while (running) {
		
		ClearScreen();
		PrintMap();
		TakeInput();
	
	}

	return 0;

}

void TakeInput() {
	
	printf("\nNEXT_TILE: %d", NEXT_TILE);
	printf("\nMover (w/a/s/d) o q para salir >> ");

    if (fgets(input, sizeof(input), stdin) == NULL) {
		
		running = 0;
        return;

    }
    
    //==================================================================
    //TECLADO Y DIRECCIÓN
    //==================================================================
    
    char cmd = input[0];
    
    //===[W]===
    
    if (cmd == 'W' || cmd == 'w') {
			
		int target_y = PLAYER_Y - 1;
		
		if (target_y < 0) {target_y = MAX_Y - 1;}
		
		NEXT_TILE = (MAX_X * target_y) + (PLAYER_X);

		if (MAP_DATA[NEXT_TILE] == 5) {
		
			printf("ROCK!\n");
		
		} else {
		
			PLAYER_Y = target_y;
		
		}
		
	}

	//===[S]===
    
    if (cmd == 'S' || cmd == 's') {
		
		int target_y = PLAYER_Y + 1;
		
		if (target_y >= MAX_Y) {target_y = 0;}
		
		NEXT_TILE = (MAX_X * target_y) + (PLAYER_X);
		
		if (MAP_DATA[NEXT_TILE] == 5) {
		
			printf("ROCK!\n");
		
		} else {
		
			PLAYER_Y = target_y;
		
		}
	
	}
	
	//===[A]===
    
    if (cmd == 'A' || cmd == 'a') {
		
		if (PLAYER_X == 0) {PLAYER_X = MAX_X;}
		
		NEXT_TILE = (MAX_X * PLAYER_Y) + (PLAYER_X - 1);
		
		if (MAP_DATA[NEXT_TILE] == 5) {
			
			printf("ROCK!");
			
		} else {
			
			PLAYER_X--;
			
		} 

		if (PLAYER_X < 0) {PLAYER_X = MAX_X -1;}

	}
	
	// ===[D]===
		
	if (cmd == 'D' || cmd == 'd') {
			
		int target_x = PLAYER_X + 1;
		
		if (target_x >= MAX_X) {
		
				target_x = 0;
		
		}

		NEXT_TILE = (MAX_X * PLAYER_Y) + target_x;
		
		if (MAP_DATA[NEXT_TILE] == 5) {
		
			printf("ROCK!\n");
		
		} else {
		
			PLAYER_X = target_x;
		
		}
	
	}
    
    if (cmd == 'Q' || cmd == 'q') {running = 0;}
  
 //=====================================================================
    
    return;
	
}

void CreateMap() {
	
	int TileMap;
	int TileID = 0;
	
	for (int i1 = 0; i1 < MAX_Y; i1++ ) {
		
		for (int i2 = 0; i2 < MAX_X; i2++) {
				
				TileMap = RandomNumber(MaxNumber);
				MAP_DATA[TileID] = TileMap;
				TileID++;
			
		}					
		
	}
	
}

void PrintMap() {

	int TileMap;
	int TileID = 0;
	
	for (int i1 = 0; i1 < MAX_Y; i1++ ) {
		
		for (int i2 = 0; i2 < MAX_X; i2++) {

			//PLAYER | COLOCA AL PLAYER EN EL MAPA.			
			if (PLAYER_X == i2 && PLAYER_Y == i1) { 
				
				TileMap = 1555;
			
			} else {
				
				TileMap = MAP_DATA[TileID];
				
			}
			
			switch (TileMap) {
				
				case 1: 
				
					putchar('#');
					break;
				
				case 2:
				
					putchar(';');
					break;
					
				case 3:
				
					putchar('+');
					break;
				
				case 4:
				
					putchar(' ');
					break;
					
				case 5:
				
					putchar('0');
					break;
				
				case 1555:
					
					putchar('P');
					break;
					
			}
			
			TileID++;
			
			//SALTO DE LINEA DEL MAPA
			if (i2 == MAX_X - 1) {putchar('\n');}
								
		}
		
	}
	
}


int RandomNumber(int MaxNumber) {
	
	int num = (rand() % MaxNumber) +1;
	return(int)num;
	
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

//======================================================================

// ## v0.1 - Prototipo base de mapa ASCII y renderizado.

//- Estructura inicial del proyecto en C (`TextRPG.c`) con grilla ASCII 
//  configurable mediante constantes de preprocesador (`MAX_X`, `MAX_Y`).

//- Generación aleatoria de tiles de terreno (`#`, `;`, `+`) usando `rand()` 
//  inicializado con `srand((unsigned int)time(NULL))` al inicio de `main()`.

//- Almacenamiento persistente del mapa en un array unidimensional 
//  `MAP_DATA[MAX_X * MAX_Y]` para evitar regenerar el terreno al redibujar.

//- Separación entre generación (`CreateMap()`) y dibujado en consola (`PrintMap()`) 
//  utilizando `putchar()` para cada celda y salto de línea.

//- Posicionamiento del jugador (`P`) en coordenadas `(PLAYER_X, PLAYER_Y)` 
//  durante el renderizado y lectura inicial de entrada con `scanf("%d", &movement)`.
