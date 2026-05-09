#include <string.h>
#include <stdlib.h>

#include "hash.h"

#define FACTOR_CARGA_MAXIMO 0.7

typedef struct par par_t;

struct par {
	char *clave;
	void *valor;
	par_t *siguiente;
};

struct hash {
	size_t cantidad;
	size_t capacidad;
	par_t **tabla;
};

//---------------------------AUX---------------------------
/*
 * Transforma una clave en un numero.
*/
size_t funcion_hash(const char *clave); //funcion hash djb2
/*
 * Crea un par reservando memoria necesaria.
 * 
 * Tambien reserva memoria para clave y se le 
 * asigna el valor y el par siguiente.
 * 
*/
par_t *par_crear(const char *clave, void *valor, par_t *siguiente);
/*
 * Funcion que devuelve el un booleano indicando si hay que reashear
 * cuando inserto un elemento
*/
bool hay_que_reashear_si_inserto(hash_t *hash);
/*
 * Funcion que devuelve el un booleano indicando si hay que reashear
 * cuando quito un elemento
*/
bool hay_que_reashear_si_quito(hash_t *hash);
/*
 * Funcion que redistribuye los pares claves/valores en un hash con
 * capacidad nueva.
*/
hash_t *rehashear(hash_t *hash, size_t capacidad_nueva);
/*
 * Transforma una clave y la capacidad del hash en un indice.
*/
size_t clave_y_capacidad_a_indice(const char *clave, size_t capacidad);
/*
 * Duplica un string en memoria nueva.
*/
char *str_duplicar(const char *str);
/*
 * Destruye el par y los siguientes pares liberando la memoria
 * reservada y asegurandose de invocar la funcion destructora 
 * con cada valor almacenado en el par.
 */
void destruir_par_todo(par_t *par, void (*destructor)(void *));
/*
 * Funcion que recibe un par y recorre dicho par y los siguientes,
 * aplicandole a cada par clave/valor la funcion f. Si el resultado
 * de la f es true, se aumenta el n y se sigue iterando. Y si la f
 * es false se deja de iterar y la par_con_cada_clave devuelve false.
 */
bool par_con_cada_clave(par_t *par,
			bool (*f)(const char *clave, void *valor, void *aux),
			void *aux, size_t *n);
//---------------------------------------------------------

hash_t *hash_crear(size_t capacidad) //listo
{
	if (capacidad < 3)
		capacidad = 3;

	hash_t *hash = calloc(1, sizeof(hash_t));
	if (hash == NULL)
		return NULL;

	hash->capacidad = capacidad;
	hash->tabla = calloc(capacidad, sizeof(par_t *));
	if (hash->tabla == NULL) {
		free(hash);
		return NULL;
	}
	return hash;
}

hash_t *hash_insertar(hash_t *hash, const char *clave, void *elemento,
		      void **anterior) //listo
{
	if (hash == NULL || clave == NULL)
		return NULL;

	size_t indice = clave_y_capacidad_a_indice(clave, hash->capacidad);
	par_t *actual = hash->tabla[indice];

	//si hay clave repetida
	while (actual != NULL && strcmp(actual->clave, clave) != 0)
		actual = actual->siguiente;

	if (actual != NULL) {
		if (anterior != NULL)
			*anterior = actual->valor;

		actual->valor = elemento;
		return hash;
	}
	//si NO hay clave repetida
	par_t *nuevo_par = par_crear(clave, elemento, hash->tabla[indice]);
	if (nuevo_par == NULL)
		return NULL;

	hash->tabla[indice] = nuevo_par;
	hash->cantidad++;

	if (anterior != NULL)
		*anterior = NULL;

	if (hay_que_reashear_si_inserto(hash))
		return rehashear(hash, hash->capacidad * 2);

	return hash;
}

void *hash_quitar(hash_t *hash, const char *clave)
{
	if (hash == NULL || clave == NULL)
		return NULL;

	size_t indice = clave_y_capacidad_a_indice(clave, hash->capacidad);
	par_t *actual = hash->tabla[indice];
	par_t *anterior = NULL;

	while (actual != NULL && strcmp(actual->clave, clave) != 0) {
		anterior = actual;
		actual = actual->siguiente;
	}
	if (actual != NULL) {
		if (anterior == NULL)
			hash->tabla[indice] = actual->siguiente;
		else
			anterior->siguiente = actual->siguiente;

		par_t *par_borrar = actual;
		void *valor_borrar = par_borrar->valor;
		free(par_borrar->clave);
		free(par_borrar);
		hash->cantidad--;

		if (hay_que_reashear_si_quito(hash))
			return (rehashear(hash, hash->capacidad / 2) == NULL) ?
				       NULL :
				       valor_borrar;

		return valor_borrar;
	}
	//no se encontro
	return NULL;
}

