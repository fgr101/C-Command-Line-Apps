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

//Enemies Variables

int enemy_x = 4;
int enemy_y = 4;
int EnemyHP;
int EnemyDamage;

int EnemyOnTarget;
int EnemyOnTargetID = -1;

//CHAR VARIABLES

char input[16];

//CONSTANTS

#define MAX_X 40  //BASE 40
#define MAX_Y 10 // BASE 10

//ARRAYS
int MAP_DATA [MAX_X * MAX_Y];


//Enemies ARRAYS =======================================================

#define MAX_ENEMY_TYPES 5
int NUMBER_OF_ENEMIES = 5;

enum {

    ENEMY_NAME = 0,   //SEGUIR TRABAJANDO CON ESTO!
    ENEMY_HP,
    ENEMY_ATK,
    ENEMY_X,
    ENEMY_Y,
    UNDER_ATTACK,
    ENEMY_COLUMNS
      
};

int EnemyType[MAX_ENEMY_TYPES][ENEMY_COLUMNS] = {

    { 0, 100, 5, 5, 7, 0},
    { 0, 100, 5, 5, 7, 0},
    { 0, 100, 5, 5, 7, 0},
    { 1, 100, 7, 9, 8, 0},
    { 2,  50, 3, 2, 7, 0}
    
};

// MESSAGES ============================================================

enum {

