<div align="right">
<img width="32px" src="img/algo2.svg">
</div>

# TDA LISTA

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
##  FUNCIONAMIENTO

### Estructuras:

#### nodo_t

```c
typedef struct nodo {
	void *elemento;
	struct nodo *siguiente;
} nodo_t;
```
La estructura nodo_t esta compuesta por un `void *elemento` el cual almacenara el dato que nos interesa, y un `struct nodo *siguiente`, que apuntara a otro nodo que tambien almacenará otro elemento (Si, el nodo está compuesto por otro nodo)

<div align="center">
<img width="70%" src="img/estructura_nodo.svg">
</div>

#### lista_t

```c
struct lista {
	nodo_t *nodo_inicio;
	nodo_t *nodo_final;
	size_t cantidad;
};
typedef struct lista lista_t;
```
La estructura lista_t esta compuesta por `size_t cantidad` que indica el tamaño de la lista, que seria la cantidad de nodos enlazados que hay. La lista tambien tiene `nodo_t *nodo_inicio` y `nodo_t *nodo_final`, los cuales apuntan a al nodo inicio y final, esto nos permitirá obtener funciones con complejidad O(1) en vez de O(n).

<div align="center">
<img width="70%" src="img/estructura_lista.svg">
</div>

#### lista_iterador_t
```c
struct lista_iterador {
	nodo_t *actual;
};
typedef struct lista_iterador lista_iterador_t;
```

La estructura lista_iterador está compuesta por `nodo_t *actual`, el cual es mas que suficiente para las funciones pedidas en el tda.

<div align="center">
<img width="70%" src="img/estructura_iterador.svg">
</div>

---

##  FUNCIONES PEDIDAS

### Funciones de lista_t:

```c
lista_t *lista_crear();

lista_t *lista_insertar(lista_t *lista, void *elemento);

void *lista_primero(lista_t *lista);

void *lista_ultimo(lista_t *lista);

bool lista_vacia(lista_t *lista);

size_t lista_tamanio(lista_t *lista);

```
La ***complejidad algoritmica*** de estas funciones es ***O(1)***, pues solo tengo que acceder al elemento del nodo inicio o nodo final, o acceder la cantidad de la lista.

```c
lista_t *lista_insertar_en_posicion(lista_t *lista, void *elemento,
				    size_t posicion);

void *lista_quitar(lista_t *lista);

void *lista_quitar_de_posicion(lista_t *lista, size_t posicion);

void *lista_elemento_en_posicion(lista_t *lista, size_t posicion);

void *lista_buscar_elemento(lista_t *lista, int (*comparador)(void *, void *),
			    void *contexto);

void lista_destruir(lista_t *lista);

void lista_destruir_todo(lista_t *lista, void (*funcion)(void *));

size_t lista_con_cada_elemento(lista_t *lista, bool (*funcion)(void *, void *),
			       void *contexto);

```
La ***complejidad algoritmica*** de estas funciones es ***O(n)***, pues en todas, en el peor de los casos, debo recorrer toda la lista.
Aclaracion: La funcion lista quitar, que elimina el ultimo elemento, es O(n) a pesar de tener un nodo final, pues necesitaria tener una referencia al "nuevo nodo ultimo" , que seria el anteultimo, asi que debo recorrer toda la lista.

### Funciones de lista_iterador_t:

```c
lista_iterador_t *lista_iterador_crear(lista_t *lista);

bool lista_iterador_tiene_siguiente(lista_iterador_t *iterador);

bool lista_iterador_avanzar(lista_iterador_t *iterador);

void *lista_iterador_elemento_actual(lista_iterador_t *iterador);

void lista_iterador_destruir(lista_iterador_t *iterador);
```
La ***complejidad algoritmica*** de estas funciones es ***O(1)***, pues en ninguna tengo que recorrer la lista.


### Funciones de pila_t y cola_t

En estas funciones para implementarlas se reutilizo funciones de lista_t y se realizo los respectivos casteos para que recibe o devuelve una pila_t o cola_t.
```c
pila_t *pila_crear();
cola_t *cola_crear();

pila_t *pila_apilar(pila_t *pila, void *elemento);
cola_t *cola_encolar(cola_t *cola, void *elemento);

void *pila_desapilar(pila_t *pila);
void *cola_desencolar(cola_t *cola);

void *pila_tope(pila_t *pila);
void *cola_frente(cola_t *cola);

```
La ***complejidad algoritmica*** de estas funciones es ***O(1)***. A pesar de que algunas estan implementadas con funciones de complejidad O(n), como por ejemplo pila_apilar(), recibe una parametro POSICION_CERO, el cual idnica que siempre se apila en la posicion cero y esto transforma dicha funcio en complejidad O(1).

