/*
Nombre de la Institución: Universidad del Valle de Orizaba (UNIVO)
Asignatura: Ensamblador
Clave: 33172
Proyecto Final: Juego de Consola "Adivina el Número"
Alumno: Leonardo Daniel Neria Guzmán
Docente: Mtra. Flor Denisse Arenas Cortes
*/

#include <stdio.h> 
#include <stdlib.h>
#include <time.h>

// Declaración de funciones
void mostrarInstrucciones();  // Librería de entrada/salida: printf, scanf, getchar
int generarNumeroAleatorio(); // Librería de generación de números aleatorios: rand, srand
void jugarAdivinaElNumero();  // Librería de tiempo: time (se usa para inicializar la semilla de números aleatorios)


int main(){
    srand(time(NULL)); // Inicializa la semilla para la generación de números aleatorios
    int opcion = 0;    // Guarda la opción seleccionada por el usuario

    do {                                  // Ciclo del menu: se repite hasta que el usuario elija salir (opción 2)
        mostrarInstrucciones();           // Imprime el titulo y las instrucciones del juego
        printf("-> Selecciona una opcion (1 - para jugar, 2 - para salir): "); // pide opcion al usuario
        if (scanf("%d", &opcion) != 1){   // Detecta 1 si es un número entero, de lo contrario muestra error y limpia el buffer de entrada
            int c;                       // Varible para consumir carcteres no deseados en el buffer de entrada 
            printf("\n[Error] Entrada no válida. Intenta de nuevo. \n"); // Muestra mensaje de error
            while ((c = getchar()) != '\n' && c != EOF); // Limitar buffer de entrada
            if (c == EOF) break;         // Si se detecta EOF (fin de archivo), salir del bucle
            continue;
        }

        printf("\n===============================\n");  // Separador visual para mejorar la legibilidad del menú
        switch (opcion){                                // Decide que hacer según la opción seleccionada por el usuario
        case 1:                                         // Opcion 1: Inicia el juego
            jugarAdivinaElNumero();                     // Ejecuta una partida
            break;                                      // Sale del juego y evita seguir al sieguiente case
        case 2:                                         // Opcion 2: Salir del juego
            printf("-> Saliendo del juego...\n");       // Mensaje de despedida
            break;                                      // Sale del switch y termina el programa
        default:                                        // Cualquier otro numero no incluido en las opciones válidas (1 o 2)
            printf("[!] Opción inválida. Elige 1 para jugar o 2 para salir.\n"); // Mensaje de error para opciones inválidas
        }
        printf("\n===============================\n");
    } while (opcion != 2);                              // Repite el menú hasta que el usuario elija salir (opción 2)
    return 0;                                           // Fin del programa, retorna 0 indicando que se ejecutó correctamente
}

// Menú principal interactivo
void mostrarInstrucciones(){
    printf("========================================\n");  // Separador visual para mejorar la legibilidad del menú
    printf("Bienvenido al Juego de Adivina el Numero\n");  // Titulo del juego
    printf("========================================\n");  // Separador visual para mejorar la legibilidad del menú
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

    int numeroSecreto = generarNumeroAleatorio(); // Numero aleatorio generado por el sistema (1-100)
    int numeroUsuario = 0;                        // Numero ingresado por el usuario
    int intentos = 0;                             // Contador de intentos del usuario
    int resultado = -2;                           // Variable para almacenar el resultado de comparación (0 = correcto, -1 = menor, 1 = mayor)

    printf("-> Iniciando el juego...\n");         // Mensajes de bienvenida y explicación del juego
    printf("-> Generando un numero aleatorio entre 1 y 100...\n");
    printf("-> Listo! Ahora intenta adivinar el numero.\n");
    

    do {                                                 // Ciclo de partida: se repite hasta que el usuario adivine el número secreto
        printf("-> Ingresa un numero (entre 1 y 100): \n");
        if (scanf("%d", &numeroUsuario) != 1){           // Escanea el número ingresado por el usuario y valida que sea un entero
            int c;                                       // Variable temporal para limpiar el buffer de entrada
            while ((c = getchar()) != '\n' && c != EOF); // Limitar buffer de entrada
            printf("[Error] Escribe un numero valido.\n");
            continue;                                    // Si la entrada no es válida, se repite el ciclo
        }
        if (numeroUsuario < 1 || numeroUsuario > 100){   // Rango permitido del numero secreto
            printf("[Error] El numero debe estar entre 1 y 100. Intenta de nuevo.\n");
            continue;
        }

        // Bloque de código en ensamblador embebido para la lógica del juego
        __asm__ __volatile__(
            "incl %[cont]\n\t"               // intentos = intentos + 1
            "xorl %[res], %[res]\n\t"        // resultado = 0 (inicializa la variable resultado)
            "cmpl %[sec], %[usr]\n\t"        // Compara el numero secreto con el numero del usuario
            "je 2f\n\t"                      // Si son iguales, salta a la etiqueta 2 (resultado = 0)
            "jg 1f\n\t"                      // Si usuario > secreto, salta a la etiqueta 1
            "movl $-1, %[res]\n\t"           // Si usuario < secreto, resultado = -1
            "jmp 2f\n\t"                     // Salta al final para no ejecutar la etiqueta 1
            "1: movl $1, %[res]\n\t"         // Etiqueta 1: Si usuario > secreto, resultado = 1
            "2:\n\t"                         // Etiqueta 2: Fin de la comparación
            : [cont] "+r"(intentos), [res] "=&r"(resultado)       // Salida: intentos incrementado y resultado de la comparación
            : [sec] "r"(numeroSecreto), [usr] "r"(numeroUsuario)  // Entrada: numero secreto y numero del usuario
            : "cc"                                                // Clobber: indica que se modifican los flags de condición
        );

        if (resultado < 0){                                       // Resultado -1: El número del usuario es menor
            printf("-> Tu numero es MENOR. Intenta de nuevo.\n");
        } else if (resultado > 0) {                               // Resultado 1: El número del usuario es mayor
            printf("-> Tu numero es MAYOR. Intenta de nuevo.\n");
        } else {                                                  // Resultado 0: El usuario adivino el número secreto
            printf("-> Felicidades! Adivinaste el numero %d en %d intentos.\n", numeroSecreto, intentos);
        }
            
        

    }while (resultado != 0);
    
    
    
}