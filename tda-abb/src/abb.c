#include "abb.h"
#include "abb_estructura_privada.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

//---------------------------AUX---------------------------

//-----------------INSERTAR/QUITAR/BUSCAR------------------
nodo_abb_t *nodo_abb_crear(void *elemento, nodo_abb_t *izquierda,
			   nodo_abb_t *derecha);

abb_t *abb_vacio_insertar(abb_t *arbol, void *elemento);
nodo_abb_t *nodo_abb_insertar(nodo_abb_t *nodo, void *elemento,
			      abb_comparador comparador, size_t *contador);

void *nodo_abb_quitar(nodo_abb_t **nodo, void *elemento,
		      abb_comparador comparador);

void *nodo_abb_buscar(nodo_abb_t *nodo, void *elemento,
		      abb_comparador comparador);
//---------------------------------------------------------

//------------------------DESTRUIR-------------------------
void nodo_abb_destruir(nodo_abb_t *nodo);
void nodo_abb_destruir_todo(nodo_abb_t *nodo, void (*destructor)(void *));
//---------------------------------------------------------

//--------------------CON CADA ELEMENTO--------------------
bool nodo_abb_con_cada_elemento_preorden(nodo_abb_t *nodo,
					 bool (*funcion)(void *, void *),
					 void *aux, size_t *cantidad);
bool nodo_abb_con_cada_elemento_inorden(nodo_abb_t *nodo,
					bool (*funcion)(void *, void *),
					void *aux, size_t *cantidad);
bool nodo_abb_con_cada_elemento_postorden(nodo_abb_t *nodo,
					  bool (*funcion)(void *, void *),
					  void *aux, size_t *cantidad);
//---------------------------------------------------------

//------------------------RECORRIDOS-----------------------

bool nodo_abb_recorrer_preorden(nodo_abb_t *nodo, void **array,
				size_t tamanio_array, size_t *cantidad);
bool nodo_abb_recorrer_inorden(nodo_abb_t *nodo, void **array,
			       size_t tamanio_array, size_t *cantidad);
bool nodo_abb_recorrer_postorden(nodo_abb_t *nodo, void **array,
				 size_t tamanio_array, size_t *cantidad);

//---------------------------------------------------------

//---------------------------------------------------------

//---------------------------ABB---------------------------
abb_t *abb_crear(abb_comparador comparador)
{
	if (comparador == NULL)
		return NULL;

	abb_t *abb = malloc(sizeof(abb_t));
	if (abb == NULL)
		return NULL;

	abb->nodo_raiz = NULL;
	abb->comparador = comparador;
	abb->tamanio = 0;
	return abb;
}

abb_t *abb_insertar(abb_t *arbol, void *elemento)
{
	// caso arbol NULL
	if (arbol == NULL)
		return NULL;

	// caso arbol vacio
	if (abb_vacio(arbol)) {
		return abb_vacio_insertar(arbol, elemento);
	}
	// caso arbol no vacio
	if (nodo_abb_insertar(arbol->nodo_raiz, elemento, arbol->comparador,
			      &arbol->tamanio) == NULL)
		return NULL;

	return arbol;
}
void *abb_quitar(abb_t *arbol, void *elemento)
{
	if (arbol == NULL || abb_vacio(arbol))
		return NULL;

	nodo_abb_t **raiz = &(arbol->nodo_raiz);

	void *quitado = nodo_abb_quitar(raiz, elemento, arbol->comparador);

	if (quitado)
		arbol->tamanio--;
	return quitado;
}

void *abb_buscar(abb_t *arbol, void *elemento)
{
	// valido punteros y caso de arbol vacio
	if (arbol == NULL || abb_vacio(arbol))
		return NULL;

	// caso arbol no vacio
	return nodo_abb_buscar(arbol->nodo_raiz, elemento, arbol->comparador);
}

bool abb_vacio(abb_t *arbol)
{
	return (arbol == NULL || arbol->nodo_raiz == NULL);
}