```c
void pila_destruir(pila_t *pila);
void cola_destruir(cola_t *cola);
```
La ***complejidad algoritmica*** de estas funciones es ***O(n)***, pues se elimina de la misma manera que uan lista, recorriendo la misma.

---

##  PUNTOS TEORICOS

Aclaracion: La mayoria de informacion e imagenes fue extraida de los apuntes de la catedra.


### Pila:

Una pila es una coleccion ordenada de elementos en la que pueden insertarse y eliminarse por un extremo,
denominado ***tope***, sus elementos.

Para el caso de una pila el conjunto mınimo de operaciones es:
- crear (create)
- poner (push)
- sacar (pop)
- tope (top)
- esta vacia (is empty)
- destruir (destroy)

<div align="center">
<img width="70%" src="img/ejemplo_pila.svg">
</div>

### Cola:

Una cola es una estructura que posee dos dos extremos por los que se realizan operaciones. Un
extremo es el inicio o frente de la cola y el otro extremo es el final de la cola. Este tipo de estructura sirve
para modelar procesos como la cola de un colectivo, la cola de un supermercado, entre
muchos otros.

Para el caso de una pila el conjunto mınimo de operaciones es:
- crear (create)
- encolar (enqueue)
- desencolar (dequeue)
- primero (first)
- esta vacia (is empty)
- destruir (destroy)

<div align="center">
<img width="70%" src="img/ejemplo_cola.svg">
</div>

### Lista:

Este tipo de dato est basado en los nodos enlazados (Aunque podria estar hecho con vector dinamico o vector estatico).

La idea del mismo es simple y reside en que un nodo al
poder conocer su siguiente puede crear una lista de nodos, esta lista termina cuando el  ́ultimo nodo apunta a NULL.

Basicamente un lista compuesta por este tipo de nodos se denomina lista enlazada. Existen muchas variantes,
segun como se estructure su nodo (anterior y siguiente)

Algunas de sus operaciones son:

- crear
- insertar
- insertar en posicion
- borrar
- borrar de posicion
- elemento en posicion
- ultimo
- vacia
- elementos
- destruir

<div align="center">
<img width="70%" src="img/ejemplo_lista.svg">
</div>

#### Simplemente enlazada

- Cada nodo en una lista simplemente enlazada contiene dos campos: uno para almacenar el elemento de datos y otro para apuntar al siguiente nodo en la secuencia.

- Los nodos están conectados en una sola dirección, lo que significa que solo puedes moverte hacia adelante a través de la lista.

- La última entrada de la lista tiene un puntero nulo para indicar el final de la lista.

- Estas listas son más eficientes en términos de memoria ya que solo almacenan un puntero por nodo. Pero su recorrido es unidereccional.

#### Doblemente enlazada


- Cada nodo en una lista doblemente enlazada tiene tres campos: uno para el elemento de datos, uno para apuntar al nodo anterior y otro para apuntar al siguiente nodo en la secuencia.

- Los nodos están conectados en ambas direcciones, lo que significa que puedes moverte tanto hacia adelante como hacia atrás a través de la lista.

- La primera entrada de la lista tiene un puntero nulo en el campo de "anterior", y la última entrada tiene un puntero nulo en el campo de "siguiente" para indicar los extremos de la lista.

- Estas listas son más utiles en términos de acceso a los elementos, ya que permiten la navegación bidireccional.


### Implementacion de TDA's con Vectores dinamicaos o Estaticos

La mayor diferencia con la implementacion de TDA's con vectores estaticos es que no puedo agrandarlo, pues es estatico. Ademas toda su memoria es continua. Pero su ventaja es que puedo acceder a cualquier posicion de cada dato y esta operacion es O(1).

La mayor diferencia con la implementacion de TDA's con vectores dinamicos es que si me quedo sin espacio, puedo pedir mas. Pero tambien su memoria es continua. Y en este caso tambien su ventaja es que puedo acceder a cualquier posicion de cada dato y esta operacion es O(1).

---
## Aclaraciones:

En el archivo ***pruebas_alumno.c***, tengo mis pruebas, pero tambien tengo 3 funciones auxiliares que fueron utilizadas en dichas pruebas. La funcion mostrar_lista() la podria sacar, pero la considero importante ya que para mi fue de gran ayuda a la hora de corregir los bugs e incluso para que pases las pruebas.

## Respuestas a las preguntas teóricas
Incluír acá las respuestas a las preguntas del enunciado (si aplica).
