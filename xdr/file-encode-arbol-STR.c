/*
 * Este programa codifica y serializa un arbol binario y lo envia por una
 * conexion TCP/IP. Actua como cliente.
 * xdr_pointer procesa el arbol recursivamente: escribe TRUE si el siguiente 
 * pointer no es NULL y llama xdr_reference para codificar el nodo usando
 * xdr_wl. Cuando el siguiente pointer es NULL, escribe FALSE y retorna
 * FALSE a xdr_wp
 */

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <rpc/xdr.h>

// Estructura de datos en cada nodo del arbol
typedef struct n {
  struct n *izq;
  int    i;
  struct n *der;
} nodo;

bool_t  xdr_nodo(XDR *xdrp, nodo *ap);
void	recorrer (nodo *ap);

int
main (int argc, char *argv[]) {
  XDR xdr, *xdrp;
  FILE *fp;
  nodo *ap, *p;
  char fname[20];

  if (argc != 2) {
    printf ("USO: %s <fname> \n", argv[0]);
    exit(1);
  }
  strcpy(fname, argv[1]);
  printf ("FNAME: %s\n", fname);
  fp = fopen (fname, "w");
  if (fp == NULL) printf ("fdopen\n");

// Construccion "manual" del arbol

  ap = (nodo *)malloc (sizeof (nodo));
  ap->i = 1;

  p = (nodo *)malloc (sizeof (nodo));
  p->i = 2;
  ap->izq = p;

  p = (nodo *)malloc (sizeof (nodo));
  p->i = 5;
  ap->der = p;
  p->izq = NULL;

  p = (nodo *)malloc (sizeof (nodo));
  p->i = 3;
  ap->izq->izq = p;
  p->izq = NULL;
  p->der = NULL;

  p = (nodo *)malloc (sizeof (nodo));
  p->i = 4;
  ap->izq->der = p;
  p->izq = NULL;
  p->der = NULL;

  p = (nodo *)malloc (sizeof (nodo));
  p->i = 6;
  ap->der->der = p;
  p->izq = NULL;
  p->der = NULL;

// Funcion que recorre el arbol recursivamente (subarbol izquierdo, raiz, 
// subarbol derecho) imprimiendo el campo int de cada nodo.
  recorrer (ap);
  
  xdrp = &xdr;

// Relaciona xdr con la conexion tcp/ip
  xdrstdio_create (xdrp, fp, XDR_ENCODE);

// Filtro xdr que recorre el arbol recursivamente, codificando los nodos y
// serializandolos
  xdr_nodo (xdrp, ap);
  if (fclose (fp) != 0) perror ("FCLOSE");
  xdr_destroy (xdrp);
  exit (0);
}

bool_t
xdr_nodo (XDR *xdrp, nodo *p) {
  if (!xdr_pointer (xdrp, (char **)&(p->izq), sizeof(nodo),(xdrproc_t)xdr_nodo))
    return (FALSE);
  if (xdr_int (xdrp, &p->i) == FALSE) return(FALSE);
  if (!xdr_pointer (xdrp,(char **)&(p->der), sizeof(nodo),(xdrproc_t)xdr_nodo))
    return (FALSE);
  return (TRUE);
}

void
recorrer (nodo *p) {
  if (p != NULL) {
    recorrer (p->izq);
    printf ("%d\n", p->i);
    recorrer (p->der);
  }
}

/*

Compilar

gcc -Wall -Wextra file-encode-arbol-STR.c -o encode-tree \
    $(pkg-config --cflags --libs libtirpc)

*/
