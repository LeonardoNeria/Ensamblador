// Tarea 5.1: Directivas, Macros y Estructura de Programas

#ifndef _WIN32                                  /* Verifica que sea Windows            */
#error "Este programa esta escrito para Windows (MinGW-w64 / GCC)."
#endif                                          /* Fin de la verificacion              */

#include <stddef.h>                             /* size_t para convertir direcciones   */
#include <io.h>                                 /* _write : escribe bytes (equiv. 09h) */
#include <conio.h>                              /* _getche: lee tecla con eco (01h)    */

/*============================================================================
 * CONSTANTES (equivalente a la directiva EQU)
 *===========================================================================*/
#define STDOUT_FD   1                           // descriptor de la pantalla 
#define TECLA_SI    'S'                         // respuesta afirmativa
#define TECLA_NO    'N'                         // respuesta negativa
#define MASCARA_MAY 0xDF                        // mascara AND para mayuscula


#if defined(__x86_64__)                         /* ---- Version de 64 bits ---- */


#define SERVICIO_ESCRIBIR(DIRECCION, LONGITUD)                                  \
    do {                                                                        \
        long long _se_ret;                          /* Valor devuelto (RAX)  */ \
        long long _se_a1 = STDOUT_FD;               /* 1er argumento -> RCX  */ \
        long long _se_a2 = (long long)(size_t)(DIRECCION); /* 2o -> RDX      */ \
        register long long _se_a3 __asm__("r8") = (long long)(LONGITUD);        \
                                                    /* 3er argumento -> R8   */ \
        __asm__ __volatile__ (                      /* Inicia ensamblador    */ \
            "movq  %%rsp, %%rbx\n\t"                /* Guarda RSP en RBX     */ \
            "andq  $-16, %%rsp\n\t"                 /* Alinea pila a 16 bytes*/ \
            "subq  $32, %%rsp\n\t"                  /* Reserva shadow space  */ \
            "call  *%%rax\n\t"                      /* Llama a _write (RAX)  */ \
            "movq  %%rbx, %%rsp\n\t"                /* Restaura la pila      */ \
            : "=a" (_se_ret), "+c" (_se_a1),        /* Salida RAX; RCX en/sal*/ \
              "+d" (_se_a2), "+r" (_se_a3)          /* RDX y R8 en/salida    */ \
            : "0" ((void *)_write)                  /* RAX = direccion funcion*/\
            : "rbx", "r9", "r10", "r11",            /* Registros alterados   */ \
              "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", /* Volatiles   */ \
              "memory", "cc"                        /* Memoria y banderas    */ \
        );                                          /* Fin del ensamblador   */ \
        (void)_se_ret;                              /* Resultado no utilizado*/ \
    } while (0)

/*----------------------------------------------------------------------------
 * LEER_CARACTER
 * Equivale a: MOV AH,01h / INT 21h.  Devuelve en AL la tecla presionada
 * llamando a _getche() (con eco, sin esperar ENTER).
 *--------------------------------------------------------------------------*/
#define SERVICIO_LEER_TECLA()                                                   \
    ({                                                                          \
        long long _sl_ret;                          /* Valor devuelto (RAX)  */ \
        __asm__ __volatile__ (                      /* Inicia ensamblador    */ \
            "movq  %%rsp, %%rbx\n\t"                /* Guarda RSP en RBX     */ \
            "andq  $-16, %%rsp\n\t"                 /* Alinea pila a 16 bytes*/ \
            "subq  $32, %%rsp\n\t"                  /* Reserva shadow space  */ \
            "call  *%%rax\n\t"                      /* Llama a _getche (RAX) */ \
            "movq  %%rbx, %%rsp\n\t"                /* Restaura la pila      */ \
            : "=a" (_sl_ret)                        /* Salida: tecla en RAX  */ \
            : "0" ((void *)_getche)                 /* RAX = direccion funcion*/\
            : "rbx", "rcx", "rdx", "r8", "r9",      /* Registros alterados   */ \
              "r10", "r11",                         /* Mas volatiles         */ \
              "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5",                   \
              "memory", "cc"                        /* Memoria y banderas    */ \
        );                                          /* Fin del ensamblador   */ \
        (char)_sl_ret;                              /* Valor de la expresion */ \
    })