size_t abb_tamanio(abb_t *arbol)
{
	if (arbol == NULL)
		return 0;

	return arbol->tamanio;
}

void abb_destruir(abb_t *arbol)
{
	// valido punteros
	if (arbol == NULL)
		return;

	// caso arbol vacio
	if (abb_vacio(arbol)) {
		free(arbol);
		return;
	}
	// caso arbol no vacio
	nodo_abb_destruir(arbol->nodo_raiz);
	// destruyo el arbol
	free(arbol);
}

void abb_destruir_todo(abb_t *arbol, void (*destructor)(void *))
{
	// valido punteros
	if (arbol == NULL)
		return;
	// caso arbol vacio
	if (abb_vacio(arbol)) {
		free(arbol);
		return;
	}
	// caso destructor NULL
	if (destructor == NULL) {
		abb_destruir(arbol);
		return;
	}
	// caso arbol no vacio
	nodo_abb_destruir_todo(arbol->nodo_raiz, destructor);
	// destruyo el arbol
	free(arbol);
}

size_t abb_con_cada_elemento(abb_t *arbol, abb_recorrido recorrido,
			     bool (*funcion)(void *, void *), void *aux)
{
	size_t cantidad = 0;

	if (arbol == NULL || funcion == NULL)
		return cantidad;

	if (recorrido == PREORDEN &&
	    nodo_abb_con_cada_elemento_preorden(arbol->nodo_raiz, funcion, aux,
						&cantidad) == false)
		return cantidad;

	else if (recorrido == INORDEN &&
		 nodo_abb_con_cada_elemento_inorden(arbol->nodo_raiz, funcion,
						    aux, &cantidad) == false)
		return cantidad;

	else if (recorrido == POSTORDEN &&
		 nodo_abb_con_cada_elemento_postorden(arbol->nodo_raiz, funcion,
						      aux, &cantidad) == false)
		return cantidad;

	return cantidad;
}
size_t abb_recorrer(abb_t *arbol, abb_recorrido recorrido, void **array,
		    size_t tamanio_array)
{
	size_t cantidad = 0;

	if (arbol == NULL || abb_vacio(arbol) || array == NULL ||
	    tamanio_array == 0)
		return cantidad;

	if (recorrido == PREORDEN &&
	    nodo_abb_recorrer_preorden(arbol->nodo_raiz, array, tamanio_array,
				       &cantidad) == false)
		return cantidad;

	else if (recorrido == INORDEN &&
		 nodo_abb_recorrer_inorden(arbol->nodo_raiz, array,
					   tamanio_array, &cantidad) == false)
		return cantidad;

	else if (recorrido == POSTORDEN &&
		 nodo_abb_recorrer_postorden(arbol->nodo_raiz, array,
					     tamanio_array, &cantidad) == false)
		return cantidad;

	return cantidad;
}
//---------------------------------------------------------

//---------------------------AUX---------------------------