void *hash_obtener(hash_t *hash, const char *clave) //listo
{
	if (hash == NULL || clave == NULL)
		return NULL;

	size_t indice = clave_y_capacidad_a_indice(clave, hash->capacidad);
	par_t *actual = hash->tabla[indice];

	while (actual != NULL && strcmp(actual->clave, clave) != 0)
		actual = actual->siguiente;

	// Se encontró la clave, devolver el valor asociado(actual->valor).
	// De loo contrario, la clave no se encotro devolver NULL.
	return (actual != NULL) ? actual->valor : NULL;
}

bool hash_contiene(hash_t *hash, const char *clave) //listo
{
	if (hash == NULL || clave == NULL)
		return false;

	return hash_obtener(hash, clave) != NULL;
}

size_t hash_cantidad(hash_t *hash) //listo
{
	return (hash == NULL) ? 0 : hash->cantidad;
}

void hash_destruir(hash_t *hash) //listo
{
	hash_destruir_todo(hash, NULL);
}

void hash_destruir_todo(hash_t *hash, void (*destructor)(void *)) //listo
{
	if (hash == NULL)
		return;

	for (size_t i = 0; i < hash->capacidad; i++)
		destruir_par_todo(hash->tabla[i], destructor);
	free(hash->tabla);
	free(hash);
}

size_t hash_con_cada_clave(hash_t *hash,
			   bool (*f)(const char *clave, void *valor, void *aux),
			   void *aux)
{
	size_t veces_funcion = 0;
	if (hash == NULL || f == NULL)
		return veces_funcion;

	for (size_t i = 0; i < hash->capacidad; i++)
		if (par_con_cada_clave(hash->tabla[i], f, aux,
				       &veces_funcion) == false)
			return veces_funcion;
	return veces_funcion;
}

//---------------------------AUX---------------------------
size_t funcion_hash(const char *clave)
{
	size_t hash = 0;
	while (*clave) {
		hash = (hash << 5) + (size_t)*clave++;
	}
	return hash;
}
par_t *par_crear(const char *clave, void *valor, par_t *siguiente)
{
	par_t *par = malloc(sizeof(par_t));
	if (par == NULL)
		return NULL;

	par->clave = str_duplicar(clave);
	if (par->clave == NULL) {
		free(par);
		return NULL;
	}
	par->valor = valor;
	par->siguiente = siguiente;
	return par;
}
bool hay_que_reashear_si_inserto(hash_t *hash)
{
	return ((float)hash->cantidad / (float)hash->capacidad >
		FACTOR_CARGA_MAXIMO);
}
bool hay_que_reashear_si_quito(hash_t *hash)
{
	return ((float)hash->cantidad / (float)hash->capacidad <=
		FACTOR_CARGA_MAXIMO / 2.0);
}
hash_t *rehashear(hash_t *hash, size_t capacidad_nueva)
{
	par_t **tabla_nueva = calloc(capacidad_nueva, sizeof(par_t *));
	if (tabla_nueva == NULL)
		return NULL;

	for (size_t i = 0; i < hash->capacidad; i++) {
		par_t *actual = hash->tabla[i];
		while (actual != NULL) {
			par_t *siguiente = actual->siguiente;
			size_t indice = clave_y_capacidad_a_indice(
				actual->clave, capacidad_nueva);
			actual->siguiente = tabla_nueva[indice];
			tabla_nueva[indice] = actual;
			actual = siguiente;
		}
	}

	free(hash->tabla);
	hash->tabla = tabla_nueva;
	hash->capacidad = capacidad_nueva;
	return hash;
}
size_t clave_y_capacidad_a_indice(const char *clave, size_t capacidad)
{
	return funcion_hash(clave) % capacidad;
}
char *str_duplicar(const char *str)
{
	if (str == NULL)
		return NULL;

	char *str_duplicado = malloc(strlen(str) + 1);
	if (str_duplicado == NULL)
		return NULL;

	strcpy(str_duplicado, str);
	return str_duplicado;
}
void destruir_par_todo(par_t *par, void (*destructor)(void *))
{
	par_t *actual = par;
	while (actual != NULL) {
		par_t *siguiente = actual->siguiente;
		if (destructor != NULL)
			destructor(par->valor);

		free(actual->clave);
		free(actual);
		actual = siguiente;
	}
}
bool par_con_cada_clave(par_t *par,
			bool (*f)(const char *clave, void *valor, void *aux),
			void *aux, size_t *n)
{
	par_t *actual = par;
	while (actual != NULL) {
		(*n)++;
		if (f(actual->clave, actual->valor, aux) == false)
			return false;
		actual = actual->siguiente;
	}
	return true;
}

//---------------------------------------------------------