#elif defined(__i386__)                         /* ---- Version de 32 bits ---- */

/* SERVICIO_ESCRIBIR: igual que arriba, con la convencion cdecl de 32 bits */
#define SERVICIO_ESCRIBIR(DIRECCION, LONGITUD)                                  \
    do {                                                                        \
        int _se_ret;                                /* Valor devuelto (EAX)  */ \
        __asm__ __volatile__ (                      /* Inicia ensamblador    */ \
            "pushl %4\n\t"                          /* Empuja LONGITUD       */ \
            "pushl %3\n\t"                          /* Empuja DIRECCION      */ \
            "pushl %2\n\t"                          /* Empuja descriptor (1) */ \
            "call  *%%eax\n\t"                      /* Llama a _write (EAX)  */ \
            "addl  $12, %%esp\n\t"                  /* Limpia 3 argumentos   */ \
            : "=a" (_se_ret)                        /* Salida: resultado EAX */ \
            : "0" ((void *)_write),                 /* EAX = direccion funcion*/\
              "r" (STDOUT_FD),                      /* Descriptor            */ \
              "r" ((int)(size_t)(DIRECCION)),       /* Direccion de la cadena*/ \
              "r" ((int)(LONGITUD))                 /* Numero de bytes       */ \
            : "ecx", "edx", "memory", "cc"          /* Registros alterados   */ \
        );                                          /* Fin del ensamblador   */ \
        (void)_se_ret;                              /* Resultado no utilizado*/ \
    } while (0)

/* SERVICIO_LEER_TECLA: igual que arriba, con la convencion cdecl de 32 bits */
#define SERVICIO_LEER_TECLA()                                                   \
    ({                                                                          \
        int _sl_ret;                                /* Valor devuelto (EAX)  */ \
        __asm__ __volatile__ (                      /* Inicia ensamblador    */ \
            "call  *%%eax\n\t"                      /* Llama a _getche (EAX) */ \
            : "=a" (_sl_ret)                        /* Salida: tecla en EAX  */ \
            : "0" ((void *)_getche)                 /* EAX = direccion funcion*/\
            : "ecx", "edx", "memory", "cc"          /* Registros alterados   */ \
        );                                          /* Fin del ensamblador   */ \
        (char)_sl_ret;                              /* Valor de la expresion */ \
    })

#else                                           /* Otra arquitectura           */
#error "Arquitectura no soportada: se requiere x86 o x86-64."
#endif                                          /* Fin de la seleccion         */

/*============================================================================
 * MACROS DE USUARIO (las pedidas en los requisitos)
 *===========================================================================*/

/*----------------------------------------------------------------------------
 * IMPRIMIR_CADENA MACRO MENSAJE
 * Despliega en pantalla cualquier cadena pasada como parametro.
 * MENSAJE debe ser un arreglo o literal de char (no un apuntador):
 *   - la direccion de MENSAJE equivale a "MOV AX,@DATA / MOV DS,AX / LEA DX,MENSAJE"
 *     (en el modelo plano no hay segmentos que cargar: la direccion es unica);
 *   - sizeof(MENSAJE) - 1 equivale al contador de localidad  "$ - MENSAJE".
 * Anidamiento: esta macro expande a SERVICIO_ESCRIBIR.
 *--------------------------------------------------------------------------*/
#define IMPRIMIR_CADENA(MENSAJE)  SERVICIO_ESCRIBIR((MENSAJE), sizeof(MENSAJE) - 1)