    MSG_NONE = 0,
    MSG_ROCK,
    MSG_WATER,
    MSG_KILLED,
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
void RandomizeEnemyPositions();
void MovingEnemies();

int main() {
	
	
	srand((unsigned int)time(NULL)); // Inicializa la semilla aleatoria con la hora actual.
	
	RandomizeEnemyPositions();
	CreateMap();
	DefineEnemy();
	
	enemy_x = EnemyType[0][ENEMY_X];
	enemy_y = EnemyType[0][ENEMY_Y];
	
	while (running) {
		
		if (PlayerHP <= 0) {printf("\nGAME OVER"); return 0;} //Si se le termina la vida el jugador muere.
		
		if (EnemyOnTargetID == -1) {PlayerHP = PlayerHP + 1;}
		if (PlayerHP > 100) {PlayerHP = 100;}
		
		ClearScreen();
		PrintMap();
		PrintMessages();	
		TakeInput();
		MovingEnemies();
		
	
	}

	return 0;

}

//------------------ MOVING ENEMIES -------------------- !!!!!!!!!!!!!!!!!!!!!!!!!!!!!1
void MovingEnemies() {
	
	int NextEnemyY; 
	int NextEnemyX;
	int NextEnemyTile;
	int CurrentPlayerTile = (MAX_X * player_y) + (player_x);
	
	for (int i3 = 0; i3 < MAX_ENEMY_TYPES; i3++) {
			
		if (EnemyType[i3][UNDER_ATTACK] != 1) {
											
				int MoveTO = RandomNumber(4);
							
				switch (MoveTO) {
								
					case 1:

						NextEnemyY = EnemyType[i3][ENEMY_Y];
						NextEnemyX = EnemyType[i3][ENEMY_X] + 1;		

						if (NextEnemyX >= MAX_X) {NextEnemyX = 0;}
						NextEnemyTile = (MAX_X * NextEnemyY) + (NextEnemyX);						
						
						if (MAP_DATA[NextEnemyTile] != 5 && MAP_DATA[NextEnemyTile] != 6 && NextEnemyTile != CurrentPlayerTile) {

							EnemyType[i3][ENEMY_X] = NextEnemyX;
						
						}
												
						break;

					case 2:
						
						NextEnemyY = EnemyType[i3][ENEMY_Y] + 1;
						NextEnemyX = EnemyType[i3][ENEMY_X];
						
						if (NextEnemyY >= MAX_Y) {NextEnemyY = 0;}								
						NextEnemyTile = (MAX_X * NextEnemyY) + (NextEnemyX);		
						
						if (MAP_DATA[NextEnemyTile] != 5 && MAP_DATA[NextEnemyTile] != 6 && NextEnemyTile != CurrentPlayerTile) {
							
							EnemyType[i3][ENEMY_Y] = NextEnemyY;
							
						}
						
						break;

					case 3:

						NextEnemyY = EnemyType[i3][ENEMY_Y];
						NextEnemyX = EnemyType[i3][ENEMY_X] - 1;
						
						if (NextEnemyX < 0) {NextEnemyX = MAX_X -1;}							
						NextEnemyTile = (MAX_X * NextEnemyY) + (NextEnemyX);
						
						if (MAP_DATA[NextEnemyTile] != 5 && MAP_DATA[NextEnemyTile] != 6 && NextEnemyTile != CurrentPlayerTile) {

							EnemyType[i3][ENEMY_X] = NextEnemyX;
						
						}
						
						break;
									
					case 4:
						
						NextEnemyY = EnemyType[i3][ENEMY_Y] - 1;
						NextEnemyX = EnemyType[i3][ENEMY_X];
						
						if (NextEnemyY < 0) {NextEnemyY = MAX_Y -1;}					
						NextEnemyTile = (MAX_X * NextEnemyY) + (NextEnemyX);

						if (MAP_DATA[NextEnemyTile] != 5 && MAP_DATA[NextEnemyTile] != 6 && NextEnemyTile != CurrentPlayerTile) {
							
							EnemyType[i3][ENEMY_Y] = NextEnemyY;

						}
								
						break;
							
				}
					
			//if (EnemyType[i3][ENEMY_X] >= MAX_X) {EnemyType[i3][ENEMY_X] = 0;}
			//if (EnemyType[i3][ENEMY_X] < 0) {EnemyType[i3][ENEMY_X] = MAX_X -1;}
			//if (EnemyType[i3][ENEMY_Y] >= MAX_Y) {EnemyType[i3][ENEMY_Y] = 0;}
			//if (EnemyType[i3][ENEMY_Y] < 0) {EnemyType[i3][ENEMY_Y] = MAX_Y -1;}		
		
		}
					
	}

}

void RandomizeEnemyPositions() {
	
    for (int i = 0; i < NUMBER_OF_ENEMIES; i++) {
    
        EnemyType[i][ENEMY_X] = RandomNumber(MAX_X) - 1;
        EnemyType[i][ENEMY_Y] = RandomNumber(MAX_Y) - 1;
    
    }
}


void PrintMessages() {
	
	if (MessageToShow == MSG_ROCK) {printf("\nROCK!");}
	if (MessageToShow == MSG_WATER) {printf("\nWATER!");}
	if (MessageToShow == MSG_ENEMY) {printf("\nENEMY!");}
	if (MessageToShow == MSG_KILLED) {printf("\nENEMY KILLED!");}
	if (MessageToShow == MSG_NONE) {printf("\n");}
	
	MessageToShow = MSG_NONE;
	
}

void DefineEnemy() {
	
	EnemyDamage = EnemyType[0][ENEMY_ATK];
	EnemyHP = EnemyType[0][ENEMY_HP];
	
}

void EnemyEncounter() {
		
	PlayerHP = PlayerHP - EnemyType[EnemyOnTargetID][ENEMY_ATK];
	EnemyType[EnemyOnTargetID][ENEMY_HP] = EnemyType[EnemyOnTargetID][ENEMY_HP] - 20;
	
	if (EnemyType[EnemyOnTargetID][ENEMY_HP] <= 0) {
		
		EnemyType[EnemyOnTargetID][ENEMY_X] = RandomNumber(MAX_X) - 1;
        EnemyType[EnemyOnTargetID][ENEMY_Y] = RandomNumber(MAX_Y) - 1;
        
        EnemyType[EnemyOnTargetID][UNDER_ATTACK] = 0;
        EnemyType[EnemyOnTargetID][ENEMY_HP] = 100;
        EnemyOnTargetID = -1;
        EnemyOnTarget = 0;
        MessageToShow = MSG_KILLED;
		
	}
	
	return;
		
}

void TakeInput() {
	
	if (EnemyOnTargetID != -1) {
		
		if (EnemyType[0][ENEMY_NAME] == 0) {printf("\nEnemy: ORC");}
		printf("\nEnemy HP: %d", EnemyType[EnemyOnTargetID][ENEMY_HP]);
		
	}
	
	printf("\nPlayer HP: %d", PlayerHP);
	//printf("\nnext_tile: %d", next_tile);
	printf("\nMover (w/a/s/d) o q para salir >> ");

    if (fgets(input, sizeof(input), stdin) == NULL) {
		
		running = 0;
        return;

    }
    
    // Limpia el objetivo y el estado de combate del turno anterior antes de
    // leer el comando; si hay colisión en W/A/S/D, se vuelve a marcar en 1.
    
    EnemyOnTargetID = -1;

    for (int i = 0; i < MAX_ENEMY_TYPES; i++) {
		
		EnemyType[i][UNDER_ATTACK] = 0;
    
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
		
		//-------------------COLISSION WITH ENEMY ----------------------
		
		for (int i = 0; i < MAX_ENEMY_TYPES; i++) {
							
			if (target_y == EnemyType[i][ENEMY_Y] && player_x == EnemyType[i][ENEMY_X]) {
				
				EnemyType[i][UNDER_ATTACK] = 1; //// HERE !!!!!!!!!!!!!!!!!!!!!!
				EnemyOnTarget = 1; 
				EnemyOnTargetID = i;
				break;
			
			}
		
		}
		
		//--------------------------------------------------------------
		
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

		//-------------------COLISSION WITH ENEMY ----------------------
		
		for (int i = 0; i < MAX_ENEMY_TYPES; i++) {
							
			if (target_y == EnemyType[i][ENEMY_Y] && player_x == EnemyType[i][ENEMY_X]) {
				
				EnemyType[i][UNDER_ATTACK] = 1; //// HERE !!!!!!!!!!!!!!!!!!!!!!
				EnemyOnTarget = 1; 
				EnemyOnTargetID = i;
				break;
			
			}
		
		}
		
		//--------------------------------------------------------------
		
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
		
		//-------------------COLISSION WITH ENEMY ----------------------
		
		for (int i = 0; i < MAX_ENEMY_TYPES; i++) {
							
			if (player_y == EnemyType[i][ENEMY_Y] && target_x == EnemyType[i][ENEMY_X]) {
				
				EnemyType[i][UNDER_ATTACK] = 1; //// HERE !!!!!!!!!!!!!!!!!!!!!!
				EnemyOnTarget = 1; 
				EnemyOnTargetID = i;
				break;
			
			}
		
		}
		
		//--------------------------------------------------------------
		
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

		//-------------------COLISSION WITH ENEMY ----------------------
		
		for (int i = 0; i < MAX_ENEMY_TYPES; i++) {
							
			if (player_y == EnemyType[i][ENEMY_Y] && target_x == EnemyType[i][ENEMY_X]) {
				
				EnemyType[i][UNDER_ATTACK] = 1; //// HERE !!!!!!!!!!!!!!!!!!!!!!
				EnemyOnTarget = 1; 
				EnemyOnTargetID = i;
				break;
			
			}
		
		}
		
		//--------------------------------------------------------------
		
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

			//ENEMY | COLOCA A LOS ENEMIGOS EN EL MAPA.
			for (int i3 = 0; i3 < MAX_ENEMY_TYPES; i3++) {
				
				if (EnemyType[i3][ENEMY_X] == i2 && EnemyType[i3][ENEMY_Y] == i1) {
					
					EnemyHere = 1;
					
				}
				
			}
			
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
//          DETALLES ESPECÍFICOS Y TECNICOS SOBRE EL DESARROLLO
//======================================================================

// TO DO -----------------------------------------------

// - Variable de HAMBRE. Items de COMIDA. Que cada turno se descuente algo
//   de la energia dada por los alimentos y que el jugador necesite recolectar
//   comida y comer la misma.

// - Items de POSIONES CURATIVAS.

// - Variable de ORO y Item ORO que se pueda recolectar.

// - Creación de inventario básico.

// - MovingEnemies(): bloquear superposición entre enemigos (que no caigan
//   en la misma casilla que otro enemigo).

// - Revisar el orden de la regeneración respecto de TakeInput() si no 
//   querés que cure en el primer golpe de combate.

// - Pendiente: bloquear colisión contra jugador y superposición entre
//   enemigos, validar spawn/respawn contra terreno y ocupación, y usar
//   EnemyOnTargetID en el HUD de TakeInput().

// - [Futuro] Cámara centrada en el jugador (ventana VIEW_W x VIEW_H sobre
//   un mapa grande MAP_W x MAP_H), separando coordenadas de mundo (wx, wy)
//   de las de pantalla (sx, sy) en PrintMap(), con opción de clamp o wrap.

// ## v0.1 - Prototipo base de mapa ASCII y renderizado.
//------------------------------------------------------

// - Regeneración pasiva de +1 HP por turno en main() cuando no hay objetivo
//   activo (EnemyOnTargetID == -1), con tope en 100.

// - Wrap-around previo a calcular NextEnemyTile en MovingEnemies() para
//   evitar lecturas fuera de MAP_DATA y desalineación en bordes.

// - Asignación directa desde NextEnemyX/NextEnemyY (sin ++/-- extra) y
//   validación con && contra roca (5) y agua (6) en las 4 direcciones.

// - Flag UNDER_ATTACK por instancia en EnemyType para congelar solo al
//   enemigo en combate durante MovingEnemies(), limpiándose al morir.

// - Movimiento autónomo de enemigos por turno en MovingEnemies() con
//   desplazamiento aleatorio en 4 direcciones y wrap-around en los bordes
//   del mapa.

// - Condición de derrota en main() cortando la ejecución si PlayerHP <= 0.

// - Se agrega break en los bucles de colisión de TakeInput() y se resetea
//   EnemyOnTargetID = -1 tras leer la entrada para evitar IDs colgados.

// - Corrección de colisión en movimientos horizontales (A/D) comparando
//   player_y con ENEMY_Y y target_x con ENEMY_X; límite i3 < MAX_ENEMY_TYPES
//   en PrintMap().

// - Combate por instancia en EnemyEncounter() usando EnemyOnTargetID, con
//   respawn aleatorio, reseteo de estado/ID, limpieza de EnemyOnTarget y
//   aviso MSG_KILLED ("ENEMY KILLED!") en PrintMessages().

// - HUD de TakeInput() condicionado a EnemyOnTargetID != -1 para mostrar
//   el HP del objetivo actual.

// - Conversión de EnemyType a mutable (sin const), incorporación de
//   NUMBER_OF_ENEMIES y RandomizeEnemyPositions() invocada al inicio de
//   main(), más EnemyOnTargetID global.

// - Inicialización del enemigo al arrancar en main() mediante DefineEnemy()
//   y posicionamiento desde EnemyType[0] (5, 7), evitando el reseteo de HP
//   durante el combate.

// - Ampliación del arreglo 2D EnemyType con columnas ENEMY_X y ENEMY_Y
//   indexadas por enum, manteniendo ENEMY_COLUMNS como centinela.

// - Incorporación del enum de avisos (MSG_NONE, MSG_ROCK, MSG_WATER,
//   MSG_ENEMY) y la variable MessageToShow, centralizando la salida en
//   PrintMessages() para sobrevivir a ClearScreen().

// - Limpieza de MessageToShow al final de PrintMessages() con salto de línea
//   en MSG_NONE para conservar la altura del HUD, y eliminación de la
//   variable redundante ShowEnemyMessage.

// - Incorporación de tiles de agua ('~', ID 6) con verificación de colisión
//   y aviso ("WATER!") en las cuatro direcciones (W, A, S, D).

// - Incorporación de una entidad enemiga ('E', ID 1000) posicionada en
//   (enemy_x, enemy_y), renderizada con prioridad del jugador ('P', ID 1555)
//   sobre el terreno base de MAP_DATA.
 
// - Detección de destino hacia la casilla del enemigo mediante EnemyOnTarget,
//   bloqueando el avance y reportando "ENEMY!" sin pisar el terreno
//   subyacente.

// - Unificación de variables de destino (target_x, target_y) y corrección
//   de asignación en movimiento hacia abajo (S) para consistencia direccional.

// - Estructura inicial del proyecto en C (TextRPG.c) con grilla ASCII
//   configurable mediante constantes de preprocesador (MAX_X, MAX_Y).

// - Generación aleatoria de tiles de terreno ('#', ';', '+') usando rand()
//   inicializado con srand((unsigned int)time(NULL)) al inicio de main().

// - Almacenamiento persistente del mapa en un array unidimensional
//   MAP_DATA[MAX_X * MAX_Y] para evitar regenerar el terreno al redibujar.

// - Separación entre generación (CreateMap()) y dibujado en consola (PrintMap())
//   utilizando putchar() para cada celda y salto de línea.

// - Posicionamiento del jugador ('P') en coordenadas (player_x, player_y)
//   durante el renderizado y lectura inicial de entrada con scanf("%d", &movement).
