#include "pa2m.h"
#include "src/lista.h"
#include "src/pila.h"
#include "src/cola.h"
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

//-------------------------PRUEBAS-------------------------
void pruebas_lista();
void prueba_lista_crear();
void prueba_lista_insertar();
void prueba_lista_insertar_en_posicion();
void prueba_lista_quitar();
void prueba_lista_quitar_de_posicion();
void prueba_lista_elemento_en_posicion();
void prueba_lista_buscar_elemento();
void prueba_lista_primero();
void prueba_lista_ultimo();
void prueba_lista_vacia();
void prueba_lista_tamanio();
void prueba_lista_con_cada_elemento();

void pruebas_lista_iterador();
void pruebas_cola();
void pruebas_pila();

void prueba_funcion_aux();
//---------------------------------------------------------

//---------------------------AUX---------------------------
int comparar_elemento(void *elemento, void *contexto);
bool es_igual(void *elemento, void *contexto);
void mostrar_lista(lista_t *lista);
//---------------------------------------------------------

int main()
{
	pruebas_lista();
	pruebas_lista_iterador();
	pruebas_cola();
	pruebas_pila();

	return pa2m_mostrar_reporte();
}

//-------------------------PRUEBAS-------------------------
void pruebas_lista()
{
	pa2m_nuevo_grupo("------------ PRUEBAS DEL TDA LISTA ------------");
	prueba_lista_crear();
	prueba_lista_insertar();
	prueba_lista_insertar_en_posicion();
	prueba_lista_quitar();
	prueba_lista_quitar_de_posicion();
	prueba_lista_elemento_en_posicion();
	prueba_lista_buscar_elemento();
	prueba_lista_primero();
	prueba_lista_ultimo();
	prueba_lista_vacia();
	prueba_lista_tamanio();
	prueba_lista_con_cada_elemento();
	putchar('\n');
}
void prueba_lista_crear()
{
	puts("PRUEBAS: lista_crear");
	lista_t *lista = lista_crear();
	pa2m_afirmar(lista != NULL, "Se pudo crear una lista vacia");
	free(lista);
}
void prueba_lista_insertar()
{
	puts("PRUEBAS: lista_insertar");

	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;

	int elemento_aux = 99;

	pa2m_afirmar(lista_insertar(lista_null, &elemento_aux) == NULL,
		     "Se recibe una lista NULL, devuelve NULL");
	pa2m_afirmar(lista_insertar(lista_vacia, NULL) == lista_vacia,
		     "Se recibe una elemento NULL devuelve la lista");
	pa2m_afirmar(lista_tamanio(lista_vacia) == 1,
		     "La lista con un solo elemento tiene tamanio 1");

	lista_destruir(lista_vacia);
	lista_destruir(lista_null);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;

	pa2m_afirmar(lista_insertar(lista, &elemento_0) == lista,
		     "Se puede insertar un elemento a una lista vacia");
	pa2m_afirmar(
		lista_tamanio(lista) == 1,
		"El tamaño de la lista es 1, pues se insertó un elemento mas");

	pa2m_afirmar(lista_insertar(lista, &elemento_1) == lista,
		     "Se puede insertar un elemento a una lista de tamanio 1");
	pa2m_afirmar(
		lista_tamanio(lista) == 2,
		"El tamaño de la lista es 2, pues se insertó un elemento mas");

	pa2m_afirmar(lista_insertar(lista, &elemento_2) == lista,
		     "Se puede insertar un elemento a una lista de tamanio 2");
	pa2m_afirmar(
		lista_tamanio(lista) == 3,
		"El tamaño de la lista es 3, pues se insertó un elemento mas");

	pa2m_afirmar(lista_elemento_en_posicion(lista, 0) == &elemento_0,
		     "El elemento el la pos 0 coincide con el insertado");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 1) == &elemento_1,
		     "El elemento el la pos 1 coincide con el insertado");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 2) == &elemento_2,
		     "El elemento el la pos 2 coincide con el insertado");

	lista_destruir(lista);
}
void prueba_lista_insertar_en_posicion()
{
	puts("PRUEBAS: lista_insertar_en_posicion");

	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;

	int elemento_aux = 99;

	pa2m_afirmar(lista_insertar_en_posicion(lista_null, &elemento_aux, 0) ==
			     NULL,
		     "Se recibe una lista NULL, devuelve NULL");
	pa2m_afirmar(lista_insertar_en_posicion(lista_vacia, NULL, 0) ==
			     lista_vacia,
		     "Se recibe una elemento NULL devuelve la lista");
	pa2m_afirmar(lista_tamanio(lista_vacia) == 1,
		     "Se inserto un NULL a una lista vacia");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;

	pa2m_afirmar(lista_insertar_en_posicion(lista, &elemento_0, 0) == lista,
		     "Se inserto un elemento pos 0, devuelve la lista");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 0) == &elemento_0,
		     "El elemento insertado correctamente");
	pa2m_afirmar(lista_tamanio(lista) == 1,
		     "Se aumento el tamaño de la lista");

	pa2m_afirmar(lista_insertar_en_posicion(lista, &elemento_1, 1) == lista,
		     "Se inserto un elemento pos 1, devuelve la lista");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 1) == &elemento_1,
		     "El elemento insertado correctamente");
	pa2m_afirmar(lista_tamanio(lista) == 2,
		     "Se aumento el tamaño de la lista");

	pa2m_afirmar(lista_insertar_en_posicion(lista, &elemento_2, 2) == lista,
		     "Se inserto un elemento pos 2, devuelve la lista");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 2) == &elemento_2,
		     "El elemento insertado correctamente");
	pa2m_afirmar(lista_tamanio(lista) == 3,
		     "Se aumento el tamaño de la lista");

	int elemento_3 = 3;
	int elemento_4 = 4;
	int elemento_5 = 5;

	pa2m_afirmar(lista_insertar_en_posicion(lista, &elemento_3, 1) == lista,
		     "Se puede insertar un elemento a una lista vacia");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 1) == &elemento_3,
		     "El elemento insertado correctamente");
	pa2m_afirmar(lista_tamanio(lista) == 4,
		     "Se aumento el tamaño de la lista");

	pa2m_afirmar(lista_insertar_en_posicion(lista, &elemento_4, 4) == lista,
		     "Se puede insertar un elemento a una lista vacia");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 4) == &elemento_4,
		     "El elemento insertado correctamente");
	pa2m_afirmar(lista_tamanio(lista) == 5,
		     "Se aumento el tamaño de la lista");

	pa2m_afirmar(lista_insertar_en_posicion(lista, &elemento_5, 4) == lista,
		     "Se puede insertar un elemento a una lista vacia");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 4) == &elemento_5,
		     "El elemento insertado correctamente");
	pa2m_afirmar(lista_tamanio(lista) == 6,
		     "Se aumento el tamaño de la lista");

	lista_destruir(lista);
}
void prueba_lista_quitar()
{
	puts("PRUEBAS: lista_quitar");
	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;

	pa2m_afirmar(lista_quitar(lista_null) == 0,
		     "Se recibe lista NULL, devuelve NULL");
	pa2m_afirmar(lista_quitar(lista_vacia) == 0,
		     "Se recibe lista vacia, devuelve NULL");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;
	int elemento_3 = 3;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;
	if (lista_insertar(lista, &elemento_3) == NULL)
		return;

	pa2m_afirmar(lista_quitar(lista) == &elemento_3,
		     "Se quita correctamente el ultimo elemento");
	pa2m_afirmar(lista_tamanio(lista) == 3, "El tamaño de la lista es 3");

	pa2m_afirmar(lista_quitar(lista) == &elemento_2,
		     "Se quita el ultimo elemento de una lista");
	pa2m_afirmar(lista_tamanio(lista) == 2, "El tamaño de la lista es 2");

	pa2m_afirmar(lista_quitar(lista) == &elemento_1,
		     "Se quita el ultimo elemento de una lista");
	pa2m_afirmar(lista_tamanio(lista) == 1, "El tamaño de la lista es 1");

	pa2m_afirmar(
		lista_quitar(lista) == &elemento_0,
		"Se quita el ultimo elemento de una lista con un elemento");
	pa2m_afirmar(lista_tamanio(lista) == 0, "El tamaño de la lista es 0");

	lista_destruir(lista);
}
void prueba_lista_quitar_de_posicion()
{
	puts("PRUEBAS: lista_quitar_de_posicion");
	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;

	pa2m_afirmar(lista_quitar_de_posicion(lista_null, 10) == NULL,
		     "Se recibe lista NULL, devuelve NULL");
	pa2m_afirmar(lista_quitar_de_posicion(lista_vacia, 10) == NULL,
		     "Se recibe lista vacia, devuelve NULL");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;
	int elemento_3 = 3;
	int elemento_4 = 4;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;
	if (lista_insertar(lista, &elemento_3) == NULL)
		return;
	if (lista_insertar(lista, &elemento_4) == NULL)
		return;

	pa2m_afirmar(lista_quitar_de_posicion(lista, 10) == &elemento_4,
		     "Posicion mas grande que la lista, quita el ultimo");
	pa2m_afirmar(lista_tamanio(lista) == 4,
		     "Se redujo el tamaño de la lista");

	pa2m_afirmar(lista_quitar_de_posicion(lista, 2) == &elemento_2,
		     "Se recibe lista NULL, devuelve NULL");
	pa2m_afirmar(lista_tamanio(lista) == 3,
		     "Se redujo el tamaño de la lista");

	pa2m_afirmar(lista_quitar_de_posicion(lista, 2) == &elemento_3,
		     "Se recibe lista NULL, devuelve NULL");
	pa2m_afirmar(lista_tamanio(lista) == 2,
		     "Se redujo el tamaño de la lista");

	lista_destruir(lista);
}
void prueba_lista_elemento_en_posicion()
{
	puts("PRUEBAS: lista_elemento_en_posicion");
	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;

	pa2m_afirmar(lista_elemento_en_posicion(lista_null, 10) == NULL,
		     "Se recibe una lista null con pos 0, devuelve NULL");
	pa2m_afirmar(lista_elemento_en_posicion(lista_null, 99) == NULL,
		     "Se recibe una lista null con pos 99, devuelve NULL");
	pa2m_afirmar(lista_elemento_en_posicion(lista_vacia, 0) == NULL,
		     "Se recibe una lista vacia con pos 0, devuelve NULL");
	pa2m_afirmar(lista_elemento_en_posicion(lista_vacia, 99) == NULL,
		     "Se recibe una lista vacia con pos 99, devuelve NULL");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;
	int elemento_3 = 3;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;
	if (lista_insertar(lista, &elemento_3) == NULL)
		return;

	pa2m_afirmar(lista_elemento_en_posicion(lista, 0) == &elemento_0,
		     "EL elemento en posicion 0 coincide");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 1) == &elemento_1,
		     "EL elemento en posicion 1 coincide");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 2) == &elemento_2,
		     "EL elemento en posicion 2 coincide");
	pa2m_afirmar(lista_elemento_en_posicion(lista, 3) == &elemento_3,
		     "EL elemento en posicion 3 coincide");

	lista_destruir(lista);
}
void prueba_lista_buscar_elemento()
{
	puts("PRUEBAS: lista_buscar_elemento");
	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;

	int elemento_buscado_aux = 2;

	pa2m_afirmar(lista_buscar_elemento(lista_null, comparar_elemento,
					   &elemento_buscado_aux) == NULL,
		     "Recibe lista NULL, devuelve NULL");
	pa2m_afirmar(lista_buscar_elemento(lista_vacia, comparar_elemento,
					   &elemento_buscado_aux) == NULL,
		     "Recibe lista vacia, devuelve NULL");
	pa2m_afirmar(lista_buscar_elemento(lista_vacia, NULL,
					   &elemento_buscado_aux) == NULL,
		     "Recibe puntero a funcion NULL, devuelve NULL");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;
	int elemento_3 = 3;
	int elemento_4 = 4;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;
	if (lista_insertar(lista, &elemento_3) == NULL)
		return;
	if (lista_insertar(lista, &elemento_4) == NULL)
		return;

	//elementoes qu estan
	int elemento_buscado_0 = 0;
	int elemento_buscado_1 = 1;
	int elemento_buscado_2 = 2;
	int elemento_buscado_3 = 3;
	int elemento_buscado_4 = 4;

	//elementos que no estan
	int elemento_buscado_5 = 5;
	int elemento_buscado_6 = 6;
	int elemento_buscado_7 = 7;
	int elemento_buscado_8 = 8;
	int elemento_buscado_9 = 9;

	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_0) == &elemento_0,
		     "Numero encontrado correctamente");
	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_1) == &elemento_1,
		     "Numero encontrado correctamente");
	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_2) == &elemento_2,
		     "Numero encontrado correctamente");
	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_3) == &elemento_3,
		     "Numero encontrado correctamente");
	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_4) == &elemento_4,
		     "Numero encontrado correctamente");

	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_5) == NULL,
		     "No se encontro el elemento(no estaba en la lista)");
	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_6) == NULL,
		     "No se encontro el elemento(no estaba en la lista)");
	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_7) == NULL,
		     "No se encontro el elemento(no estaba en la lista)");
	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_8) == NULL,
		     "No se encontro el elemento(no estaba en la lista)");
	pa2m_afirmar(lista_buscar_elemento(lista, comparar_elemento,
					   &elemento_buscado_9) == NULL,
		     "No se encontro el elemento(no estaba en la lista)");

	lista_destruir(lista);
}
void prueba_lista_primero()
{
	puts("PRUEBAS: lista_primero");
	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();

	pa2m_afirmar(lista_primero(NULL) == NULL,
		     "Se recibe lista NULL, se devuelve NULL");
	pa2m_afirmar(lista_primero(lista_vacia) == NULL,
		     "Se recibe lista vacia, se devuelve NULL");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 99;
	int elemento_1 = 1;
	int elemento_2 = 2;
	int elemento_3 = 3;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;
	if (lista_insertar(lista, &elemento_3) == NULL)
		return;

	pa2m_afirmar(lista_primero(lista) == &elemento_0,
		     "Se retorna correctamente el primer valor");
	lista_quitar_de_posicion(lista, 0);
	pa2m_afirmar(
		lista_primero(lista) == &elemento_1,
		"Se quita el primer elemento, y se retorna el nuevo primer elemento");
	lista_quitar_de_posicion(lista, 0);
	pa2m_afirmar(
		lista_primero(lista) == &elemento_2,
		"Se quita el primer elemento, y se retorna el nuevo primer elemento");
	lista_quitar_de_posicion(lista, 0);
	pa2m_afirmar(
		lista_primero(lista) == &elemento_3,
		"Se quita el primer elemento, y se retorna el nuevo primer elemento");

	lista_destruir(lista);
}
void prueba_lista_ultimo()
{
	puts("PRUEBAS: lista_ultimo");
	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;

	pa2m_afirmar(lista_primero(lista_null) == NULL,
		     "Se recibe lista NULL, se devuelve NULL");
	pa2m_afirmar(lista_primero(lista_vacia) == NULL,
		     "Se recibe lista vacia, se devuelve NULL");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;
	int elemento_3 = 3;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;
	if (lista_insertar(lista, &elemento_3) == NULL)
		return;

	pa2m_afirmar(lista_ultimo(lista) == &elemento_3,
		     "Se return el ultimo correctamente");
	lista_quitar(lista);
	pa2m_afirmar(lista_ultimo(lista) == &elemento_2,
		     "Se quita el ultimo, y se returna el nuevo ultimo");
	lista_quitar(lista);
	pa2m_afirmar(lista_ultimo(lista) == &elemento_1,
		     "Se quita el ultimo, y se returna el nuevo ultimo");
	lista_quitar(lista);
	pa2m_afirmar(lista_ultimo(lista) == &elemento_0,
		     "Se quita el ultimo, y se returna el nuevo ultimo");

	lista_destruir(lista);
}
void prueba_lista_vacia()
{
	puts("PRUEBAS: lista_vacia");
	lista_t *lista_null = NULL;
	lista_t *lista_re_vacia = lista_crear();
	if (lista_re_vacia == NULL)
		return;

	pa2m_afirmar(lista_vacia(lista_null) == true,
		     "Se recibe lista NULL, devuelve true");
	pa2m_afirmar(lista_vacia(lista_re_vacia) == true,
		     "Se recibe lista vacia, devuelve true");

	lista_destruir(lista_null);
	lista_destruir(lista_re_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 99;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	pa2m_afirmar(lista_vacia(lista) == false,
		     "Se recibe una lista con un elemento, devuelve false");

	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	pa2m_afirmar(lista_vacia(lista) == false,
		     "Se recibe una lista con dos elementos, devuelve false");

	if (lista_insertar(lista, &elemento_2) == NULL)
		return;
	pa2m_afirmar(lista_vacia(lista) == false,
		     "Se recibe una lista con tres elementos, devuelve false");

	lista_destruir(lista);
}
void prueba_lista_tamanio()
{
	puts("PRUEBAS: lista_tamanio");
	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;

	pa2m_afirmar(lista_tamanio(lista_null) == 0,
		     "Se recibe lista NULL, devuelve cero");
	pa2m_afirmar(lista_tamanio(lista_vacia) == 0,
		     "Se recibe lista vacia, devuelve cero");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 99;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;

	pa2m_afirmar(lista_tamanio(lista) == 3,
		     "Se recibe una lista de tamanio 3, devuelve tres");
	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	pa2m_afirmar(lista_tamanio(lista) == 4,
		     "Se recibe una lista de tamanio 4, devuelve cuatro");
	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	pa2m_afirmar(lista_tamanio(lista) == 5,
		     "Se recibe una lista de tamanio 5, devuelve cinco");
	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	pa2m_afirmar(lista_tamanio(lista) == 6,
		     "Se recibe una lista de tamanio 6, devuelve seis");

	lista_destruir(lista);
}
void prueba_lista_con_cada_elemento()
{
	lista_t *lista_null = NULL;
	lista_t *lista_vacia = lista_crear();
	if (lista_vacia == NULL)
		return;
	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;

	int elemento_comparar = 1;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;

	pa2m_afirmar(lista_con_cada_elemento(lista_null, es_igual,
					     &elemento_comparar) == 0,
		     "Se recibe lista NULL, devuelve cero");
	pa2m_afirmar(lista_con_cada_elemento(lista_vacia, NULL,
					     &elemento_comparar) == 0,
		     "Se recibe un puntero a funcion NULL, devuelve cero");
	pa2m_afirmar(lista_con_cada_elemento(lista, es_igual,
					     &elemento_comparar) == 1,
		     "Se recibe aplico correctamente a cada elemento");
	pa2m_afirmar(lista_con_cada_elemento(lista, es_igual, &elemento_1) == 1,
		     "Se recibe aplico correctamente a cada elemento");
	pa2m_afirmar(lista_con_cada_elemento(lista, es_igual, &elemento_2) == 1,
		     "Se recibe aplico correctamente a cada elemento");

	lista_destruir(lista_null);
	lista_destruir(lista_vacia);
	lista_destruir(lista);
}

void pruebas_lista_iterador()
{
	pa2m_nuevo_grupo(
		"------------ PRUEBAS DEL TDA LISTA ITERADOR ------------");
	lista_t *lista_null = NULL;
	lista_iterador_t *iter_null = lista_iterador_crear(lista_null);
	pa2m_afirmar(iter_null == NULL,
		     "Se recibe una lista NULL, devuelve iter NULL");

	lista_destruir(lista_null);
	lista_iterador_destruir(iter_null);

	lista_t *lista_vacia = lista_crear();
	lista_iterador_t *iter_vacio = lista_iterador_crear(lista_vacia);
	pa2m_afirmar(iter_vacio != NULL,
		     "Se recibe una lista vacia, se puede crear iter");

	lista_destruir(lista_vacia);
	lista_iterador_destruir(iter_vacio);

	lista_t *lista = lista_crear();
	if (lista == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;

	if (lista_insertar(lista, &elemento_0) == NULL)
		return;
	if (lista_insertar(lista, &elemento_1) == NULL)
		return;
	if (lista_insertar(lista, &elemento_2) == NULL)
		return;

	lista_iterador_t *iter = lista_iterador_crear(lista);
	if (iter == NULL)
		return;

	pa2m_afirmar(lista_iterador_elemento_actual(iter) == &elemento_0,
		     "El elemento actual del iterador es el correcto");
	pa2m_afirmar(lista_iterador_tiene_siguiente(iter) == true,
		     "El iterador tiene siguiente");
	pa2m_afirmar(lista_iterador_avanzar(iter) == true,
		     "El iterador pudo avanzar");

	pa2m_afirmar(lista_iterador_elemento_actual(iter) == &elemento_1,
		     "El elemento actual del iterador es el correcto");
	pa2m_afirmar(lista_iterador_tiene_siguiente(iter) == true,
		     "El iterador tiene siguiente");
	pa2m_afirmar(lista_iterador_avanzar(iter) == true,
		     "El iterador pudo avanzar");

	pa2m_afirmar(lista_iterador_elemento_actual(iter) == &elemento_2,
		     "El elemento actual del iterador es el correcto");
	pa2m_afirmar(lista_iterador_tiene_siguiente(iter) == true,
		     "El iterador no tiene siguiente");
	pa2m_afirmar(lista_iterador_avanzar(iter) == false,
		     "El iterador no pudo avanzar");

	lista_destruir(lista);
	lista_iterador_destruir(iter);
}
void pruebas_cola()
{
	pa2m_nuevo_grupo("------------ PRUEBAS DEL TDA COLA ------------");
	cola_t *cola_re_vacia = cola_crear();
	pa2m_afirmar(cola_re_vacia != NULL, "Se puedo crear una cola vacia");

	cola_t *cola_null = NULL;

	cola_t *cola = cola_crear();
	if (cola == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;

	pa2m_afirmar(cola_frente(cola_re_vacia) == NULL,
		     "El elemento de frente de una cola vacia es NULL");
	pa2m_afirmar(cola_tamanio(cola_re_vacia) == 0,
		     "El tamanio de la cola vacia es 0");
	pa2m_afirmar(cola_vacia(cola_re_vacia) == true,
		     "La cola vacia esta vacia");

	putchar('\n');
	puts("Pruebo encolar");

	pa2m_afirmar(cola_encolar(cola_null, &elemento_1) == NULL,
		     "Se recibe una cola NULL, devuelve NULL");
	pa2m_afirmar(cola_frente(cola_null) == NULL,
		     "El elemento de frente de una cola null es NULL");
	pa2m_afirmar(cola_tamanio(cola_null) == 0,
		     "El tamanio de la cola nula es 0");
	pa2m_afirmar(cola_vacia(cola_null) == true, "La cola null esta vacia");

	pa2m_afirmar(cola_encolar(cola, &elemento_0) == cola,
		     "Se puedo insertar un primer elemento en la cola");
	pa2m_afirmar(cola_frente(cola) == &elemento_0,
		     "El elemento de frente coincide con el insertado");
	pa2m_afirmar(cola_tamanio(cola) == 1, "El tamanio de la cola es 1");
	pa2m_afirmar(cola_vacia(cola) == false,
		     "La cola con un elemento no esta vacia");

	pa2m_afirmar(cola_encolar(cola, &elemento_1) == cola,
		     "Se puedo insertar un segundo elemento en la cola");
	pa2m_afirmar(cola_frente(cola) == &elemento_0,
		     "El elemento de frente sigue siendo el mismo");
	pa2m_afirmar(cola_tamanio(cola) == 2, "El tamanio de la cola es 2");
	pa2m_afirmar(cola_vacia(cola) == false,
		     "La cola con dos elementos no esta vacia");

	pa2m_afirmar(cola_encolar(cola, &elemento_2) == cola,
		     "Se puedo insertar un tercer elemento en la cola");
	pa2m_afirmar(cola_frente(cola) == &elemento_0,
		     "El elemento de frente sigue siendo el mismo");
	pa2m_afirmar(cola_tamanio(cola) == 3, "El tamanio de la cola es 3");
	pa2m_afirmar(cola_vacia(cola) == false,
		     "La cola con tres elementos no esta vacia");

	putchar('\n');
	puts("Pruebo desencolar");

	pa2m_afirmar(cola_desencolar(cola_null) == NULL,
		     "Se recibe una cola NULL, devuelve NULL");
	pa2m_afirmar(cola_frente(cola_null) == NULL,
		     "El elemento de frente de una cola null es NULL");
	pa2m_afirmar(cola_tamanio(cola_null) == 0,
		     "El tamanio de la cola nula es 0");
	pa2m_afirmar(cola_vacia(cola_null) == true, "La cola null esta vacia");

	pa2m_afirmar(cola_desencolar(cola) == &elemento_0,
		     "El elemento desencolado es el correcto");
	pa2m_afirmar(
		cola_frente(cola) == &elemento_1,
		"El elemento de frente coincide es otro despues de desencolar");
	pa2m_afirmar(cola_tamanio(cola) == 2, "El tamanio de la cola es 2");
	pa2m_afirmar(cola_vacia(cola) == false,
		     "La cola con dos elemento no esta vacia");

	pa2m_afirmar(cola_desencolar(cola) == &elemento_1,
		     "El elemento desencolado es el correcto");
	pa2m_afirmar(
		cola_frente(cola) == &elemento_2,
		"El elemento de frente coincide es otro despues de desencolar");
	pa2m_afirmar(cola_tamanio(cola) == 1, "El tamanio de la cola es 1");
	pa2m_afirmar(cola_vacia(cola) == false,
		     "La cola con un elemento no esta vacia");

	pa2m_afirmar(cola_desencolar(cola) == &elemento_2,
		     "El elemento desencolado es el correcto");
	pa2m_afirmar(
		cola_frente(cola) == NULL,
		"El elemento de frente coincide es otro despues de desencolar");
	pa2m_afirmar(cola_tamanio(cola) == 0, "El tamanio de la cola es 0");
	pa2m_afirmar(cola_vacia(cola) == true,
		     "Se desemcolo todos los elemento, lista vacia");

	cola_destruir(cola_re_vacia);
	cola_destruir(cola);
}
void pruebas_pila()
{
	pa2m_nuevo_grupo("------------ PRUEBAS DEL TDA LISTA ------------");
	pila_t *pila_re_vacia = pila_crear();
	pa2m_afirmar(pila_re_vacia != NULL, "Se puedo crear una pila vacia");

	pila_t *pila_null = NULL;

	pila_t *pila = pila_crear();
	if (pila == NULL)
		return;

	int elemento_0 = 0;
	int elemento_1 = 1;
	int elemento_2 = 2;

	pa2m_afirmar(pila_tope(pila_re_vacia) == NULL,
		     "El elemento tope de una cola vacia es NULL");
	pa2m_afirmar(pila_tamanio(pila_re_vacia) == 0,
		     "El tamanio de la pila vacia es 0");
	pa2m_afirmar(pila_vacia(pila_re_vacia) == true,
		     "La pila vacia esta vacia");

	putchar('\n');
	puts("Pruebo apilar");

	pa2m_afirmar(pila_apilar(pila_null, &elemento_1) == NULL,
		     "Se recibe una pila NULL, devuelve NULL");
	pa2m_afirmar(pila_tope(pila_null) == NULL,
		     "El elemento tope de una pila null es NULL");
	pa2m_afirmar(pila_tamanio(pila_null) == 0,
		     "El tamanio de la pila nula es 0");
	pa2m_afirmar(pila_vacia(pila_null) == true, "La pila null esta vacia");

	pa2m_afirmar(pila_apilar(pila, &elemento_0) == pila,
		     "Se recibe una pila vacia, devuelve la pila");
	pa2m_afirmar(pila_tope(pila) == &elemento_0,
		     "El elemento tope de una pila null es el correcto");
	pa2m_afirmar(pila_tamanio(pila) == 1,
		     "El tamanio de la pila es 1, pues se apila un elemento");
	pa2m_afirmar(pila_vacia(pila) == false, "La pila tiene un elemento");

	pa2m_afirmar(pila_apilar(pila, &elemento_1) == pila,
		     "Se recibe una pila con un elemento, devuelve la pila");
	pa2m_afirmar(pila_tope(pila) == &elemento_1,
		     "El elemento tope de una pila es el ultimo apilado");
	pa2m_afirmar(pila_tamanio(pila) == 2,
		     "El tamanio de la pila es 2, pues se apilo dos elementos");
	pa2m_afirmar(pila_vacia(pila) == false, "La pila no esta vacia");

	pa2m_afirmar(pila_apilar(pila, &elemento_2) == pila,
		     "Se recibe una pila con un elemento, devuelve la pila");
	pa2m_afirmar(pila_tope(pila) == &elemento_2,
		     "El elemento tope de una pila es el ultimo apilado");
	pa2m_afirmar(
		pila_tamanio(pila) == 3,
		"El tamanio de la pila es 3, pues se apilo tres elementos");
	pa2m_afirmar(pila_vacia(pila) == false, "La pila no esta vacia");

	putchar('\n');
	puts("Pruebo desencolar");

	pa2m_afirmar(pila_desapilar(pila_null) == NULL,
		     "Se recibe una pila NULL, devuelve NULL");
	pa2m_afirmar(pila_tope(pila_null) == NULL,
		     "El elemento tope de una pila null es NULL");
	pa2m_afirmar(pila_tamanio(pila_null) == 0,
		     "El tamanio de la pila nula es 0");
	pa2m_afirmar(pila_vacia(pila_null) == true, "La pila null esta vacia");

	pa2m_afirmar(pila_desapilar(pila) == &elemento_2,
		     "Se recibe una pila, devuelve el tope");
	pa2m_afirmar(pila_tope(pila) == &elemento_1,
		     "El elemento tope de la pila es el correcto");
	pa2m_afirmar(pila_tamanio(pila) == 2, "El tamanio de la pila es 2");
	pa2m_afirmar(pila_vacia(pila) == false,
		     "La pila tiene dos elemento, no es vacia");

	pa2m_afirmar(pila_desapilar(pila) == &elemento_1,
		     "Se recibe una pila, devuelve el tope");
	pa2m_afirmar(pila_tope(pila) == &elemento_0,
		     "El elemento tope de la pila es el correcto");
	pa2m_afirmar(pila_tamanio(pila) == 1, "El tamanio de la pila es 1");
	pa2m_afirmar(pila_vacia(pila) == false,
		     "La pila tiene un elemento, no es vacia");

	pa2m_afirmar(pila_desapilar(pila) == &elemento_0,
		     "Se recibe una pila, devuelve el tope");
	pa2m_afirmar(pila_tope(pila) == NULL,
		     "El elemento tope de la pila es el correcto");
	pa2m_afirmar(pila_tamanio(pila) == 0,
		     "El tamanio de la pila vacia es 0");
	pa2m_afirmar(pila_vacia(pila) == true,
		     "La pila no tiene elemento, es vacia");

	pila_destruir(pila_re_vacia);
	pila_destruir(pila);
}

//---------------------------------------------------------

//---------------------------AUX---------------------------
int comparar_elemento(void *elemento, void *contexto)
{
	int *elemento_lista = (int *)elemento;
	int *elemento_buscado = (int *)contexto;

	return (*elemento_lista == *elemento_buscado) ? 0 : 1;
}

bool es_igual(void *elemento, void *contexto)
{
	int *elemento_lista = (int *)elemento;
	int *elemento_buscado = (int *)contexto;

	if (*elemento_lista == *elemento_buscado)
		return true;

	return false;
}

void mostrar_lista(lista_t *lista)
{
	if (lista == NULL) {
		printf("lista es NULL\n");
		return;
	}
	size_t posicion = 0;
	nodo_t *actual = lista->nodo_inicio;
	if (actual == NULL) {
		printf("lista vacia\n");
		putchar('\n');
		printf("elemento nodo inicio: %p\n",
		       (void *)lista->nodo_inicio);
		printf("elemento nodo final: %p\n", (void *)lista->nodo_final);
		printf("cantidad de elementos: %zd\n", lista->cantidad);
		return;
	}
	while (actual != NULL) {
		printf("posicion: %zd || elemento: %i\n", posicion,
		       *(int *)actual->elemento);
		actual = actual->siguiente;
		posicion++;
	}
	putchar('\n');
	printf("elemento nodo inicio: %i\n",
	       *(int *)lista->nodo_inicio->elemento);
	printf("elemento nodo final: %i\n",
	       *(int *)lista->nodo_final->elemento);
	printf("cantidad de elementos: %zd\n", lista->cantidad);
}
//---------------------------------------------------------
