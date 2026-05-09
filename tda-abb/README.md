# TDA ABB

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

## Estructuras:

### nodo_abb_t
```c
struct nodo_abb {
	void *elemento;
	struct nodo_abb *izquierda;
	struct nodo_abb *derecha;
};
typedef struct nodo_abb nodo_abb_t;
```
La estructura nodo_abb_t esta compuesta por un `nodo_abb_t *izquierdo`, un `nodo_abb_t *derecho` y un `void *elemento`. Con un diagrama de memoria quedaria de la siguiente forma:

<div align="center">
<img width="70%" src="img/nodo_t.svg">
</div>

### abb_t
```c
struct abb {
	nodo_abb_t *nodo_raiz;
	abb_comparador comparador;
	size_t tamanio;
};
typedef struct abb abb_t;
```
La estructura abb_t esta compuesta por un `nodo_abb_t *raiz`, un puntero a funcion `abb_comparador comparador` y un `size_t tamanio`. Con un diagrama de memoria quedaria de la siguiente forma:

<div align="center">
<img width="70%" src="img/abb_t.svg">
</div>

### abb_t y nodo_abb_t
La estructura abb_t es la base de mi arbol y para ramificando dicho arbol lo hago agregando nodo_abb_t. En un mapa de memoria quedaria de la siguiente forma:

<div align="center">
<img width="70%" src="img/abb_y_nodo.svg">
</div>

---
##  Funcionamiento

### abb_crear
```c
abb_t *abb_crear(abb_comparador comparador);
```
Esta funcion reserva un bloque de memoria en el HEAP de tipo abb_t y despues devuelve un puntero. Para realizar dicha reserva utilizo la funcion malloc.

### abb_insertar
```c
abb_t *abb_insertar(abb_t *arbol, void *elemento);
```

Esta funcion fue implementada de forma recursiva, primero comparo el elemento con el nodo raiz, y dependiendo del resultado voy a insertado en la rama derecha o izquierda(si son iguales del lado izquierdo), si me voy para el lado derecho estonces vuelvo a comparar el elemento con el elemento del nodo derecha y dependiendo de como me de el resultado de la comparacion, inserto del lado izquierdo o derecho. Asi sucesivamente hasta encontrar y nodo NULL y pueda reservar memoria para insertar el nuevo nodo.

### abb_quitar
```c
void *abb_quitar(abb_t *arbol, void *elemento);
```

El borrado de un elemento requiere, primero buscar dicho elemento. Una vez encontrado podemos estar bajo tre situaciones:
* Que no tenga hijos, sea hoja. Se suprime, asignando nulo al puntero de su antecesor que antes lo apuntaba a el.
* Que tenga un unico hijo. El elemento anterior se enlaza con el hijo del que queremos borrar.
* Que tenga dos hijos. Se sustituye por el elemento mas proximo en clave, predecesor inmediato.
Para localizar este elementos debe situarse en el hijo derecho del nodo a borrar y avanzar desde el siguiendo la rama izquierda de cada nodo hasta que a la izquierda ya no haya ningun nodo mas, o bien, situarse en el.

### abb_buscar
```c
void *abb_buscar(abb_t *arbol, void *elemento);
```
Esta funcion tambien esta resuelta de forma recursiva, primero comparo mi el elemento con el elemento del nodo raiz, si es igual, lo devuelvo, si es menor aplico el mismo procedimiento con el nodo izquierdo, y si es mayor aplico el mismo porcedimiento con el nodo derecho.

### abb_vacio y abb_tamanio
```c
bool *abb_vacio(abb_t *arbol);
bool *abb_tamanio(abb_t *arbol);
```
Para resolver la pirmera funcion verifico si el nodo raiz es NULL. Y para resolver la segunda funcion accedo al elemento tamanio del arbol y lo devuelvo.

### abb_destruir y abb_destruir_todo
```c
void abb_destruir(abb_t *arbol);
void abb_destruir_todo(abb_t *arbol, void (*destructor)(void *));
```
Estas funciones estan resultas de forma iterativa. Como es un borrado voy a recorrer el arbol de formar POSTORDEN, asi que primero visito al nodo izquirdo de la raiz, despues visito al nodo derecho de la raiz, y despues borro el elemento.

