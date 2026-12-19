# CS-300-Estructuras-Algoritmos
Portafolio de estructuras de datos y algoritmos - SNHU
Portafolio de proyectos ABCU
Este repositorio reúne el análisis de estructuras de datos del Proyecto Final I y el programa de asesoramiento académico del Proyecto Final II. El programa permite cargar la información de los cursos desde un archivo CSV, mostrar los cursos en orden alfanumérico y consultar sus títulos y prerrequisitos.
Artefactos
- [Análisis de tiempo de ejecución y memoria](Analisis_tiempo_memoria.md): comparación de vectores, tablas hash y árboles binarios de búsqueda.
- [ProjectTwo.cpp](ProjectTwo.cpp): programa en C++ que utiliza un árbol binario de búsqueda y un recorrido InOrder para imprimir los cursos ordenados.
Reflexión
¿Cuál fue el problema que estaba resolviendo en los proyectos de este curso?

El objetivo era facilitar el acceso a la información de los cursos de la Universidad ABCU para los asesores académicos. El programa debía importar los datos, organizar los cursos por su código y permitir consultar sus nombres y prerrequisitos sin necesidad de revisar manualmente el archivo.

¿Cómo abordé el problema?

El trabajo se dividió en una etapa de diseño con pseudocódigo y análisis de complejidad, y una etapa de implementación y pruebas. Se compararon vectores, tablas hash y árboles binarios de búsqueda, y se eligió el árbol porque su recorrido InOrder permite imprimir los cursos en orden alfanumérico sin un ordenamiento adicional. Comprender las estructuras de datos permite elegir una solución de acuerdo con las operaciones que requiere el programa.

¿Cómo superé los obstáculos que encontré?

Durante las pruebas se revisaron casos como entradas inválidas, consultas de cursos inexistentes y archivos con columnas vacías de prerrequisitos. Para comprobar el funcionamiento, ejecuté el programa con el archivo oficial de ABCU, cargué los cursos, consulté la información y revisé el resultado de las opciones del menú.

¿De qué manera este proyecto amplió mi enfoque en el diseño de software?

El proyecto me permitió comprender que un programa no solo debe producir el resultado esperado, sino que también debe considerar cómo organiza los datos, cuánto tiempo requiere para procesarlos y cómo responde ante entradas incorrectas. El pseudocódigo permite definir estos aspectos antes de comenzar con la implementación.

¿Cómo evolucionó mi enfoque hacia programas mantenibles, legibles y adaptables?

Pude observar la importancia de separar las responsabilidades del programa en funciones específicas, como la carga de datos, la búsqueda y la impresión de cursos. Los nombres descriptivos, los comentarios que explican la lógica y la validación de entradas facilitan la comprensión del código y permiten modificar una función sin alterar innecesariamente el resto del programa.
