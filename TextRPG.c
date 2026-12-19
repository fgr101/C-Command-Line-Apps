#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int RandomNumber(int value); // Función para encontrar valores aleatorios. 
int MAX_NUMBER = 6; //MAX NUMBER para ser usado con números aleatorios.

int player_x = 1;
int player_y = 1;
int running = 1; //El juego funciona o termina. 1 FUNCIONA. 0 TERMINA.
int next_x;
int next_y;
int next_tile;

int target_x;
int target_y;

//PLAYER VARIABLES

int PlayerHP = 100;
int EnemyOnTarget;

//Enemies Variables

int enemy_x = 4;
int enemy_y = 4;
int EnemyHP;
int EnemyDamage;

//CHAR VARIABLES

char input[16];

//CONSTANTS

#define MAX_X 40  //BASE 40
#define MAX_Y 10 // BASE 10

//ARRAYS
int MAP_DATA [MAX_X * MAX_Y];


//Enemies ARRAYS =======================================================

#define MAX_ENEMY_TYPES 3

enum {

    ENEMY_NAME = 0,   //SEGUIR TRABAJANDO CON ESTO!
    ENEMY_HP,
    ENEMY_ATK,
    ENEMY_X,
    ENEMY_Y,
    ENEMY_COLUMNS
      
};

const int EnemyType[MAX_ENEMY_TYPES][ENEMY_COLUMNS] = {

    { 0, 100,  5, 5, 7 },
    { 1, 100, 10, 10, 10 },
    { 2,  50,  8, 10, 10 }
    
};

// MESSAGES ============================================================

enum {

    MSG_NONE = 0,
    MSG_ROCK,
    MSG_WATER,
    MSG_ENEMY

};

int MessageToShow = MSG_NONE;

//======================================================================


void CreateMap();
void PrintMap();
void TakeInput();
void ClearScreen();
void TileCheck();
void EnemyEncounter();
void DefineEnemy();
void PrintMessages();

int main() {
	
	
	srand((unsigned int)time(NULL)); // Inicializa la semilla aleatoria con la hora actual.
	
	CreateMap();
	DefineEnemy();
	
	enemy_x = EnemyType[0][ENEMY_X];
	enemy_y = EnemyType[0][ENEMY_Y];
	
	while (running) {
		
		ClearScreen();
		PrintMap();
		PrintMessages();	
		TakeInput();
	
	}

	return 0;

}

void PrintMessages() {
	
	if (MessageToShow == MSG_ROCK) {printf("\nROCK!");}
	if (MessageToShow == MSG_WATER) {printf("\nWATER!");}
	if (MessageToShow == MSG_ENEMY) {printf("\nENEMY!");}
	if (MessageToShow == MSG_NONE) {printf("\n");}
	
	MessageToShow = MSG_NONE;
	
}

void DefineEnemy() {
	
	EnemyDamage = EnemyType[0][ENEMY_ATK];
	EnemyHP = EnemyType[0][ENEMY_HP];
	
}

void EnemyEncounter() {
		
	PlayerHP = PlayerHP - EnemyDamage;
	EnemyHP = EnemyHP - 20;
	
	if (EnemyHP <= 0) {};
	
	return;
		
}

void TakeInput() {
	
	if (EnemyType[0][ENEMY_NAME] == 0) {printf("\nEnemy: ORC");}
	printf("\nEnemy HP: %d", EnemyHP);	
	printf("\nPlayer HP: %d", PlayerHP);
	//printf("\nnext_tile: %d", next_tile);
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
			
		target_y = player_y - 1;
		
		if (target_y < 0) {target_y = MAX_Y - 1;}
		
		next_tile = (MAX_X * target_y) + (player_x);
		
		//COLISSION WITH ENEMY
		if (target_y == enemy_y && player_x == enemy_x) {EnemyOnTarget = 1;}  
		
		if (MAP_DATA[next_tile] == 5 || MAP_DATA[next_tile] == 6 || EnemyOnTarget == 1) {
		
			if (EnemyOnTarget == 1) {EnemyEncounter();}
			
			TileCheck();
		
		} else {
		
			player_y = target_y;
		
		}
		
	}

	//===[S]===
    
    if (cmd == 'S' || cmd == 's') {
		
		target_y = player_y + 1;
		
		if (target_y >= MAX_Y) {target_y = 0;}
		
		next_tile = (MAX_X * target_y) + (player_x);

		//COLISSION WITH ENEMY
		if (target_y == enemy_y && player_x == enemy_x) {EnemyOnTarget = 1;}
		
		if (MAP_DATA[next_tile] == 5 || MAP_DATA[next_tile] == 6 || EnemyOnTarget == 1) {
		
			if (EnemyOnTarget == 1) {EnemyEncounter();}
			
			TileCheck();		
	
		} else {
		
			player_y = target_y;
		
		}
	
	}
	
	//===[A]===
    
    if (cmd == 'A' || cmd == 'a') {

		target_x = player_x - 1;
		
		if (target_x < 0) {
		
			target_x = MAX_X - 1;
		
		}

		next_tile = (MAX_X * player_y) + target_x;
		
		//COLISSION WITH ENEMY
		if (target_x == enemy_x && player_y == enemy_y) {EnemyOnTarget = 1;}
		
		if (MAP_DATA[next_tile] == 5 || MAP_DATA[next_tile] == 6 || EnemyOnTarget == 1) {
			
			if (EnemyOnTarget == 1) {EnemyEncounter();}			
			
			TileCheck();
		
		} else {
		
			player_x = target_x;
		
		}
	
	}
	
	// ===[D]===
		
	if (cmd == 'D' || cmd == 'd') {
			
		target_x = player_x + 1;
		
		if (target_x >= MAX_X) {
		
			target_x = 0;
		
		}

		next_tile = (MAX_X * player_y) + target_x;
		if (target_x == enemy_x && player_y == enemy_y) {EnemyOnTarget = 1;}
		
		if (MAP_DATA[next_tile] == 5 || MAP_DATA[next_tile] == 6 || EnemyOnTarget == 1) {

			if (EnemyOnTarget == 1) {EnemyEncounter();}		
			
			TileCheck();				
		
		} else {
		
			player_x = target_x;
		
		}
	
	}
    
    if (cmd == 'Q' || cmd == 'q') {running = 0;}
  
 //=====================================================================
    
    return;
	
}

