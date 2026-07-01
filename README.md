# Manual y Construcción de la Minishell

## Instrucciones de Construcción

Para compilar y construir la minishell, sigue estos pasos:

1. **Requisitos previos**:
   - Asegúrate de tener un compilador de C++ instalado, como `g++`.

2. **Compilación básica**:
   - Ejecuta el siguiente comando en el terminal para compilar el programa:
     ```bash
     g++ minishell.cpp -o minishell
     ```
     Aqui `minishell.cpp` es el fichero fuente y `minishell` el ejecutable. Cambia el nombre si el fichero tiene un nombre diferente. Tambien puedes cambiar el nombre del ejecutable.
     ```

3. **Generación del ejecutable**:
   - El comando generará un ejecutable en el directorio actual.

5. **Dependencias externas**:
   - Este programa no requiere librerías externas, solo la biblioteca estándar de C++.

---

## Manual de Uso

### Descripción General

La **minishell** puede ejecutarse en dos modos:

1. **Modo interactivo**: El usuario introduce los comandos directamente en la terminal.
2. **Modo por guiones/scripts**: El programa recibe uno o más guiones como argumentos. Estos guiones contienen comandos que se ejecutan de manera secuencial.

---

### Modo Interactivo

1. **Iniciar la minishell**:
   - Ejecuta el programa sin argumentos:
     ```
     ./minishell
     ```

2. **Prompt**:
   - La minishell mostrará un prompt con la ruta actual del directorio de trabajo. Por ejemplo:
     ```
     /home/user:
     ```

3. **Ejecutar comandos**:
   - Ingresa comandos directamente en la terminal. Por ejemplo:
     - Listar archivos:
       ```
       ls -l
       ```
     - Crear un directorio:
       ```
       mkdir dir1
       ```

4. **Salir del modo interactivo**:
   - Para terminar la minishell, ingresa el comando:
     ```
     salir
     ```

---

### Modo por guiones/scripts

1. **Crear un guion**:
   - Crea un fichero con extension .sh con los comandos que deseas ejecutar, uno por línea. Ejemplo del archivo `guion.sh`:
     ```
     echo "Hola Mundo"
     ls -l
     mkdir hola
     salir
     ```

2. **Ejecutar el guion**:
   - Proporciona el guion como argumento al ejecutar la minishell:
     ```
     ./minishell guion.sh
     ```

3. **Ejecutar múltiples guiones**:
   - Puedes proporcionar varios guiones como argumentos para ejecutarlos secuencialmente:
     ```
     ./minishell guion1.sh guion2.sh
     ```

4. **Comentarios**:
   - Todo el texto que le siga a un caracter `#` es ignorado.

---

### Cómo detener la ejecución de la Minishell

1. **En modo interactivo**:
   - Escribe el comando:
     ```
     salir
     ```
     Esto cerrará la minishell.

2. **En modo por guiones/scripts**:
   - Si un archivo de comandos contiene `salir`, la ejecución del guion se detendrá inmediatamente. Los guiones restantes no se ejecutarán.

---

