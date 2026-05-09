#include "pa2m.h"
#include "src/hash.h"

void prueba_hash_crear();
void prueba_hash_insertar();
void prueba_hash_quitar();
void prueba_hash_obtener();
void prueba_hash_contiene();
void prueba_hash_cantidad();
void prueba_hash_con_cada_clave();

//---------------------------AUX---------------------------
typedef bool (*funcion)(const char *clave, void *valor, void *aux);
bool es_entero_positivo(const char *clave, void *valor, void *aux);
//---------------------------------------------------------

int main()
{
	pa2m_nuevo_grupo(
		"\n======================== PRUEBAS ========================");
	prueba_hash_crear();
	prueba_hash_insertar();
	prueba_hash_quitar();
	prueba_hash_obtener();
	prueba_hash_contiene();
	prueba_hash_cantidad();
	prueba_hash_con_cada_clave();

	return pa2m_mostrar_reporte();
}

void prueba_hash_crear()
{
	puts("PRUEBAS: hash_crear");
	hash_t *hash_1 = hash_crear(3);
	hash_t *hash_2 = hash_crear(10);
	hash_t *hash_3 = hash_crear(100);
	hash_t *hash_4 = hash_crear(1000);

	pa2m_afirmar(hash_1 != NULL, "Se pudo crear un hash de capacidad 3");
	pa2m_afirmar(hash_2 != NULL, "Se pudo crear un hash de capacidad 10");
	pa2m_afirmar(hash_3 != NULL, "Se pudo crear un hash de capacidad 100");
	pa2m_afirmar(hash_4 != NULL, "Se pudo crear un hash de capacidad 1000");

	hash_destruir(hash_1);
	hash_destruir(hash_2);
	hash_destruir(hash_3);
	hash_destruir(hash_4);

	putchar('\n');
	putchar('\n');
}

void prueba_hash_insertar()
{
	puts("PRUEBAS: hash_insertar");
	hash_t *hash = hash_crear(3);
	hash_t *hash_null = NULL;

	char *clave_null = NULL;
	void *valor_null = NULL;

	char *clave_0 = "str0";
	int valor_0 = 0;
	void **anterior_0 = NULL;

	char *clave_1 = "str1";
	int valor_1 = 1;
	void *anterior_1 = anterior_0;

	char *clave_2 = "str2";
	int valor_2 = 2;
	void *anterior_2 = anterior_1;

	char *clave_3 = "str3";
	void *anterior_3 = anterior_2;

	pa2m_afirmar(hash_cantidad(hash) == 0, "Tamaño del hash 0");

	pa2m_afirmar(hash_insertar(hash, clave_null, &valor_0, anterior_0) ==
			     NULL,
		     "Recibe una clave null, devuelve null");
	pa2m_afirmar(hash_cantidad(hash) == 0,
		     "Tamaño del hash sigue siendo 0");
	pa2m_afirmar(hash_insertar(hash_null, clave_0, &valor_0, anterior_0) ==
			     NULL,
		     "Recibe hash null, devuelve null");
	pa2m_afirmar(hash_cantidad(hash) == 0,
		     "Tamaño del hash sigue siendo 0");
	putchar('\n');

	pa2m_afirmar(hash_insertar(hash, clave_0, &valor_0, anterior_0) != NULL,
		     "Se pudo insertar un par clave/valor en el hash");
	pa2m_afirmar(hash_contiene(hash, clave_0) == true,
		     "el elemento esta contenido");
	pa2m_afirmar(hash_obtener(hash, clave_0) == &valor_0,
		     "Se encontro en elemento insertado");
	pa2m_afirmar(hash_cantidad(hash) == 1, "Tamaño del hash 1");
	putchar('\n');

	pa2m_afirmar(hash_insertar(hash, clave_1, &valor_1, anterior_1) != NULL,
		     "Se pudo insertar un par clave/valor en el hash");
	pa2m_afirmar(hash_contiene(hash, clave_1) == true,
		     "el elemento esta contenido");
	pa2m_afirmar(hash_obtener(hash, clave_1) == &valor_1,
		     "Se encontro en elemento insertado");
	pa2m_afirmar(hash_cantidad(hash) == 2, "Tamaño del hash 2");
	putchar('\n');

	pa2m_afirmar(hash_insertar(hash, clave_2, &valor_2, anterior_2) != NULL,
		     "Se pudo insertar un par clave/valor en el hash");
	pa2m_afirmar(hash_contiene(hash, clave_2) == true,
		     "el elemento esta contenido");
	pa2m_afirmar(hash_obtener(hash, clave_2) == &valor_2,
		     "Se encontro en elemento insertado");
	pa2m_afirmar(hash_cantidad(hash) == 3, "Tamaño del hash 3");
	putchar('\n');

	pa2m_afirmar(
		hash_insertar(hash, clave_3, valor_null, anterior_3) != NULL,
		"Se pudo insertar un par clave/valor con valor null en el hash");
	pa2m_afirmar(hash_obtener(hash, clave_3) == valor_null,
		     "Se encontro en elemento insertado");
	pa2m_afirmar(hash_cantidad(hash) == 4, "Tamaño del hash 4");

	hash_destruir(hash);

	putchar('\n');
	putchar('\n');
}

