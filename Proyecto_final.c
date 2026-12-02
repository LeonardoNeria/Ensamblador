// Proyecto Final: Juego de Consola "Adivina el Número"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declaración de funciones
void mostrarInstrucciones();
int generarNumeroAleatorio();
void jugarAdivinaElNumero();


int main(){
    srand(time(NULL)); // Inicializa la semilla para la generación de números aleatorios
    int opcion = 0;

    do {
        mostrarInstrucciones();
        printf("-> Selecciona una opcion (1 - para jugar, 2 - para salir): ");
        if (scanf("%d", &opcion) != 1){
            int c;
            printf("\n[Error] Entrada no válida. Intenta de nuevo. \n");
            while ((c = getchar()) != '\n' && c != EOF); // Limitar buffer de entrada
            if (c == EOF) break;
            continue;
        }

        printf("\n===============================\n");
        switch (opcion){
        case 1:
            jugarAdivinaElNumero();
            break;
        case 2:
            printf("-> Saliendo del juego...\n");
            break;
        default:
            printf("[!] Opción inválida. Elige 1 para jugar o 2 para salir.\n");
        }
        printf("\n===============================\n");
    } while (opcion != 2);
    return 0;
}

// Menú principal interactivo
void mostrarInstrucciones(){
    printf("========================================\n");
    printf("Bienvenido al Juego de Adivina el Numero\n");
    printf("========================================\n");
    printf("Instrucciones:\n");
    printf("1. El sistema generara un numero aleatorio entre 1 y 100.\n");
    printf("2. Tu objetivo es adivinar el numero en la menor cantidad de intentos posible.\n");
    printf("3. Despues de cada intento, recibiras una pista indicando si tu numero es mayor o menor que el numero secreto.\n");
    printf("4. Diviertete y buena suerte!\n\n");
}

// Función para generar un número aleatorio entre 1 y 100
int generarNumeroAleatorio(){
    return rand() % 100 + 1; // Genera un número entre 1 y 100
}

// Función principal del juego
void jugarAdivinaElNumero(){

    int numeroSecreto = generarNumeroAleatorio();
    int numeroUsuario = 0;
    int intentos = 0;
    int resultado = -2;

    printf("-> Iniciando el juego...\n");
    printf("-> Generando un numero aleatorio entre 1 y 100...\n");
    printf("-> Listo! Ahora intenta adivinar el numero.\n");
    

    do {
        printf("-> Ingresa un numero (entre 1 y 100): \n");
        if (scanf("%d", &numeroUsuario) != 1){
            int c;
            while ((c = getchar()) != '\n' && c != EOF); // Limitar buffer de entrada
            printf("[Error] Escribe un numero valido.\n");
            continue;
        }
        if (numeroUsuario < 1 || numeroUsuario > 100){
            printf("[Error] El numero debe estar entre 1 y 100. Intenta de nuevo.\n");
            continue;
        }

        // Bloque de código en ensamblador embebido para la lógica del juego
        __asm__ __volatile__(
            "incl %[cont]\n\t"
            "xorl %[res], %[res]\n\t"
            "cmpl %[sec], %[usr]\n\t"
            "je 2f\n\t"
            "jg 1f\n\t"
            "movl $-1, %[res]\n\t"
            "jmp 2f\n\t"
            "1: movl $1, %[res]\n\t"
            "2:\n\t"
            : [cont] "+r"(intentos), [res] "=&r"(resultado)
            : [sec] "r"(numeroSecreto), [usr] "r"(numeroUsuario)
            : "cc"
        );

        if (resultado < 0){
            printf("-> Tu numero es MENOR. Intenta de nuevo.\n");
        } else if (resultado > 0) {
            printf("-> Tu numero es MAYOR. Intenta de nuevo.\n");
        } else {
            printf("-> Felicidades! Adivinaste el numero %d en %d intentos.\n", numeroSecreto, intentos);
        }
            
        

    }while (resultado != 0);
    
    
    
}