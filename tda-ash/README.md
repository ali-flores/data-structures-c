<div align="right">
<img width="32px" src="img/algo2.svg">
</div>

# TDA HASH

## Repositorio de (Ali Flores) - (106238) - (aaflores@fi.uba.ar)

- Para compilar:

```bash
make pruebas_chanutron
```

- Para ejecutar:

```bash
./pruebas_chanutron
```

- Para ejecutar con valgrind:
```bash
valgrind ./pruebas_chanutron
```
---
##  ESTRUCTURAS

### par_t
```c
typedef struct par par_t;

struct par {
	char *clave;
	void *valor;
	par_t *siguiente;
};
```
La estructura par_t esta compuesta por:
- un ```char *``` el cual es un string que representa la clave.
- un ```void *``` el cual representa el valor/elemento que quiero guardar. 
- un ```par_t *``` el cual representa el siguiente par enlazado.

A continuacion muestro un mapa de memoria de la estructura par_t:

<div align="center">
<img width="70%" src="img/estructura_par.svg">
</div>

La siguiente imagen representa pares enlazados

<div align="center">
<img width="70%" src="img/estructura_pares.svg">
</div>

### hash_t
```c
typedef struct hash hash_t;

struct hash {
	size_t cantidad;
	size_t capacidad;
	par_t **tabla;
};
```
La estructura hash_t esta compuesta por:
- un ```size_t``` que es la cantidad de pares(claves/valor) que tengo almacenados.
- un ```size_t``` que es la capacidad de pares(claves/valores) que podria tener. Este capacidad podria crecer cuando se realiza un rehash. 
- un ```par_t **``` el cual representa un arreglo de par_t *, en el cual cada par_t * apunta a los pares(clave/valor).

A continuacion muestro un mapa de memoria de la estructura hash_t:

<div align="center">
<img width="70%" src="img/estructura_hash.svg">
</div>

---
##  FUNCIONAMIENTO
A continuacion mostramos un diagrama de flujo para cada primitiva, en el que se muestra brevemente como funciona dichas funciones.

En nuestro, es un hash abierto(direccionamiento cerrado), en el cual las colisones se manejan almacenando todos los elementos que tienen el mismo valor hash en la misma ubicación de la tabla hash.

```c
hash_t *hash_crear(size_t capacidad);
```
<div align="center">
<img width="70%" src="img/crear.svg">
</div>

```c
hash_t *hash_insertar(hash_t *hash, const char *clave, void *elemento, void **anterior)
```
<div align="center">
<img width="70%" src="img/insertar.svg">
</div>


```c
void *hash_quitar(hash_t *hash, const char *clave);
```
<div align="center">
<img width="70%" src="img/quitar.svg">
</div>

```c
void *hash_obtener(hash_t *hash, const char *clave);
```
<div align="center">
<img width="70%" src="img/obtener.svg">
</div>

```c
bool hash_contiene(hash_t *hash, const char *clave);
```
<div align="center">
<img width="70%" src="img/contiene.svg">
</div>

```c
size_t hash_cantidad(hash_t *hash);
```
<div align="center">
<img width="70%" src="img/cantidad.svg">
</div>

```c
void hash_destruir(hash_t *hash);
```
<div align="center">
<img width="70%" src="img/destruir.svg">
</div>

```c
void hash_destruir_todo(hash_t *hash, void (*destructor)(void *));
```
<div align="center">
<img width="70%" src="img/destruir_todo.svg">
</div>

```c
size_t hash_con_cada_clave(hash_t *hash,
			   bool (*f)(const char *clave, void *valor, void *aux),
			   void *aux);
```
<div align="center">
<img width="70%" src="img/con_cada_clave.svg">
</div>


---
##  COMPLEJIDADES

### hash_crear:
La ```complejidad``` de la creacion es tiene complejidad ```O(1)```, (suponiendo que internamente la funcion calloc es O(1)), puedo solo debe debe crear la tabla segun el parametro capacidad y haces asignaciones.


### hash_insertar:

La ```complejidad``` de la inserción en una tabla de hash abierta depende en gran medida de cómo se manejan las colisiones. En el caso ideal, donde no hay colisiones, la inserción podría ser O(1), ya que simplemente implica calcular el índice de hash y colocar el elemento en esa ubicación. Sin embargo, si hay colisiones y se utiliza una estructura de datos como una lista enlazada(en mi casi pares enlazados) para manejarlas, la complejidad podría ser ```O(k)```, donde k es la longitud promedio de la lista enlazada en la posición de la tabla hash.

### hash_quitar:

La ```complejidad``` de la quitar es similar a la inserción, depende de cómo se manejan las colisiones. En el mejor caso, donde no hay colisiones, la eliminación podría ser O(1). Si hay colisiones y se utiliza una lista enlazada, la complejidad podría ser ```O(k)```.