### abb_iterador y abb_recorrido
```c
size_t abb_con_cada_elemento(abb_t *arbol, abb_recorrido recorrido,
			     bool (*funcion)(void *, void *), void *aux);
size_t abb_recorrer(abb_t *arbol, abb_recorrido recorrido, void **array,
		    size_t tamanio_array);
```

Estas funciones pueden estan resueltas de forma iterativa de forma muy similar.

`Preorden:` Primero se visita en nodo actual luego el sub-arbol izquierdo y luego el derecho.

`Inorden:` Primero se visita el sub-arbol izquierdo, luego el nodo actual y por ultimo el sub-arbol derecho.

`Postorden:` Primero se visita el sub- ́arbol izquierdo, luego al sub-arbol derecho y por  ́ultimo al nodo actual.

y para cortar, la funcion recursiva devuelve un booleano indicando que deje de iterar/recorrer.

* el iterador corta cuando la funcion que le pasan por parametro da false.

* el recorrido corta cuando el la cantidad de elementos recorridos supera o iguala al tamanio del vector.

---
##  Complejidades

### abb_crear
```c
abb_t *abb_crear(abb_comparador comparador);
```
La `complejidad algoritmica` del esta funcion es O(1), pues no debo iterar ni aplicar recusividad.

### abb_insertar
```c
abb_t *abb_insertar(abb_t *arbol, void *elemento);
```
La `complejidad algoritmica` del esta funcion es O(log(N)) generalmente (si el arbol esta balanceado o no está degenerado), pero puede ser que el arbol esté degenerado en una lista enlazada, esto haria que nuestro peor caso sea O(N).

La principal razon por la cual el abb_insertar tiene O(log(N)) si esta balanceado o no esta degenerado, es porque va dividiedo el espacio de busqueda a la mitad en cada paso. Similar a una busqueda binaria.

Y la razon por la cual el abb_insertar tendria O(N) si el arbol está degenerado es porque en el peor de los casos deberia insertar en el ultimo nodo hoja, y seria igual que insertar en la ultima posicion de una lista. 

### abb_quitar
```c
void *abb_quitar(abb_t *arbol, void *elemento);
```
La `complejidad algoritmica` del esta funcion es O(log(N)) generalmente (si el arbol esta balanceado o no está degenerado), pero puede ser que el arbol esté degenerado en una lista enlazada, esto haria que nuestro peor caso sea O(N).

La explicacion por la cual si el arbol esta balanceado o no degenerado, entonces es O(log(N)) es la misma que se detallo en abb_insertar.
Lo mismo para el caso si un arbol degenerado entonces su complejidad es O(N).

### abb_buscar
```c
void *abb_buscar(abb_t *arbol, void *elemento);
```
La `complejidad algoritmica` del esta funcion es O(log(N)) generalmente (si el arbol esta balanceado o no está degenerado), pero puede ser que el arbol esté degenerado en una lista enlazada, esto haria que nuestro peor caso sea O(N).

La explicacion por la cual si el arbol esta balanceado o no degenerado, entonces es O(log(N)) es la misma que se detallo en abb_insertar.
Lo mismo para el caso si un arbol degenerado entonces su complejidad es O(N).


### abb_vacio y abb_tamanio
```c
bool *abb_vacio(abb_t *arbol);
bool *abb_tamanio(abb_t *arbol);
```
La `complejidad algoritmica` de estas funciones es O(1), pues solo debo acceder a un dato el la estructura abb_t.

### abb_destruir y abb_destruir_todo
```c
void abb_destruir(abb_t *arbol);
void abb_destruir_todo(abb_t *arbol, void (*destructor)(void *));
```
La `complejidad algoritmica` de estas funciones es O(N), pues debo acceder a todos los nodos del arbol.