void prueba_hash_quitar()
{
	puts("PRUEBAS: hash_quitar");
	hash_t *hash = hash_crear(3);
	hash_t *hash_null = NULL;

	char *clave_null = NULL;

	char *clave_0 = "str0";
	int valor_0 = 0;

	char *clave_1 = "str1";
	int valor_1 = 1;

	char *clave_2 = "str2";
	int valor_2 = 2;

	char *clave_3 = "str3";
	int valor_3 = 3;

	pa2m_afirmar(hash_quitar(hash_null, clave_0) == NULL,
		     "Recibe un hash null, devuelve null");
	pa2m_afirmar(hash_quitar(hash, clave_null) == NULL,
		     "Recibe una clave null, devuelve null");

	hash_insertar(hash, clave_0, &valor_0, NULL);
	hash_insertar(hash, clave_1, &valor_1, NULL);
	hash_insertar(hash, clave_2, &valor_2, NULL);
	hash_insertar(hash, clave_3, &valor_3, NULL);

	pa2m_afirmar(hash_cantidad(hash) == 4,
		     "Se crea hash de tamaño del hash 4");

	pa2m_afirmar(hash_quitar(hash, clave_0) == &valor_0,
		     "Elemento quitado coincide con lo esperado");
	pa2m_afirmar(hash_contiene(hash, clave_0) == false,
		     "el elemento no esta contenido");
	pa2m_afirmar(hash_cantidad(hash) == 3, "la cantidad del hash 3");
	putchar('\n');

	pa2m_afirmar(hash_quitar(hash, clave_1) == &valor_1,
		     "Elemento quitado coincide con lo esperado");
	pa2m_afirmar(hash_contiene(hash, clave_1) == false,
		     "el elemento no esta contenido");
	pa2m_afirmar(hash_cantidad(hash) == 2, "la cantidad del hash 2");
	putchar('\n');

	pa2m_afirmar(hash_quitar(hash, clave_2) == &valor_2,
		     "Elemento quitado coincide con lo esperado");
	pa2m_afirmar(hash_contiene(hash, clave_2) == false,
		     "el elemento no esta contenido");
	pa2m_afirmar(hash_cantidad(hash) == 1, "la cantidad del hash 1");
	putchar('\n');

	pa2m_afirmar(hash_quitar(hash, clave_3) == &valor_3,
		     "Elemento quitado coincide con lo esperado");
	pa2m_afirmar(hash_cantidad(hash) == 0, "la cantidad del hash 0");
	putchar('\n');

	hash_destruir(hash);

	putchar('\n');
	putchar('\n');
}

void prueba_hash_obtener()
{
	puts("PRUEBAS: hash_obtener");
	hash_t *hash = hash_crear(10);
	hash_t *hash_null = NULL;

	char *clave_null = NULL;

	char *clave_0 = "str0";
	int valor_0 = 0;

	char *clave_1 = "str1";
	int valor_1 = 1;

	char *clave_2 = "str2";
	int valor_2 = 2;

	char *clave_3 = "str3";
	int valor_3 = 3;

	pa2m_afirmar(hash_obtener(hash_null, clave_0) == NULL,
		     "Recibe un hash null, devuelve NULL");
	pa2m_afirmar(hash_obtener(hash, clave_null) == NULL,
		     "Recibe una clave null, devuelve NULL");
	putchar('\n');

	hash_insertar(hash, clave_0, &valor_0, NULL);
	hash_insertar(hash, clave_1, &valor_1, NULL);
	hash_insertar(hash, clave_2, &valor_2, NULL);
	hash_insertar(hash, clave_3, &valor_3, NULL);

	pa2m_afirmar(hash_obtener(hash, clave_0) == &valor_0,
		     "Se pudo obtener el elemento con la clave");
	pa2m_afirmar(hash_obtener(hash, clave_1) == &valor_1,
		     "Se pudo obtener el elemento con la clave");
	pa2m_afirmar(hash_obtener(hash, clave_2) == &valor_2,
		     "Se pudo obtener el elemento con la clave");
	pa2m_afirmar(hash_obtener(hash, clave_3) == &valor_3,
		     "Se pudo obtener el elemento con la clave");

	hash_quitar(hash, clave_1);
	hash_quitar(hash, clave_3);

	pa2m_afirmar(hash_obtener(hash, clave_1) == NULL,
		     "No se pudo obtener el elemento con la clave");
	pa2m_afirmar(hash_obtener(hash, clave_3) == NULL,
		     "No se pudo obtener el elemento con la clave");

	hash_destruir(hash);

	putchar('\n');
	putchar('\n');
}