void TileCheck() {
	
	if (EnemyOnTarget != 1) {
		
		if (MAP_DATA[next_tile] == 5) {MessageToShow = MSG_ROCK;}
		if (MAP_DATA[next_tile] == 6) {MessageToShow = MSG_WATER;}
	
	}
	
	if (EnemyOnTarget == 1) {MessageToShow = MSG_ENEMY; EnemyOnTarget = 0;}	
	
	return;	
		
}

void CreateMap() {
	
	int TileMap;
	int TileID = 0;
	
	for (int i1 = 0; i1 < MAX_Y; i1++ ) {
		
		for (int i2 = 0; i2 < MAX_X; i2++) {
				
				TileMap = RandomNumber(MAX_NUMBER);
				MAP_DATA[TileID] = TileMap;
				TileID++;
			
		}					
		
	}
	
}

void PrintMap() {

	int TileMap;
	int TileID = 0;
	int EnemyHere = 0;
	
	for (int i1 = 0; i1 < MAX_Y; i1++ ) {
		
		for (int i2 = 0; i2 < MAX_X; i2++) {

			//ENEMY | COLOCA AL ENEMY EN EL MAPA.			
			if (enemy_x == i2 && enemy_y == i1) {EnemyHere = 1;} 
			
			//PLAYER | COLOCA AL PLAYER EN EL MAPA.			
			if (player_x == i2 && player_y == i1) { 
				
				TileMap = 1555;
			
			} else {
				
				TileMap = MAP_DATA[TileID];
				if (EnemyHere == 1) {TileMap = 1000; EnemyHere = 0;}
					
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
					
				case 6: //AGUA
				
					putchar('~');
					break;
				
				case 1000:
					
					if (EnemyType[0][ENEMY_NAME] == 0) {
						
						putchar('F');
						
					} else {
						
						putchar('E');
						
					}
					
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

int RandomNumber(int MAX_NUMBER) {
	
	int num = (rand() % MAX_NUMBER) +1;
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
//                          ANOTACIONES
//======================================================================

// ## v0.1 - Prototipo base de mapa ASCII y renderizado.
//------------------------------------------------------

//- Inicialización del enemigo al arrancar en main() mediante DefineEnemy()
//  y posicionamiento desde EnemyType[0] (5, 7), evitando el reseteo de HP
//  durante el combate.

//- Ampliación del arreglo 2D EnemyType con columnas ENEMY_X y ENEMY_Y
//  indexadas por enum, manteniendo ENEMY_COLUMNS como centinela.

//- Incorporación del enum de avisos (MSG_NONE, MSG_ROCK, MSG_WATER,
//  MSG_ENEMY) y la variable MessageToShow, centralizando la salida en
//  PrintMessages() para sobrevivir a ClearScreen().

//- Limpieza de MessageToShow al final de PrintMessages() con salto de línea
//  en MSG_NONE para conservar la altura del HUD, y eliminación de la
//  variable redundante ShowEnemyMessage.

//- Incorporación de tiles de agua ('~', ID 6) con verificación de colisión
//  y aviso ("WATER!") en las cuatro direcciones (W, A, S, D).

//- Incorporación de una entidad enemiga ('E', ID 1000) posicionada en
//  (enemy_x, enemy_y), renderizada con prioridad del jugador ('P', ID 1555)
//  sobre el terreno base de MAP_DATA.

//- Detección de destino hacia la casilla del enemigo mediante EnemyOnTarget,
//  bloqueando el avance y reportando "ENEMY!" sin pisar el terreno
//  subyacente.

//- Unificación de variables de destino (target_x, target_y) y corrección
//  de asignación en movimiento hacia abajo (S) para consistencia direccional.

//- Estructura inicial del proyecto en C (TextRPG.c) con grilla ASCII
//  configurable mediante constantes de preprocesador (MAX_X, MAX_Y).

//- Generación aleatoria de tiles de terreno ('#', ';', '+') usando rand()
//  inicializado con srand((unsigned int)time(NULL)) al inicio de main().

//- Almacenamiento persistente del mapa en un array unidimensional
//  MAP_DATA[MAX_X * MAX_Y] para evitar regenerar el terreno al redibujar.

//- Separación entre generación (CreateMap()) y dibujado en consola (PrintMap())
//  utilizando putchar() para cada celda y salto de línea.

//- Posicionamiento del jugador ('P') en coordenadas (player_x, player_y)
//  durante el renderizado y lectura inicial de entrada con scanf("%d", &movement).
