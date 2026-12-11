// Programa:    Convertidor de Caracteres a ASCII Decimal y Hexadecimal
// Lenguaje:    C con Ensamblador Embebido __asm__

#include <stdio.h>

int main(void) {
    int lectura;                    // Variable entera para recibir getchar() y validar EOF
    unsigned char entrada = 0;      // Byte capturado directamente del teclado
    unsigned char caracter = 0;     // Variable temporal donde se respalda el caracter
    char ascii_dec[4] = {0};        // Arreglo para guardar el valor decimal (hasta 3 digitos + '\0')
    char ascii_hex[4] = {0};        // Arreglo para guardar el valor hexadecimal (ej. "41h\0")

    // ------------------------------------------------------------------------
    // 1. Mensaje de bienvenida solicitando un caracter
    //    (Equivalente a AH = 09h / INT 21h en ensamblador DOS)
    // ------------------------------------------------------------------------
    printf("====================================================\n");
    printf("   CONVERTIDOR DE CARACTERES A ASCII Y HEXADECIMAL  \n");
    printf("====================================================\n");
    printf("Ingresa un caracter por teclado: ");

    // ------------------------------------------------------------------------
    // 2. Capturar el caracter digitado por el usuario
    //    (Equivalente a AH = 01h / INT 21h: lectura con eco)
    // ------------------------------------------------------------------------
    lectura = getchar();            // Espera una tecla y devuelve su codigo ASCII
    if (lectura == EOF) {           // Verifica si ocurrio un error o fin de entrada
        printf("\n[Error] No se pudo capturar el caracter.\n");
        return 1;                   // Termina el programa indicando error
    }
    entrada = (unsigned char)lectura; // Convierte el valor leido a 1 byte sin signo

    // Limpiar el resto del buffer (como el '\n' de Enter) para evitar que una
    // pausa posterior se salte automaticamente
    if (lectura != '\n') {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }

    // ------------------------------------------------------------------------
    // 3. Bloque en ensamblador embebido:
    //    - Almacena el caracter en la variable temporal 'caracter'
    //    - Convierte el byte a cadena ASCII decimal (base 10)
    //    - Convierte el byte a cadena ASCII hexadecimal (base 16)
    // ------------------------------------------------------------------------
    __asm__ __volatile__(
        // --- Paso A: Guardar el caracter en la variable 'caracter' ---
        "movb %[in], %[car]\n\t"        // Copia el byte de entrada a la variable 'caracter'

        // --- Paso B: Conversion a ASCII DECIMAL mediante divisiones entre 10 ---
        "movzbl %[car], %%eax\n\t"      // Extiende 'caracter' (8 bits) a EAX (32 bits sin signo)
        "movl $10, %%ebx\n\t"           // Carga el divisor 10 en EBX para base decimal
        "xorl %%ecx, %%ecx\n\t"         // Limpia ECX (sera el contador de digitos)

        "1:\n\t"                        // Etiqueta local 1: ciclo de extraccion de digitos
        "xorl %%edx, %%edx\n\t"         // Limpia EDX antes de dividir EDX:EAX entre EBX
        "divl %%ebx\n\t"                // EAX = cociente, EDX = residuo (digito menos significativo)
        "pushq %%rdx\n\t"               // Apila el residuo para invertir el orden de los digitos
        "incl %%ecx\n\t"                // Incrementa el contador de digitos guardados
        "testl %%eax, %%eax\n\t"        // Evalua si el cociente llego a cero
        "jnz 1b\n\t"                    // Si EAX != 0, salta hacia atras a la etiqueta 1

        "movq %[dec], %%rdi\n\t"        // RDI apunta al inicio de la cadena ascii_dec
        "2:\n\t"                        // Etiqueta local 2: ciclo para desapilar y convertir a ASCII
        "popq %%rdx\n\t"                // Extrae el digito mas significativo de la pila
        "addb $0x30, %%dl\n\t"          // Suma 30h ('0') para obtener el caracter ASCII ('0'-'9')
        "movb %%dl, (%%rdi)\n\t"        // Escribe el digito ASCII en ascii_dec
        "incq %%rdi\n\t"                // Avanza el puntero RDI al siguiente byte
        "decl %%ecx\n\t"                // Decrementa el contador de digitos pendientes
        "jnz 2b\n\t"                    // Repite mientras queden digitos en la pila
        "movb $0, (%%rdi)\n\t"          // Agrega el caracter nulo '\0' al final de la cadena

        // --- Paso C: Conversion a ASCII HEXADECIMAL (nibble alto y nibble bajo) ---
        "movq %[hex], %%rdi\n\t"        // RDI apunta al inicio de la cadena ascii_hex

        // Procesar los 4 bits superiores (nibble alto)
        "movb %[car], %%al\n\t"         // Carga el byte original en AL
        "shrb $4, %%al\n\t"             // Desplaza 4 bits a la derecha para aislar el nibble alto
        "cmpb $9, %%al\n\t"             // Compara el nibble con 9
        "jbe 3f\n\t"                    // Si es <= 9, salta a la etiqueta 3 (digito 0-9)
        "addb $7, %%al\n\t"             // Si es 10..15, suma 7 para saltar al rango 'A'-'F'
        "3:\n\t"                        // Etiqueta local 3
        "addb $0x30, %%al\n\t"          // Suma 30h para convertir el valor a caracter ASCII
        "movb %%al, (%%rdi)\n\t"        // Guarda el primer digito hexadecimal en ascii_hex[0]

        // Procesar los 4 bits inferiores (nibble bajo)
        "movb %[car], %%al\n\t"         // Carga nuevamente el byte original en AL
        "andb $0x0F, %%al\n\t"          // Aplica mascara 0Fh para aislar los 4 bits bajos
        "cmpb $9, %%al\n\t"             // Compara el nibble con 9
        "jbe 4f\n\t"                    // Si es <= 9, salta a la etiqueta 4 (digito 0-9)
        "addb $7, %%al\n\t"             // Si es 10..15, suma 7 para saltar al rango 'A'-'F'
        "4:\n\t"                        // Etiqueta local 4
        "addb $0x30, %%al\n\t"          // Suma 30h para convertir el valor a caracter ASCII
        "movb %%al, 1(%%rdi)\n\t"       // Guarda el segundo digito hexadecimal en ascii_hex[1]
        "movb $0x68, 2(%%rdi)\n\t"      // Agrega la letra 'h' (68h) en ascii_hex[2]
        "movb $0, 3(%%rdi)\n\t"         // Agrega el terminador nulo '\0' en ascii_hex[3]

        // Operandos de salida, entrada y registros modificados (clobbers)
        : [car] "+m"(caracter)          // 'caracter' se lee y escribe en memoria
        : [in] "r"(entrada),            // 'entrada' pasa por un registro de lectura
          [dec] "r"(ascii_dec),         // Puntero a ascii_dec
          [hex] "r"(ascii_hex)          // Puntero a ascii_hex
        : "rax", "rbx", "rcx", "rdx", "rdi", "memory", "cc"
    );

    // ------------------------------------------------------------------------
    // 4. Mostrar el segundo mensaje con el caracter y sus equivalentes ASCII
    //    (Equivalente a AH = 09h / 02h / INT 21h en DOS)
    // ------------------------------------------------------------------------
    printf("\n----------------------------------------------------\n");
    printf("Caracter capturado       : %c\n", caracter);
    printf("Valor ASCII (Decimal)    : %s\n", ascii_dec);
    printf("Valor ASCII (Hexadecimal): %s\n", ascii_hex);
    printf("----------------------------------------------------\n");

    // ------------------------------------------------------------------------
    // 5. Pausa antes de cerrar para que la consola no se cierre de inmediato
    // ------------------------------------------------------------------------
    printf("\nPresiona Enter para salir...");
    getchar();                      // Espera un Enter nuevo antes de terminar

    // ------------------------------------------------------------------------
    // 6. Terminar el proceso correctamente
    //    (Equivalente a MOV AH, 4Ch / INT 21h en DOS)
    // ------------------------------------------------------------------------
    return 0;
}