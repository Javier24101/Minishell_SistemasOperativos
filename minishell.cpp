// Nombre autor: Javier Rincón Vivero
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <cstdlib>
#include <cstring>
#include <sys/wait.h>
#include <fcntl.h>

using namespace std;
void getredir(char *str, char *&in, char *&out);
char *strtrim(char *str);
int trocear_linea(char *str, const char *delim, char **&parts);
void ejecutar(char comando[]);
void read(char str[], int tam);
void ignorar_comentarios(char comando[]);
const int MAX_CARACTERES = 255;
int main(int argc, char *argv[])
{
    char comando[MAX_CARACTERES + 1];

    switch (argc)
    {
    case 1: // en caso de recibir un solo parametro: modo interactivo
        cout << get_current_dir_name() << ": ";
        read(comando, MAX_CARACTERES);
        while (strcmp(comando, "salir") != 0)
        {
            ejecutar(comando);
            cout << get_current_dir_name() << ": ";
            read(comando, MAX_CARACTERES);
        }
        break;
    default: // como con guiones
        int i;
        ifstream entrada;
        for (int i = 1; i < argc; i++)
        { // recorre todos los guiones
            entrada.open(argv[i]);
            if (entrada.fail())
            {
                cerr << "No puede abrirse el archivo " << argv[i] << endl;
                exit(2);
            }
            else
            {
                entrada.getline(comando, MAX_CARACTERES, '\n');
                while (!entrada.eof() && strcmp(comando, "salir") != 0)
                {
                    ejecutar(comando);
                    entrada.getline(comando, MAX_CARACTERES, '\n');
                }
                entrada.close();
            }
        }
    }
    exit(0);
}
void ejecutar(char comando[])
{
    char **trozos_cmd;
    char **trozos_tub;
    char **trozos_linea;
    char **trozos_izquierda;
    char **trozos_derecha;
    char *in, *out;
    char *in1, *out1;
    char *in2, *out2;
    int num, num_1, num_2;
    ignorar_comentarios(comando); // Para ignorar todo el texto que siga a '#' en una misma linea
    int numComamndosLinea = trocear_linea(comando, ";", trozos_linea); // separamos los comandos en una misma linea
    for (int i = 0; i < numComamndosLinea; ++i)                        // para cada comando en una misma linea:
    {
        int trozos = trocear_linea(trozos_linea[i], "|", trozos_tub); // se separan los comandos entre la tuberia (en el caso que tenga)
        if (trozos == 2)                                              // caso con tuberia
        {
            int tuberia[2];
            if (pipe(tuberia) == -1) // creamos la tuberia
            {
                perror("No se ha podido crear la tuberia");
                exit(-1);
            }

            pid_t pid1 = fork(); // se crea un proceso hijo para poder ejecutar el execvp para la parte izquierda de la tuberia sin que se borre todo lo demas
            switch (pid1)
            {
            case -1:
                perror("No se ha podido crear el proceso");
                exit(1);
                break;

            case 0:
                close(tuberia[0]);
                if (dup2(tuberia[1], 1) == -1)
                {
                    perror("No se ha podido redireccionar stdout");
                    exit(2);
                }
                close(tuberia[1]);
                getredir(trozos_tub[0], in1, out1);                          // se obtienen las redirecciones de el comando en las variables in1 (entrada), out1 (salida)
                num_1 = trocear_linea(trozos_tub[0], " ", trozos_izquierda); // se eliminan los espacios en blanco de la parte izquierda de la tuberia
                if (in1 != NULL)                                             // procesamiento de la redirecicon de entrada
                {
                    close(0);
                    int fd = open(in1, O_RDONLY);
                    if (fd != 0)
                    {
                        perror("No se ha podido abrir el archivo con el descriptor 0");
                        exit(-1);
                    }
                }
                execvp(trozos_izquierda[0], trozos_izquierda);        // ejecutamos el comanddo a la izquierda de la tuberia
                perror("No se ha podido ejecutar el primer mandato"); // mensaje de error por si no se ejecuta
                exit(3);

                break;
            }

            pid_t pid2 = fork(); // se crea otro proceso hijo para poder ejecutar el execvp para la parte derecha de la tuberia sin que se borre todo lo demas
            switch (pid2)
            {
            case -1:
                perror("No se ha podido crear el proceso");
                exit(1);
                break;

            case 0:
                close(tuberia[1]);
                if (dup2(tuberia[0], 0) == -1)
                {
                    perror("No se ha podido redireccionar stdin");
                    exit(2);
                }
                close(tuberia[0]);
                getredir(trozos_tub[1], in2, out2);                        // se obtienen las redirecciones de el comando en las variables in2 (entrada), out2 (salida)
                num_2 = trocear_linea(trozos_tub[1], " ", trozos_derecha); // se eliminan los espacios en blanco de la parte derecha de la tuberia
                if (out2 != NULL)                                          // procesamiento de la redirecicon de salida
                {
                    close(1);
                    int fd = open(out2, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                    if (fd == -1)
                    {
                        perror("No se ha podido crear el archivo");
                        exit(-1);
                    }
                }
                execvp(trozos_derecha[0], trozos_derecha);             // ejeutamos la parte derecha de la tuberia
                perror("No se ha podido ejecutar el segundo mandato"); // mensaje de error por si no se ejecuta
                exit(3);

                break;
            }
            // cerramos entrada y salida de la tuberia
            close(tuberia[0]);
            close(tuberia[1]);
            wait(NULL); // Se espera a que termine un proceso hijo
            wait(NULL); // Se espera a que termine otro procreso hijo
        }
        if (trozos == 1)
        {
            getredir(trozos_linea[i], in, out);                    // obtenemos las redirecciones tanto de salida como de entrada
            num = trocear_linea(trozos_linea[i], " ", trozos_cmd); // se quitan los espacios en blanco
            if (strcmp(trozos_cmd[0], "cd") == 0)                  // si el comando empieza por cd
            {
                if (num == 1 || strcmp(trozos_cmd[1], "~") == 0) // si el comando es cd o cd ~
                {
                    chdir("/home"); // se cambia de directorio al /home
                    return;
                }
                else
                {
                    if (chdir(trozos_cmd[1]) == 0) // si el directorio al que se quiere acceder mediante cd no existe
                    {
                        return; // En el caso de que se ejecute correctamente, no temrina el codigo, sino que se puede volver a escribir otro comando
                    }
                    else
                    {
                        perror("No se ha podido ejecutar el comando cd"); // En el caso de que se haya un error, no temrina el codigo, sino que se lanza un mensaje de error y se puede volver a escribir otro comando
                        return;
                    }
                }
            }
            pid_t pid = fork(); // se crea un proceso hijo que ejecute el comando y no se borre el resto del codigo
            switch (pid)
            {
            case -1:
                perror("No se ha podido crear un proceso");
                break;
            case 0:
                if (out != NULL) // procesamiento de la redireccion de salida
                {
                    close(1);
                    int fd = open(out, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                    if (fd == -1)
                    {
                        perror("No se ha podido crear el fichero");
                        exit(2);
                    }
                }
                if (in != NULL) // procesamiento de la redireccion de entrada
                {
                    close(0);
                    int fd = open(in, O_RDONLY);
                    if (fd == -1)
                    {
                        perror("No se ha podido leer el fichero");
                        exit(2);
                    }
                }
                execvp(trozos_cmd[0], trozos_cmd); // se ejecuta el comando
                perror("No se ha podido ejecutar la función execvp");
                free(trozos_cmd);
                exit(-1);
            default:
                wait(NULL); // espera al proceso hijo
            }
        }
    }
}
void ignorar_comentarios(char comando[])
{
    int i = 0;
    while (comando[i] != '\0')
    {
        if (comando[i] == '#')
        {
            comando[i] = '\0';
            break;
        }
        i++;
    }
}
int trocear_linea(char *str, const char *delim, char **&parts)
{
    parts = (char **)malloc(sizeof(char *));
    parts[0] = NULL;
    if (str == NULL)

        return 0; // caso que no recibamos str

    int numParts = 0;
    int i = 0;
    while (str[i] != '\0')
    {

        int j = i;

        // recorrer str hasta encontrar un delimitador o el final

        while (str[j] != '\0' && strchr(delim, str[j]) == NULL)
        {

            j++;
        }

        if (str[j] != '\0')
        { // Si no se ha llegado al final

            str[j] =

                '\0'; // terminar la subcadena, sustituir el delimitador por un '\0'

            j++;
            // Avanzar al siguiente caracter de la cadena str
        }

        if (str[i] != '\0')
        { // Si la subcadena tiene caracteres

            // actualizar trozos

            numParts++;

            parts = (char **)realloc(parts, (numParts + 1) * sizeof(char *));

            parts[numParts - 1] = &str[i];

            parts[numParts] = NULL; // necesario para usar después con execvp
        }

        i = j; // Para continuar con el siguiente trozo
    }
    return numParts;
}
void read(char str[], int tam)
{
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(256, '\n');
    }
    cin.getline(str, tam + 1);
}
void getredir(char *str, char *&in, char *&out)
{
    in = NULL;
    out = NULL;
    char *aux;
    aux = str;
    while (*aux != '\0')
    {
        switch (*aux)
        {
        case '<':
            *aux = '\0';
            aux++;
            in = aux;
            break;
        case '>':
            *aux = '\0';
            aux++;
            out = aux;
            break;

        default:
            aux++;
            break;
        }
    }
    in = strtrim(in);
    out = strtrim(out);
    if (in && *in == '\0')
    {
        in = nullptr;
    }
    if (out && *out == '\0')
    {
        out = nullptr;
    }
}
char *strtrim(char *str)
{
    if (str == NULL)
        return NULL;
    // Avanza por la izquierda
    while (*str == ' ' || *str == '\t')
    {
        str++;
    }
    // Avanza por la derecha
    char *auxi = str + strlen(str) - 1;
    while (auxi > str &&
           (*auxi == ' ' || *auxi == '\t'))
    {
        auxi--;
    }
    // Poner el carácter de fin de cadena
    *(auxi + 1) = '\0';
    // Devuelve la dirección del nuevo string
    return str;
}