# Get Next Line ENGLISH
This project was created as part of the 42 curriculum by alaorden.

## Description
The goal of this project is to create a function that reads a text file line by line. Every time you call the function, it gives you the next line available in the file. This project is key to understanding how data is read from a disk and how to manage memory efficiently using static variables.

## Compiling
To compile this project, you must define a BUFFER_SIZE. This number tells the program how many characters to read at a time.

Use the following command: 
### cc -Wall -Werror -Wextra -D BUFFER_SIZE=42 *.c || cc -Wall -Werror -Wextra -D BUFFER_SIZE=42 *bonus.c

## Execution
1. To use it in your code, simply call the function using a file descriptor (fd):

2. Call get_next_line(fd) to get one line.

3. Repeat the call to get the following lines.

Important: You are responsible for using free() on the string returned by the function to prevent memory leaks.

## Algorithm Explanation
The main challenge is that the computer might read more text than one line requires.

The Static Variable (The "Safe"): We use a static variable, which acts like a persistent memory box. Unlike normal variables, it doesn't disappear when the function ends. It keeps the "leftover" text safe for the next time you call the function.

Reading and Joining: The function reads a chunk of text. It keeps joining these chunks into our "Safe" until it sees a newline character (\n) or the end of the file.

The Split: Once we have a full line:

We extract everything up to the \n to return it to the user.

We update the "Safe" by removing the part we just returned, keeping only the leftover text for the next call.

Cleanup: If there is nothing left to read and the "Safe" is empty, the function cleans up the memory and returns NULL.

## Resources
File Descriptors: Understanding how Unix systems identify open files.

Static Variables: How to maintain data state between multiple function calls.

Memory Allocation: Managing the heap with malloc and free to handle unknown text lengths.

## Use of AI
AI was used in this project for the following tasks:

Documentation Design: Organizing the README structure to meet specific school requirements.

Conceptual Clarity: Simplifying the explanation of the static variable logic for a general audience.

Code Review: Checking for edge cases in memory management and pointer logic.

--------------------------------------------------------------------------------------------------

# Get Next Line ESPAÑOL
Este proyecto fue creado como parte del plan de estudios de 42 por alaorden.

## Descripción
El objetivo de este proyecto es crear una función que lea un archivo de texto línea por línea. Cada vez que llamas a la función, esta te devuelve la siguiente línea disponible en el archivo. Este proyecto es clave para entender cómo se leen los datos desde un disco y cómo gestionar la memoria de manera eficiente utilizando variables estáticas.

## Compilación
Para compilar este proyecto, debes definir un BUFFER_SIZE (tamaño del búfer). Este número indica al programa cuántos caracteres debe leer a la vez.

Usa el siguiente comando: 
### cc -Wall -Werror -Wextra -D BUFFER_SIZE=42 *.c || cc -Wall -Werror -Wextra -D BUFFER_SIZE=42 *bonus.c

## Ejecución
1. Para usarla en tu código, simplemente llama a la función utilizando un descriptor de archivo (fd).

2. Llama a get_next_line(fd) para obtener una línea.

3. Repite la llamada para obtener las siguientes líneas.

Importante: Eres responsable de usar free() en la cadena devuelta por la función para prevenir fugas de memoria (memory leaks).

## Explicación del Algoritmo
El desafío principal es que el ordenador puede leer más texto del que requiere una sola línea.

La Variable Estática (La "Caja Fuerte"): Usamos una variable estática, que actúa como una caja de memoria persistente. A diferencia de las variables normales, no desaparece cuando la función termina. Mantiene el texto "sobrante" a salvo para la próxima vez que llames a la función.

Lectura y Unión: La función lee un fragmento de texto. Continúa uniendo estos fragmentos en nuestra "Caja Fuerte" hasta que encuentra un carácter de nueva línea (\n) o el final del archivo.

La División (The Split): Una vez que tenemos una línea completa:

Extraemos todo hasta el \n para devolvérselo al usuario.

Actualizamos la "Caja Fuerte" eliminando la parte que acabamos de devolver, conservando solo el texto sobrante para la siguiente llamada.

Limpieza: Si no queda nada por leer y la "Caja Fuerte" está vacía, la función limpia la memoria y devuelve NULL.

## Recursos
Descriptores de Archivo: Entender cómo los sistemas Unix identifican los archivos abiertos.

Variables Estáticas: Cómo mantener el estado de los datos entre múltiples llamadas a funciones.

Asignación de Memoria: Gestionar el heap con malloc y free para manejar longitudes de texto desconocidas.

## Uso de IA
Se utilizó IA en este proyecto para las siguientes tareas:

Diseño de Documentación: Organizar la estructura del README para cumplir con los requisitos específicos de la escuela.

Claridad Conceptual: Simplificar la explicación de la lógica de la variable estática para una audiencia general.

Revisión de Código: Comprobar casos límite (edge cases) en la gestión de memoria y la lógica de punteros.