/*----------------------------------------------------------------------------
 * IMPRIMIR_CARACTER MACRO VARIABLE
 * Despliega un solo caracter almacenado en una variable (equiv. AH=02h).
 * Anidamiento: esta macro expande a SERVICIO_ESCRIBIR.
 *--------------------------------------------------------------------------*/
#define IMPRIMIR_CARACTER(VARIABLE)  SERVICIO_ESCRIBIR(&(VARIABLE), 1)

/*----------------------------------------------------------------------------
 * LEER_CARACTER MACRO
 * Ejecuta el servicio de lectura de teclado; la tecla queda como valor de
 * la expresion (equivale a recibirla en AL tras INT 21h, AH=01h).
 * Anidamiento: esta macro expande a SERVICIO_LEER_TECLA.
 *--------------------------------------------------------------------------*/
#define LEER_CARACTER()  SERVICIO_LEER_TECLA()

/*============================================================================
 * .MODEL SMALL  -> modelo de memoria plano del compilador (sin accion)
 * .STACK        -> la pila la reserva el sistema operativo (sin accion)
 *===========================================================================*/

/*============================================================================
 * .DATA  : segmento de datos (variables y cadenas, simbolos del programa)
 * Cada cadena es el equivalente de:  NOMBRE DB 'texto',0Ah,'$'
 *===========================================================================*/
static const char MSG_BIENVENIDA[] =
    "\n*** Bienvenido al programa de macros en ensamblador ***\n"; /* DB bienvenida */
static const char MSG_PEDIR[]      = "\nPresione cualquier tecla: ";   /* DB solicitud  */
static const char MSG_MOSTRAR[]    = "\nLa tecla que presiono fue: ";  /* DB resultado  */
static const char MSG_REPETIR[]    = "Desea repetir? (S/N): ";        /* DB pregunta   */
static const char MSG_SALTO[]      = "\n";                            /* DB salto linea*/
static const char MSG_DESPEDIDA[]  = "\nFin del programa. Hasta luego!\n"; /* DB final */

/*============================================================================
 * .CODE  : segmento de codigo - cuerpo principal del programa
 *===========================================================================*/
int main(void)                                  /* MAIN PROC (punto de entrada)        */
{
    char tecla;                                 /* TECLA DB ? : tecla leida            */
    char respuesta;                             /* RESP  DB ? : respuesta S/N          */

    IMPRIMIR_CADENA(MSG_BIENVENIDA);            /* Muestra el mensaje de bienvenida    */

    do {                                        /* CICLO: inicio de la repeticion      */
        IMPRIMIR_CADENA(MSG_PEDIR);             /* Solicita una tecla al usuario       */
        tecla = LEER_CARACTER();                /* Lee la tecla (queda en 'tecla')     */

        IMPRIMIR_CADENA(MSG_MOSTRAR);           /* Texto "La tecla que presiono fue"   */
        IMPRIMIR_CARACTER(tecla);               /* Despliega la tecla leida            */
        IMPRIMIR_CADENA(MSG_SALTO);             /* Salto de linea                      */

        do {                                    /* PREGUNTA: repite hasta S o N        */
            IMPRIMIR_CADENA(MSG_REPETIR);       /* Pregunta si desea repetir           */
            respuesta = LEER_CARACTER();        /* Lee la respuesta del usuario        */
            IMPRIMIR_CADENA(MSG_SALTO);         /* Salto de linea                      */
            if (respuesta >= 'a' && respuesta <= 'z') /* Es minuscula?                 */
                respuesta &= MASCARA_MAY;       /* AND AL,0DFh: la pasa a mayuscula    */
        } while (respuesta != TECLA_SI && respuesta != TECLA_NO); /* Valida S/N        */

    } while (respuesta == TECLA_SI);            /* CMP AL,'S' / JE CICLO               */

    IMPRIMIR_CADENA(MSG_DESPEDIDA);             /* Muestra el mensaje final            */

    return 0;                                   /* Equivale a MOV AX,4C00h / INT 21h   */
}                                               /* MAIN ENDP / END MAIN: fin del fuente*/