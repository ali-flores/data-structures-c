#include "lista.h"
#include <stddef.h>
#include <stdlib.h>

typedef struct nodo {
	void *elemento;
	struct nodo *siguiente;
} nodo_t;

struct lista {
	nodo_t *nodo_inicio;
	nodo_t *nodo_final;
	size_t cantidad;
};

struct lista_iterador {
	nodo_t *actual;
};

//---------------------------AUX---------------------------
nodo_t *nodo_crear(void *elemento, nodo_t *siguiente);
void *nodo_eliminar_y_reasignar(nodo_t *anterior, nodo_t *destino);

lista_t *lista_insertar_primero(lista_t *lista, void *elemento);
void *lista_quitar_primero(lista_t *lista);

int comparar_elemento(void *elemento, void *contexto);
//---------------------------------------------------------

lista_t *lista_crear()
{
	return calloc(1, sizeof(lista_t));
}

lista_t *lista_insertar(lista_t *lista, void *elemento)
{
	//valido puntero lista
	if (lista == NULL)
		return NULL;

	//creo el nodo nuevo;
	nodo_t *nuevo = nodo_crear(elemento, NULL);
	if (nuevo == NULL)
		return NULL;

	//lista vacia
	if (lista->nodo_inicio == NULL) {
		lista->nodo_inicio = nuevo;
		lista->nodo_final = nuevo;
	}
	//lista no vacia
	else {
		lista->nodo_final->siguiente = nuevo;
		lista->nodo_final = nuevo;
	}
	lista->cantidad++;
	return lista;
}

lista_t *lista_insertar_en_posicion(lista_t *lista, void *elemento,
				    size_t posicion)
{
	// valido el puntero lista
	if (lista == NULL)
		return NULL;

	// caso (posición 0) o lista vacia.
	if (posicion == 0 || lista->cantidad == 0) {
		return lista_insertar_primero(lista, elemento);
	}

	// caso posición fuera de rango o lista vacía.
	if (posicion > lista->cantidad)
		return lista_insertar(lista, elemento);

	// creo nodo y almaceno su elemento
	nodo_t *nuevo = nodo_crear(elemento, NULL);
	if (nuevo == NULL)
		return NULL;

	// casi insertar luego del primer elemento (posición 1).
	if (posicion == 1 && lista->nodo_inicio != NULL) {
		nuevo->siguiente = lista->nodo_inicio->siguiente;
		lista->nodo_inicio->siguiente = nuevo;
		lista->cantidad++;
		if (lista->nodo_final == lista->nodo_inicio) {
			// si había un solo elemento en la lista, actualiza nodo_final.
			lista->nodo_final = nuevo;
		}
		return lista;
	}

	nodo_t *anterior = lista->nodo_inicio;
	size_t i = 1;
	while (i < posicion) {
		anterior = anterior->siguiente;
		i++;
	}
	nuevo->siguiente = anterior->siguiente;
	anterior->siguiente = nuevo;
	lista->cantidad++;
	if (anterior == lista->nodo_final) {
		// si la posición es la última, actualiza nodo_final.
		lista->nodo_final = nuevo;
	}
	return lista;
}

void *lista_quitar(lista_t *lista)
{
	//caso lista vacia
	if (lista == NULL || lista->cantidad == 0)
		return NULL;

	if (lista->nodo_inicio->siguiente == NULL)
		return lista_quitar_primero(lista);

	nodo_t *anterior = lista->nodo_inicio;
	while (anterior->siguiente->siguiente != NULL)
		anterior = anterior->siguiente;

	lista->cantidad--;
	lista->nodo_final = anterior;

	return nodo_eliminar_y_reasignar(anterior, NULL);
}

void *lista_quitar_de_posicion(lista_t *lista, size_t posicion)
{
	if (lista == NULL)
		return NULL;

	if (posicion == 0)
		return lista_quitar_primero(lista);

	if ((posicion + 1) >= lista->cantidad)
		return lista_quitar(lista);

	size_t i = 1;
	nodo_t *anterior = lista->nodo_inicio;
	while (i < posicion) {
		anterior = anterior->siguiente;
		i++;
	}
	lista->cantidad--;
	nodo_t *destino = anterior->siguiente->siguiente;
	return nodo_eliminar_y_reasignar(anterior, destino);
}

void *lista_elemento_en_posicion(lista_t *lista, size_t posicion)
{
	if (lista == NULL || lista->cantidad == 0)
		return NULL;

	if ((posicion + 1) > lista->cantidad)
		return NULL;

	nodo_t *actual = lista->nodo_inicio;

	size_t i = 0;
	while (i < posicion) {
		actual = actual->siguiente;
		i++;
	}
	return actual->elemento;
}

void *lista_buscar_elemento(lista_t *lista, int (*comparador)(void *, void *),
			    void *contexto)
{
	if (lista == NULL || comparador == NULL)
		return NULL;

	nodo_t *actual = lista->nodo_inicio;
	while (actual != NULL) {
		if (comparador(actual->elemento, contexto) == 0)
			return actual->elemento;

		actual = actual->siguiente;
	}
	return NULL;
}