### hash_obterner:

La ```complejidad``` de obtener/buscar implica calcular el índice de hash y luego buscar en la estructura de datos asociada (por ejemplo, una lista enlazada) si hay colisiones. La complejidad de la búsqueda también dependerá de la longitud promedio de las listas enlazadas y podría ser ```O(k)``` en el peor caso.

### hash_contiene:

La ```complejidad``` de contiene es simliar a obtener ```O(k)``` , pues es la misma funcion solo que esta indica si hay un valor asosciado a la clave.

### hash_cantidad:

La ```complejidad``` de cantidad es ```O(1)``` , pues solo debo devolver un parametro de la estructura hash_t

### hash_destruir_todo:

La ```complejidad``` de destruir todo es ```O(n)```, pues debo recorrer todos los pares claves/valores, y debo aplicarle la funcion destructora a cada par.
### hash_destruir:

La ```complejidad``` es similar a destruir_todo, es ```O(n)```, pues debo recorrer todos los pares claves/valores.

### hash_con_cada_clave:

La ```complejidad``` es ```O(n)``` , pues en el peor caso debo recorrer todos los pares claves/valores y aplicarles la funcion f.

## PARTE TEÓRICA

Explicá teóricamente (y por favor usando diagramas):

   - Qué es un diccionario
   - Qué es una función de hash y qué características debe tener
   - Qué es una tabla de Hash y los diferentes métodos de resolución de colisiones vistos (encadenamiento, probing, zona de desborde)

### Qué es un diccionario:

Un ```diccionario``` es un libro que contiene palabras ordenadas alfabéticamente, junto con sus definiciones.

En terminos de ```estructura de datos```, un diccionario es una colección de pares clave/valor. Que permite almacenar y recuperar valores asociados a claves de manera eficiente.

(agregar imagen diccionario)

### Qué es una función de hash y qué características debe tener:

Una ```funcion hash``` en una funcion matematica que recibe una clave(puede ser una cadena de caracteres o un numero), y lo transforma en un numero. Dicha función es utilizada para indexar datos en estructuras llamadas tablas hash.

caracteristicas:
- cada clave repetida que recibe la funcion hash tiene que parar al mismo numero.
- El cálculo de la función hash debe ser eficiente y rápido
- Idealmente, las salidas de una función hash deberían distribuirse uniformemente en el espacio de salida. Esto para evitar que se generen multiples colisiones.

### Qué es una tabla de Hash y los diferentes métodos de resolución de colisiones vistos (encadenamiento, probing, zona de desborde):

Una ```tabla hash``` es una estructura de datos que utiliza una función hash para asociar claves a valores. La función hash toma una clave como entrada y devuelve un índice en el que se almacena el valor asociado a esa clave. Esta técnica se utiliza para implementar tablas de búsqueda eficientes, donde las operaciones de inserción, búsqueda y eliminación tienen un tiempo promedio constante, es decir, O(1). 

Hay dos tipos de hash: "abierto" y "cerrado" se refiere a cómo se manejan las colisiones en una tabla hash.

```Hash Abierto:```

Definición: En un enfoque de hash abierto, las colisiones se manejan almacenando todos los elementos que tienen el mismo valor hash en la misma ubicación de la tabla hash.

Colisiones: Cuando hay una colisión, se utiliza alguna forma de estrategia para encontrar la siguiente ubicación disponible en la misma cadena.

Ejemplo de resolucion de colisiones:

- ```Encadenamiento (Chaining):``` En este método, cada celda de la tabla de hash almacena una lista enlazada de todos los elementos que tienen el mismo valor hash (es decir, colisionan). Cuando se produce una colisión, se agrega el nuevo elemento al final de la lista enlazada correspondiente. 

```Hash Cerrado:```

Definición: En un enfoque de hash cerrado, las colisiones se manejan colocando el elemento en la siguiente ubicación disponible en la tabla hash.

Colisiones: Cuando hay una colisión, se busca en la tabla para encontrar la siguiente celda disponible.

Ejemplo de resolucion de colisiones:

- ```Exploración Lineal (Linear Probing):```  Si ocurre una colisión, se busca la siguiente celda vacía en la tabla hash. Esto se repite hasta encontrar una celda vacía. Al buscar un elemento, si la celda calculada no contiene el elemento buscado, se busca en las siguientes celdas en una secuencia lineal.

- ```Exploración Cuadrática (Quadratic Probing):``` Similar a la exploración lineal, pero en lugar de buscar en celdas contiguas, se busca en celdas con una secuencia cuadrática. Esto ayuda a reducir la agrupación de claves en la tabla.

- ```Doble Hashing (Double Hashing):``` En este método, se utiliza una segunda función hash como parte del proceso de búsqueda de una celda vacía cuando se produce una colisión. Esto permite una distribución más uniforme de los elementos en la tabla.