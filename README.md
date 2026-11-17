# Lista Simplificada Ligada Enlazada en C (`Singly Linked List`)

**Autor:** Joel Morales Gutiérrez  
**Materia:** Algoritmos y Estructuras de Datos  
**Institución:** Unidad Profesional Interdisciplinaria de Ingeniería "Alejo Peralta" Puebla (UPIIP - IPN)

---

## Descripción del Proyecto

Este repositorio contiene el código fuente en lenguaje C, los ejemplos prácticos de operaciones fundamentales y el **reporte técnico en LaTeX** sobre el tema **Lista Simplificada Ligada Enlazada (Singly Linked List)** visto en clase.

### Conceptos Cubiertos
1. **Arreglos Estáticos vs. Listas Enlazadas:** Diferencias de disposición en memoria RAM (contigua vs. dispersa), acceso $\mathcal{O}(1)$ vs. $\mathcal{O}(n)$, y redimensionamiento dinámico.
2. **Estructura Autorreferenciada (`struct node`):** Encapsulamiento de datos heterogéneos (`int a`, `double b`) y apuntador al nodo sucesor (`struct node *next`), incluyendo alineación de memoria (*struct padding* de 24 bytes en 64 bits).
3. **Enlace Híbrido (Stack + Heap):** Construcción de 4 nodos estáticos en el *Stack* (`node_1` a `node_4`) enlazados con un 5.º nodo dinámico reservado en el *Heap* mediante `malloc(sizeof(node_t))` y liberado de forma segura con `free()`.
4. **Búsqueda Secuencial (`BuscarLista`):** Traza paso a paso de complejidad $\mathcal{O}(n)$ tanto para búsquedas exitosas como infructuosas (retorno `NULL`).
5. **Extensión a Pilas (`Stack` LIFO):** Uso del puntero de cabeza (`first_ptr` / `top`) para operaciones `Push` (`insertar_inicio`) y `Pop` (`eliminar_inicio`) en tiempo constante $\mathcal{O}(1)$.

---

## Estructura del Repositorio

```text
lista-simplemente-enlazada/
├── src/
│   ├── main.c                   # Código base de clase (4 nodos en Stack + 5to nodo en Heap con malloc)
│   └── ejemplos_operaciones.c   # Ejemplos completos: insertar_inicio, insertar_final, BuscarLista, Pop y free
├── reporte/
│   └── reporte_lista_enlazada.tex # Reporte profesional en LaTeX con diagramas TikZ, tablas y código
├── notas_clase.html             # Infografía técnica interactiva de lo visto en clase
└── README.md                    # Documentación general e instrucciones de compilación
```

---

## Compilación y Ejecución del Código en C

Requisitos: Compilador `gcc` (MinGW / Linux / macOS).

### 1. Código principal visto en clase (`src/main.c`)
```bash
gcc -Wall -Wextra -std=c11 src/main.c -o main_lista
./main_lista
```

### 2. Programa de ejemplos prácticos (`src/ejemplos_operaciones.c`)
```bash
gcc -Wall -Wextra -std=c11 src/ejemplos_operaciones.c -o ejemplos_lista
./ejemplos_lista
```

---

## Compilación del Reporte en LaTeX

Para generar el PDF a partir de `reporte/reporte_lista_enlazada.tex` (compatible con **Overleaf**, **TeX Live** o **MiKTeX**):

```bash
cd reporte
pdflatex reporte_lista_enlazada.tex
pdflatex reporte_lista_enlazada.tex
```
*(Se ejecuta dos veces para actualizar la tabla de contenidos y las referencias cruzadas).*