//-----------------INSERTAR/QUITAR/BUSCAR------------------
nodo_abb_t *nodo_abb_crear(void *elemento, nodo_abb_t *izquierda,
			   nodo_abb_t *derecha)
{
	nodo_abb_t *nodo = malloc(sizeof(nodo_abb_t));
	if (nodo == NULL)
		return NULL;

	nodo->izquierda = izquierda;
	nodo->derecha = derecha;
	nodo->elemento = elemento;
	return nodo;
}
abb_t *abb_vacio_insertar(abb_t *arbol, void *elemento)
{
	// valido arbol NULL
	if (arbol == NULL)
		return NULL;

	// valido que sea un arbol vacio
	if (!abb_vacio(arbol))
		return arbol;

	// creo el nodo nuevo
	nodo_abb_t *nuevo = nodo_abb_crear(elemento, NULL, NULL);
	if (nuevo == NULL)
		return NULL;

	arbol->nodo_raiz = nuevo;
	arbol->tamanio++;
	return arbol;
}
nodo_abb_t *nodo_abb_insertar(nodo_abb_t *nodo, void *elemento,
			      abb_comparador comparador, size_t *contador)
{
	// caso base
	if (nodo == NULL) {
		nodo_abb_t *nuevo = nodo_abb_crear(elemento, NULL, NULL);
		if (nuevo == NULL)
			return NULL;

		nuevo->elemento = elemento;
		nodo = nuevo;
		(*contador)++;
		return nodo;
	}

	int comp = comparador(elemento, nodo->elemento);

	// inserto el nodo del lado izq
	if (comp <= 0)
		nodo->izquierda = nodo_abb_insertar(nodo->izquierda, elemento,
						    comparador, contador);
	// inserto el nodo del lado der
	else
		nodo->derecha = nodo_abb_insertar(nodo->derecha, elemento,
						  comparador, contador);

	return nodo;
}
void *nodo_abb_quitar(nodo_abb_t **nodo, void *elemento,
		      abb_comparador comparador)
{
	if ((*nodo) == NULL)
		return NULL;

	int comparacion = comparador(elemento, (*nodo)->elemento);

	if (comparacion < 0)
		return nodo_abb_quitar(&((*nodo)->izquierda), elemento,
				       comparador);

	else if (comparacion > 0)
		return nodo_abb_quitar(&((*nodo)->derecha), elemento,
				       comparador);

	else {
		void *quitado = (*nodo)->elemento;

		if (((*nodo)->izquierda) != NULL &&
		    ((*nodo)->derecha) != NULL) {
			//caso borrar nodo con dos hijos
			nodo_abb_t *predecesor = *nodo;
			nodo_abb_t *nodo_actual = (*nodo)->izquierda;

			while (nodo_actual->derecha) {
				predecesor = nodo_actual;
				nodo_actual = nodo_actual->derecha;
			}
			(*nodo)->elemento = nodo_actual->elemento;
			if (predecesor == (*nodo))
				predecesor->izquierda = nodo_actual->izquierda;
			else
				predecesor->derecha = nodo_actual->izquierda;

			free(nodo_actual);
		} else {
			//caso borrar nodo hoja o nodo con un solo hijo
			nodo_abb_t *siguiente = *nodo;
			if (((*nodo)->izquierda) != NULL)
				*nodo = (*nodo)->izquierda;
			else
				*nodo = (*nodo)->derecha;
			free(siguiente);
		}

		return quitado;
	}
}
void *nodo_abb_buscar(nodo_abb_t *nodo, void *elemento,
		      abb_comparador comparador)
{
	// valido el punto nodo
	if (nodo == NULL)
		return NULL;

	// utilizo la funcion comparador
	int comp = comparador(elemento, nodo->elemento);

	// el elemento esta en el nodo
	if (comp == 0)
		return nodo->elemento;

	// el elemento esta por la rama izquierda
	if (comp < 0)
		return nodo_abb_buscar(nodo->izquierda, elemento, comparador);

	// el elemento esta por la rama izquierda
	return nodo_abb_buscar(nodo->derecha, elemento, comparador);
}
//---------------------------------------------------------

//------------------------DESTRUIR-------------------------
void nodo_abb_destruir(nodo_abb_t *nodo)
{
	// valido el nodo
	if (nodo == NULL)
		return;

	// destruyo los nodos izquierdos
	nodo_abb_destruir(nodo->izquierda);
	// destruyo los nodos derechos
	nodo_abb_destruir(nodo->derecha);
	// destruyo el nodo
	free(nodo);
}
void nodo_abb_destruir_todo(nodo_abb_t *nodo, void (*destructor)(void *))
{
	if (nodo == NULL)
		return;

	if (destructor == NULL) {
		nodo_abb_destruir(nodo);
		return; // duda
	}

	nodo_abb_destruir_todo(nodo->izquierda, destructor);
	nodo_abb_destruir_todo(nodo->derecha, destructor);

	// borro el elemento
	destructor(nodo->elemento);
	free(nodo);
}
//---------------------------------------------------------

