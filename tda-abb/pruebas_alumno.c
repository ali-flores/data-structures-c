#include "pa2m.h"
#include "src/abb.h"

typedef bool (*funcion)(void *, void *);
void mostrar_vector_void(void **v, size_t n);
void mostrar_vector_int(int *v, size_t n);

//------------------------PRUEBAS--------------------------
bool funcion_para_iterar(void *a, void *b);
int comparador(void *a, void *b);
bool comparador_vectores(void **v, size_t n, int *u, size_t m);
void prueba_abb_crear(void);
void prueba_abb_insertar(void);
void prueba_abb_quitar(void);
void prueba_abb_buscar(void);
void prueba_abb_con_cada_elemento(void);
void prueba_abb_recorrer(void);
//---------------------------------------------------------
int main()
{
	pa2m_nuevo_grupo("\n==================== PRUEBAS ====================");
	prueba_abb_crear();
	prueba_abb_insertar();
	prueba_abb_quitar();
	prueba_abb_buscar();
	prueba_abb_con_cada_elemento();
	prueba_abb_recorrer();
	return pa2m_mostrar_reporte();
}

//------------------------PRUEBAS--------------------------
int comparador(void *a, void *b)
{
	if (*(int *)a == *(int *)b)
		return 0;
	else if (*(int *)a < *(int *)b)
		return -1;
	else
		return 1;
}
void prueba_abb_crear(void)
{
	pa2m_nuevo_grupo("\nPRUEBAS: abb_crear");

	abb_t *arbol_null = abb_crear(NULL);
	abb_t *arbol = abb_crear(&comparador);

	pa2m_afirmar(arbol_null == NULL,
		     "Se recibe un comparador NULL, devuelve un arbol NULL");
	pa2m_afirmar(abb_vacio(arbol_null) == true,
		     "El arbol NULL creado esta vacio");
	pa2m_afirmar(abb_tamanio(arbol_null) == 0,
		     "El arbol NULL creado tiene tamanio 0");

	pa2m_afirmar(arbol != NULL,
		     "Se recibe un comparador valido, devuelve un arbol");
	pa2m_afirmar(abb_vacio(arbol) == true,
		     "El arbol recien creado esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 0,
		     "El arbol recien creado tiene tamanio 0");

	abb_destruir(arbol_null);
	abb_destruir(arbol);
}
void prueba_abb_insertar(void)
{
	pa2m_nuevo_grupo("\nPRUEBAS: abb_insertar");

	abb_t *arbol_null = abb_crear(NULL);
	abb_t *arbol = abb_crear(&comparador);

	int elemento_0 = 5;
	int elemento_1 = 3;
	int elemento_2 = 8;
	int elemento_3 = 1;
	int elemento_4 = 9;
	int elemento_5 = 6;

	pa2m_afirmar(abb_insertar(arbol_null, &elemento_0) == NULL,
		     "Se recibe un arbol NULL, devuelve NULL");
	putchar('\n');
	pa2m_afirmar(abb_insertar(arbol, &elemento_0) == arbol,
		     "Se inserta un elemento, devuelve el arbol");
	pa2m_afirmar(abb_buscar(arbol, &elemento_0) == &elemento_0,
		     "Se encuentra el elemento insertado");
	pa2m_afirmar(abb_vacio(arbol) == false,
		     "El arbol con un elemento insertado no esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 1,
		     "El arbol con un elemento insertado tienen tamanio 1");
	putchar('\n');
	pa2m_afirmar(abb_insertar(arbol, &elemento_1) == arbol,
		     "Se inserta un nuevo elemento, devuelve el arbol");
	pa2m_afirmar(abb_buscar(arbol, &elemento_1) == &elemento_1,
		     "Se encuentra el elemento insertado");
	pa2m_afirmar(abb_vacio(arbol) == false, "arbol no vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 2, "El arbol tiene tamanio 2");
	putchar('\n');
	pa2m_afirmar(abb_insertar(arbol, &elemento_2) == arbol,
		     "Se inserta un nuevo elemento, devuelve el arbol");
	pa2m_afirmar(abb_buscar(arbol, &elemento_2) == &elemento_2,
		     "Se encuentra el elemento insertado");
	pa2m_afirmar(abb_vacio(arbol) == false, "arbol no vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 3, "El arbol tiene tamanio 3");
	putchar('\n');
	pa2m_afirmar(abb_insertar(arbol, &elemento_3) == arbol,
		     "Se inserta un elemento, devuelve el arbol");
	pa2m_afirmar(abb_buscar(arbol, &elemento_3) == &elemento_3,
		     "Se encuentra el elemento insertado");
	pa2m_afirmar(abb_vacio(arbol) == false,
		     "El arbol con un elemento insertado no esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 4, "El arbol tiene tamanio 4");
	putchar('\n');
	pa2m_afirmar(abb_insertar(arbol, &elemento_4) == arbol,
		     "Se inserta un elemento, devuelve el arbol");
	pa2m_afirmar(abb_buscar(arbol, &elemento_4) == &elemento_4,
		     "Se encuentra el elemento insertado");
	pa2m_afirmar(abb_vacio(arbol) == false,
		     "El arbol con un elemento insertado no esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 5, "El arbol tiene tamanio 5");
	putchar('\n');
	pa2m_afirmar(abb_insertar(arbol, &elemento_5) == arbol,
		     "Se inserta un elemento, devuelve el arbol");
	pa2m_afirmar(abb_buscar(arbol, &elemento_5) == &elemento_5,
		     "Se encuentra el elemento insertado");
	pa2m_afirmar(abb_vacio(arbol) == false,
		     "El arbol con un elemento insertado no esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 6, "El arbol tiene tamanio 6");
	putchar('\n');

	abb_destruir(arbol_null);
	abb_destruir(arbol);
}
void prueba_abb_quitar(void)
{
	pa2m_nuevo_grupo("\nPRUEBAS: abb_quitar");

	abb_t *arbol_null = abb_crear(NULL);
	abb_t *arbol = abb_crear(&comparador);

	int elemento_0 = 5;

	abb_insertar(arbol, &elemento_0);

	pa2m_afirmar(abb_quitar(arbol_null, &elemento_0) == NULL,
		     "Se recibe un arbol null, devuelve null");
	putchar('\n');
	pa2m_afirmar(abb_quitar(arbol, &elemento_0) == &elemento_0,
		     "Se quita el unico elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_0) == NULL,
		     "No se encontro el elemento quitado");
	pa2m_afirmar(abb_vacio(arbol) == true, "El arbol esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 0, "El arbol tiene tamanio 0");
	putchar('\n');

	int elemento_1 = 3;
	int elemento_2 = 8;
	int elemento_3 = 1;
	int elemento_4 = 9;

	abb_insertar(arbol, &elemento_0);
	abb_insertar(arbol, &elemento_1);
	abb_insertar(arbol, &elemento_2);
	abb_insertar(arbol, &elemento_3);
	abb_insertar(arbol, &elemento_4);

	pa2m_afirmar(abb_quitar(arbol, &elemento_0) == &elemento_0,
		     "Se quita un elemento, devuelve el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_0) == NULL,
		     "No se encontro el elemento quitado");
	pa2m_afirmar(abb_vacio(arbol) == false, "El arbol no esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 4, "El arbol tiene tamanio 4");
	putchar('\n');
	pa2m_afirmar(abb_quitar(arbol, &elemento_1) == &elemento_1,
		     "Se quita un elemento, devuelve el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_1) == NULL,
		     "No se encontro el elemento quitado");
	pa2m_afirmar(abb_vacio(arbol) == false, "El arbol no esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 3, "El arbol tiene tamanio 3");
	putchar('\n');
	pa2m_afirmar(abb_quitar(arbol, &elemento_2) == &elemento_2,
		     "Se quita un elemento, devuelve el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_2) == NULL,
		     "No se encontro el elemento quitado");
	pa2m_afirmar(abb_vacio(arbol) == false, "El arbol no esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 2, "El arbol tiene tamanio 2");
	putchar('\n');
	pa2m_afirmar(abb_quitar(arbol, &elemento_3) == &elemento_3,
		     "Se quita un elemento, devuelve el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_3) == NULL,
		     "No se encontro el elemento quitado");
	pa2m_afirmar(abb_vacio(arbol) == false, "El arbol no esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 1, "El arbol tiene tamanio 1");
	putchar('\n');
	pa2m_afirmar(abb_quitar(arbol, &elemento_4) == &elemento_4,
		     "Se quita un elemento, devuelve el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_4) == NULL,
		     "No se encontro el elemento quitado");
	pa2m_afirmar(abb_vacio(arbol) == true, "El arbol esta vacio");
	pa2m_afirmar(abb_tamanio(arbol) == 0, "El arbol tiene tamanio 0");
	putchar('\n');

	abb_destruir(arbol_null);
	abb_destruir(arbol);
}
void prueba_abb_buscar(void)
{
	pa2m_nuevo_grupo("\nPRUEBAS: abb_buscar");

	abb_t *arbol_null = abb_crear(NULL);
	abb_t *arbol = abb_crear(&comparador);

	int elemento_0 = 5;
	int elemento_1 = 3;
	int elemento_2 = 8;
	int elemento_3 = 1;
	int elemento_4 = 9;
	int elemento_5 = 6;
	int elemento_que_no_esta = 10;

	abb_insertar(arbol, &elemento_0);
	abb_insertar(arbol, &elemento_1);
	abb_insertar(arbol, &elemento_2);
	abb_insertar(arbol, &elemento_3);
	abb_insertar(arbol, &elemento_4);
	abb_insertar(arbol, &elemento_5);

	pa2m_afirmar(abb_buscar(arbol_null, &elemento_0) == NULL,
		     "Se recibe un arbol NULL, devuelve NULL");
	putchar('\n');
	pa2m_afirmar(abb_buscar(arbol, &elemento_0) == &elemento_0,
		     "Se encontro el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_1) == &elemento_1,
		     "Se encontro el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_2) == &elemento_2,
		     "Se encontro el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_3) == &elemento_3,
		     "Se encontro el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_4) == &elemento_4,
		     "Se encontro el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_5) == &elemento_5,
		     "Se encontro el elemento");
	pa2m_afirmar(abb_buscar(arbol, &elemento_que_no_esta) == NULL,
		     "El elemento no esta");

	abb_destruir(arbol_null);
	abb_destruir(arbol);
}
void prueba_abb_con_cada_elemento(void)
{
	pa2m_nuevo_grupo("\nPRUEBAS: abb_con_cada_elemento");

	abb_t *arbol_null = abb_crear(NULL);
	abb_t *arbol = abb_crear(&comparador);

	int elemento_0 = 5;
	int elemento_1 = -3;
	int elemento_2 = 8;
	int elemento_3 = -1;
	int elemento_4 = 6;

	abb_insertar(arbol, &elemento_0);
	abb_insertar(arbol, &elemento_1);
	abb_insertar(arbol, &elemento_2);
	abb_insertar(arbol, &elemento_3);
	abb_insertar(arbol, &elemento_4);

	int cero = 0;
	void *aux = &cero;

	size_t tamanio_1 = abb_con_cada_elemento(arbol, PREORDEN,
						 &funcion_para_iterar, aux);
	size_t tamanio_2 = abb_con_cada_elemento(arbol, INORDEN,
						 &funcion_para_iterar, aux);
	size_t tamanio_3 = abb_con_cada_elemento(arbol, POSTORDEN,
						 &funcion_para_iterar, aux);

	pa2m_afirmar(abb_con_cada_elemento(arbol_null, PREORDEN,
					   funcion_para_iterar, aux) == 0,
		     "Recibo un arbol null, devuelve cantidad 0");
	pa2m_afirmar(abb_con_cada_elemento(arbol, 3, funcion_para_iterar,
					   aux) == 0,
		     "Recibo un recorrido no valido, devuelve cantidad 0");
	pa2m_afirmar(abb_con_cada_elemento(arbol, PREORDEN, NULL, aux) == 0,
		     "Recibo una funcion null, devuelve cantidad 0");
	putchar('\n');
	pa2m_afirmar(tamanio_1 == 2,
		     "Valor deveuelto correcto en el iterador preorden");
	pa2m_afirmar(tamanio_2 == 1,
		     "Valor deveuelto correcto en el iterador inorden");
	pa2m_afirmar(tamanio_3 == 1,
		     "Valor deveuelto correcto en el iterador postorden");

	abb_destruir(arbol_null);
	abb_destruir(arbol);
}
void prueba_abb_recorrer(void)
{
	pa2m_nuevo_grupo("\nPRUEBAS: abb_recorrer");

	abb_t *arbol = abb_crear(&comparador);
	abb_t *arbol_null = abb_crear(NULL);

	int elemento_0 = 5;
	int elemento_1 = 3;
	int elemento_2 = 8;
	int elemento_3 = 9;
	int elemento_4 = 6;

	abb_insertar(arbol, &elemento_0);
	abb_insertar(arbol, &elemento_1);
	abb_insertar(arbol, &elemento_2);
	abb_insertar(arbol, &elemento_3);
	abb_insertar(arbol, &elemento_4);

	void *arreglo_preorden[5];
	void *arreglo_inorden[5];
	void *arreglo_postorden[5];

	int arreglo_preorden_correcto[] = { 5, 3, 8, 6, 9 };
	int arreglo_inorden_correcto[] = { 3, 5, 6, 8, 9 };
	int arreglo_postorden_correcto[] = { 3, 6, 9, 8, 5 };

	size_t tamanio_1 = abb_recorrer(arbol, PREORDEN, arreglo_preorden, 5);
	size_t tamanio_2 = abb_recorrer(arbol, INORDEN, arreglo_inorden, 5);
	size_t tamanio_3 = abb_recorrer(arbol, POSTORDEN, arreglo_postorden, 5);

	pa2m_afirmar(abb_recorrer(arbol_null, PREORDEN, arreglo_preorden, 5) ==
			     0,
		     "Recibo un arbol null, devuelve cantidad 0");
	pa2m_afirmar(abb_recorrer(arbol, 3, arreglo_preorden, 5) == 0,
		     "Recibo un recorrido no valido, devuelve cantidad 0");
	pa2m_afirmar(abb_recorrer(arbol, PREORDEN, NULL, 5) == 0,
		     "Recibo un arreglo null, devuelve cantidad 0");
	pa2m_afirmar(abb_recorrer(arbol, PREORDEN, arreglo_preorden, 0) == 0,
		     "Recibo largo del vector 0, devuelve cantidad 0");
	putchar('\n');
	pa2m_afirmar(comparador_vectores(arreglo_preorden, tamanio_1,
					 arreglo_preorden_correcto, 5) == true,
		     "Recorrido preorden correcto");
	pa2m_afirmar(tamanio_1 == 5,
		     "Valor deveuelto correcto en el recorrido preorden");
	pa2m_afirmar(comparador_vectores(arreglo_inorden, tamanio_2,
					 arreglo_inorden_correcto, 5) == true,
		     "Recorrido inorden correcto");
	pa2m_afirmar(tamanio_2 == 5,
		     "Valor deveuelto correcto en el recorrido inorden");
	pa2m_afirmar(comparador_vectores(arreglo_postorden, tamanio_3,
					 arreglo_postorden_correcto, 5) == true,
		     "Recorrido postorden correcto");
	pa2m_afirmar(tamanio_3 == 5,
		     "Valor deveuelto correcto en el recorrido postorden");

	abb_destruir(arbol);
	abb_destruir(arbol_null);
}

void mostrar_vector_void(void **v, size_t n)
{
	for (size_t i = 0; i < n; i++) {
		int *valor = (int *)v[i];
		printf("%i ", *valor);
	}
	putchar('\n');
}
void mostrar_vector_int(int *v, size_t n)
{
	for (size_t i = 0; i < n; i++) {
		printf("%i ", v[i]);
	}
	putchar('\n');
}
bool comparador_vectores(void **v, size_t n, int *u, size_t m)
{
	for (size_t i = 0; i < n; i++) {
		int *valor = (int *)v[i];
		if (*valor != u[i])
			return false;
	}
	return true;
}

bool funcion_para_iterar(void *a, void *b)
{
	if (*(int *)a > *(int *)b)
		return true;

	return false;
}
//---------------------------------------------------------
