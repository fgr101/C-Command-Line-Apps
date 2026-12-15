#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int RandomNumber(int value); // Función para encontrar valores aleatorios. 
int MaxNumber = 3; //MAX NUMBER para ser usado con números aleatorios.

int PLAYER_X = 5;
int PLAYER_Y = 2;
int movement;

//CONSTANTS

#define MAX_X 20  //BASE 40
#define MAX_Y 5 // BASE 10

//ARRAYS
int MAP_DATA [MAX_X * MAX_Y];


void CreateMap();
void PrintMap();

int main() {
	
	srand((unsigned int)time(NULL)); // Inicializa la semilla aleatoria con la hora actual.
	CreateMap();
	PrintMap();
	
	printf("\nMove to >> ");
	scanf("%d", &movement);

}

void CreateMap() {
	
	int TileMap;
	int TileID = 0;
	
	for (int i1 = 0; i1 < MAX_Y; i1++ ) {
		
		for (int i2 = 0; i2 < MAX_X; i2++) {

			//PLAYER | COLOCA AL PLAYER EN EL MAPA.			
			if (PLAYER_X == i2 && PLAYER_Y == i1) { 
				
				TileMap = 1555;
			
			} else {
				
				TileMap = RandomNumber(MaxNumber);
			
			}
			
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