//--------------------CON CADA ELEMENTO--------------------
bool nodo_abb_con_cada_elemento_preorden(nodo_abb_t *nodo,
					 bool (*funcion)(void *, void *),
					 void *aux, size_t *cantidad)
{
	if (nodo == NULL)
		return true;

	(*cantidad)++;
	if (funcion(nodo->elemento, aux) == false)
		return false;

	if (nodo_abb_con_cada_elemento_preorden(nodo->izquierda, funcion, aux,
						cantidad) == false)
		return false;

	if (nodo_abb_con_cada_elemento_preorden(nodo->derecha, funcion, aux,
						cantidad) == false)
		return false;

	return true;
}
bool nodo_abb_con_cada_elemento_inorden(nodo_abb_t *nodo,
					bool (*funcion)(void *, void *),
					void *aux, size_t *cantidad)
{
	if (nodo == NULL)
		return true;

	if (nodo_abb_con_cada_elemento_inorden(nodo->izquierda, funcion, aux,
					       cantidad) == false)
		return false;

	(*cantidad)++;
	if (funcion(nodo->elemento, aux) == false)
		return false;

	return nodo_abb_con_cada_elemento_inorden(nodo->derecha, funcion, aux,
						  cantidad);
}
bool nodo_abb_con_cada_elemento_postorden(nodo_abb_t *nodo,
					  bool (*funcion)(void *, void *),
					  void *aux, size_t *cantidad)
{
	if (nodo == NULL)
		return true;

	if (nodo_abb_con_cada_elemento_postorden(nodo->izquierda, funcion, aux,
						 cantidad) == false)
		return false;

	if (nodo_abb_con_cada_elemento_postorden(nodo->derecha, funcion, aux,
						 cantidad) == false)
		return false;

	(*cantidad)++;
	return funcion(nodo->elemento, aux);
}
//---------------------------------------------------------

//------------------------RECORRIDOS-----------------------

bool nodo_abb_recorrer_preorden(nodo_abb_t *nodo, void **array,
				size_t tamanio_array, size_t *cantidad)
{
	if (nodo == NULL)
		return true;

	array[*cantidad] = nodo->elemento;
	(*cantidad)++;
	if ((*cantidad) >= tamanio_array)
		return false;

	if (nodo_abb_recorrer_preorden(nodo->izquierda, array, tamanio_array,
				       cantidad) == false)
		return false;

	return nodo_abb_recorrer_preorden(nodo->derecha, array, tamanio_array,
					  cantidad);
}
bool nodo_abb_recorrer_inorden(nodo_abb_t *nodo, void **array,
			       size_t tamanio_array, size_t *cantidad)
{
	if (nodo == NULL)
		return true;

	if (nodo_abb_recorrer_inorden(nodo->izquierda, array, tamanio_array,
				      cantidad) == false)
		return false;

	array[*cantidad] = nodo->elemento;
	(*cantidad)++;
	if ((*cantidad) >= tamanio_array)
		return false;

	return nodo_abb_recorrer_inorden(nodo->derecha, array, tamanio_array,
					 cantidad);
}
bool nodo_abb_recorrer_postorden(nodo_abb_t *nodo, void **array,
				 size_t tamanio_array, size_t *cantidad)
{
	if (nodo == NULL)
		return true;

	if (nodo_abb_recorrer_postorden(nodo->izquierda, array, tamanio_array,
					cantidad) == false)
		return false;

	if (nodo_abb_recorrer_postorden(nodo->derecha, array, tamanio_array,
					cantidad) == false)
		return false;

	array[*cantidad] = nodo->elemento;
	(*cantidad)++;

	if ((*cantidad) >= tamanio_array)
		return false;

	return true;
}
//---------------------------------------------------------

//---------------------------------------------------------