### abb_iterador y abb_recorrido
```c
size_t abb_con_cada_elemento(abb_t *arbol, abb_recorrido recorrido,
			     bool (*funcion)(void *, void *), void *aux);
size_t abb_recorrer(abb_t *arbol, abb_recorrido recorrido, void **array,
		    size_t tamanio_array);
```
La `complejidad algoritmica` del estas funciones es O(N), pues en el peor de los casos se debe iterar/recorrer todos los elementos del arbol(independientemente del tipo de recorrido).


---
## Respuestas a las preguntas teóricas

Explique teóricamente qué es una árbol, árbol binario y árbol binario de búsqueda. Explique cómo funcionan, cuáles son sus operaciones básicas (incluyendo el análisis de complejidad de cada una de ellas) y por qué es importante la distinción de cada uno de estos diferentes tipos de árboles. Ayúdese con diagramas para explicar.

Aclaracion: Casi toda las informacion fue extraida de los apuntes de la catedra.

### Arbol
Un  ́arbol puede ser definido de varias formas. Una forma natural es hacerlo en forma recursiva. Un  ́arbol es una coleccion de nodos. Los nodos son los elementos del arbol. Esta coleccion puede estar vacia, de otra forma, un  ́arbol consiste en un nodo raiz que se distingue del resto, y cero o muchos sub- ́arboles no vacios.

<div align="center">
<img width="70%" src="img/arbol2.png">
</div>

El nodo raiz se denomia nodo padre de todos los sub-arboles que conectan con dicho nodo raiz. Y dichos sub-arboles se denominan nodos hijos del nodo raiz.

<div align="center">
<img width="70%" src="img/arbol.png">
</div>

### Arbol Binario

Los arboles binarios estan  ́ıntimamente relacionados con las operaciones de busqueda. Cuando se realiza una
operacion de busqueda uno debe saber donde seguir buscando, si a la derecha o a la izquierda de un determinado
valor. Los  ́arboles binarios justamente abstraen ese comportamiento y permiten tener la nocion de derecha e izquierda. Dichos arboles permites que cada nodo tenga hasta dos nodos hijos.

La definicion formal de  ́arbol binario es: un arbol binario puede estar vacio, o consistir en un nodo llamado raiz conjuntamente con dos arboles binarios uno llamado derecha y otro llamado izquierda ambos respecto del nodo raiz.

<div align="center">
<img width="70%" src="img/ab.png">
</div>

las operaciones basicas de un arbol binario son:

* crear
* destruir
* vacio
* insertar
* eliminar
* buscar

### Arbol Binario de Busqueda

El tipo de dato abstracto  ́arbol binario, por si mismo carece de utilidad, ya que no tiene especificado
ningun tipo de regla para poder insertar en  ́el elementos.
Teniendo en cuenta que los arboles binarios estan asociados al concepto de izquierda y derecha, se podra diseñar un tipo de datos abstracto que permita realizar busquedas como las de busquedas binarias.

Los arboles de comparacion permiten tener las ventajas de las listas enlazadas y ademas obtener la velocidad de
la busqueda binaria mediante la comparacion.

<div align="center">
<img width="70%" src="img/abb.png">
</div>

Un arbol de comparacion permite saber que si uno se mueve al sub-arbol derecho sabe que se mueve a un sub-arbol con claves mas grandes. Y si uno se mueve hacia el sub-arbol izquierdo el mismo almacenara valores de datos con claves mas chicas. Para esto, a cada nodo del arbol se le asigna una clave.
Un  ́arbol binario de busqueda es un arbol binario que puede ser vacıo o en cada nodo del mismo contener un
valor clave que satisfaga las siguientes condiciones:

1. la clave en el nodo izquierdo del hijo ( si existe) es menor que la clave en el nodo padre.
2. la clave en el nodo derecho del hijo (si existe) es mayor que la clave en el nodo padre
3. los arboles derecho e izquierdo son tambien arboles binarios de busqueda


Las operaciones basicas de un arbol binario de busqueda son:
* crear
* destruir
* vacio
* insertar
* eliminar
* buscar

Dichas implementaciones y complejidades se detallaron previamente.