void *lista_primero(lista_t *lista)
{
	if (lista == NULL || lista->nodo_inicio == NULL)
		return NULL;

	return lista->nodo_inicio->elemento;
}

void *lista_ultimo(lista_t *lista)
{
	if (lista == NULL || lista->nodo_final == NULL)
		return NULL;

	return lista->nodo_final->elemento;
}

bool lista_vacia(lista_t *lista)
{
	if (lista == NULL || lista->nodo_inicio == NULL)
		return true;

	return false;
}

size_t lista_tamanio(lista_t *lista)
{
	if (lista == NULL)
		return 0;

	return lista->cantidad;
}

void lista_destruir(lista_t *lista)
{
	if (lista == NULL)
		return;

	nodo_t *actual = lista->nodo_inicio;
	while (actual != NULL) {
		nodo_t *siguiente = actual->siguiente;
		free(actual);
		actual = siguiente;
	}
	free(lista);
}

void lista_destruir_todo(lista_t *lista, void (*funcion)(void *))
{
	if (lista == NULL)
		return;

	if (funcion == NULL) {
		lista_destruir(lista);
		return;
	}
	nodo_t *actual = lista->nodo_inicio;
	while (actual != NULL) {
		nodo_t *siguiente = actual->siguiente;
		funcion(actual->elemento);
		free(actual);
		actual = siguiente;
	}
	free(lista);
}

lista_iterador_t *lista_iterador_crear(lista_t *lista)
{
	if (lista == NULL)
		return NULL;

	lista_iterador_t *iterador = malloc(sizeof(lista_iterador_t));
	if (iterador == NULL)
		return NULL;

	iterador->actual = lista->nodo_inicio;
	return iterador;
}

bool lista_iterador_tiene_siguiente(lista_iterador_t *iterador)
{
	if (iterador == NULL)
		return false;

	return iterador->actual;
}

bool lista_iterador_avanzar(lista_iterador_t *iterador)
{
	if (!lista_iterador_tiene_siguiente(iterador))
		return false;

	return (iterador->actual = iterador->actual->siguiente);
}

void *lista_iterador_elemento_actual(lista_iterador_t *iterador)
{
	if (iterador == NULL || iterador->actual == NULL)
		return NULL;

	return iterador->actual->elemento;
}

void lista_iterador_destruir(lista_iterador_t *iterador)
{
	free(iterador);
}

size_t lista_con_cada_elemento(lista_t *lista, bool (*funcion)(void *, void *),
			       void *contexto)
{
	if (lista == NULL || funcion == NULL)
		return 0;

	if (lista->cantidad == 0)
		return 0;

	size_t cantidad = 1;
	nodo_t *actual = lista->nodo_inicio;
	while (actual != NULL && funcion(actual->elemento, contexto)) {
		actual = actual->siguiente;
		cantidad++;
	}
	if (actual == NULL)
		return lista->cantidad;

	return cantidad;
}

//---------------------------AUX---------------------------
nodo_t *nodo_crear(void *elemento, nodo_t *siguiente)
{
	nodo_t *nodo_nuevo = malloc(sizeof(nodo_t));
	if (nodo_nuevo == NULL)
		return NULL;

	nodo_nuevo->elemento = elemento;
	nodo_nuevo->siguiente = siguiente;
	return nodo_nuevo;
}
void *nodo_eliminar_y_reasignar(nodo_t *anterior, nodo_t *destino)
{
	if (anterior == NULL)
		return NULL;

	nodo_t *nodo_borrar = anterior->siguiente;
	void *elemento = nodo_borrar->elemento;
	anterior->siguiente = destino;
	free(nodo_borrar);
	return elemento;
}
lista_t *lista_insertar_primero(lista_t *lista, void *elemento)
{
	//valido punteros
	if (lista == NULL)
		return NULL;

	nodo_t *nuevo = nodo_crear(elemento, NULL);
	if (nuevo == NULL)
		return NULL;
	//caso lista vacia
	if (lista->nodo_inicio == 0) {
		lista->nodo_inicio = nuevo;
		lista->nodo_final = nuevo;
	}
	//caso lista no vacia
	else {
		nuevo->siguiente = lista->nodo_inicio;
		lista->nodo_inicio = nuevo;
	}
	lista->cantidad++;
	return lista;
}
void *lista_quitar_primero(lista_t *lista)
{
	//caso lista NULL o lista vacia
	if (lista == NULL || lista->cantidad == 0)
		return NULL;

	//caso lista con un solo elemento
	if (lista->cantidad == 1) {
		nodo_t *borrar = lista->nodo_inicio;
		void *elemento = borrar->elemento;
		lista->nodo_inicio = borrar->siguiente;
		lista->nodo_final = borrar->siguiente;
		free(borrar);
		lista->cantidad--;
		return elemento;
	}
	nodo_t *borrar = lista->nodo_inicio;
	void *elemento = borrar->elemento;
	lista->nodo_inicio = borrar->siguiente;
	free(borrar);
	lista->cantidad--;
	return elemento;
}
//---------------------------------------------------------