void prueba_hash_contiene()
{
	puts("PRUEBAS: hash_contiene");
	hash_t *hash = hash_crear(10);
	hash_t *hash_null = NULL;

	char *clave_null = NULL;

	char *clave_0 = "str0";
	int valor_0 = 0;

	char *clave_1 = "str1";
	int valor_1 = 1;

	char *clave_2 = "str2";
	int valor_2 = 2;

	char *clave_3 = "str3";
	int valor_3 = 3;

	pa2m_afirmar(hash_contiene(hash_null, clave_0) == false,
		     "Recibe un hash null, devuelve false");
	pa2m_afirmar(hash_contiene(hash, clave_null) == false,
		     "Recibe una clave null, devuelve false");
	putchar('\n');

	hash_insertar(hash, clave_0, &valor_0, NULL);
	hash_insertar(hash, clave_1, &valor_1, NULL);
	hash_insertar(hash, clave_2, &valor_2, NULL);
	hash_insertar(hash, clave_3, &valor_3, NULL);

	pa2m_afirmar(hash_contiene(hash, clave_0) == true,
		     "Contiene un elemento asociado a la clave");
	pa2m_afirmar(hash_contiene(hash, clave_1) == true,
		     "Contiene un elemento asociado a la clave");
	pa2m_afirmar(hash_contiene(hash, clave_2) == true,
		     "Contiene un elemento asociado a la clave");
	pa2m_afirmar(hash_contiene(hash, clave_3) == true,
		     "Contiene un elemento asociado a la clave");

	hash_quitar(hash, clave_1);
	hash_quitar(hash, clave_3);

	pa2m_afirmar(hash_contiene(hash, clave_1) == false,
		     "No contiene un elememnto asociado a la clave");
	pa2m_afirmar(hash_contiene(hash, clave_3) == false,
		     "No contiene un elememnto asociado a la clave");

	hash_destruir(hash);

	putchar('\n');
	putchar('\n');
}

void prueba_hash_cantidad()
{
	puts("PRUEBAS: hash_cantidad");
	hash_t *hash = hash_crear(10);
	hash_t *hash_null = NULL;

	char *clave_0 = "str0";
	int valor_0 = 0;

	char *clave_1 = "str1";
	int valor_1 = 1;

	char *clave_2 = "str2";
	int valor_2 = 2;

	char *clave_3 = "str3";
	int valor_3 = 3;

	pa2m_afirmar(hash_cantidad(hash_null) == 0,
		     "Recibe un hash null, devuelve 0");
	pa2m_afirmar(hash_cantidad(hash) == 0,
		     "Recibe una hash vacio, devuelve 0");

	hash_insertar(hash, clave_0, &valor_0, NULL);
	pa2m_afirmar(hash_cantidad(hash) == 1, "El hash tiene cantidad 1");

	hash_insertar(hash, clave_1, &valor_1, NULL);
	pa2m_afirmar(hash_cantidad(hash) == 2, "El hash tiene cantidad 2");

	hash_insertar(hash, clave_2, &valor_2, NULL);
	pa2m_afirmar(hash_cantidad(hash) == 3, "El hash tiene cantidad 3");

	hash_insertar(hash, clave_3, &valor_3, NULL);
	pa2m_afirmar(hash_cantidad(hash) == 4, "El hash tiene cantidad 4");

	hash_quitar(hash, clave_3);
	pa2m_afirmar(hash_cantidad(hash) == 3, "El hash tiene cantidad 3");

	hash_quitar(hash, clave_2);
	pa2m_afirmar(hash_cantidad(hash) == 2, "El hash tiene cantidad 2");

	hash_quitar(hash, clave_1);
	pa2m_afirmar(hash_cantidad(hash) == 1, "El hash tiene cantidad 1");

	hash_quitar(hash, clave_0);
	pa2m_afirmar(hash_cantidad(hash) == 0, "El hash tiene cantidad 0");

	hash_destruir(hash);

	putchar('\n');
	putchar('\n');
}

void prueba_hash_con_cada_clave()
{
	puts("PRUEBAS: hash_con_cada_clave");
	hash_t *hash_null = NULL;
	hash_t *hash = hash_crear(10);

	int *aux = 0;

	pa2m_afirmar(hash_con_cada_clave(hash_null, &es_entero_positivo,
					 &aux) == 0,
		     "Recibe un hash null, devuelve 0");
	pa2m_afirmar(hash_con_cada_clave(hash, NULL, &aux) == 0,
		     "Recibe una f null, devuelve 0");
	putchar('\n');

	hash_destruir(hash);
}

//---------------------------AUX---------------------------
bool es_entero_positivo(const char *clave, void *valor, void *aux)
{
	if (*(int *)valor >= *(int *)aux)
		return false;

	return true;
}
//---------------------------------------------------------