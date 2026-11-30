/*
 * Este programa recibe un arbol serializado y codificado por medio de una
 * conexion TCP/IP, recrea el arbol (lo "deserializa") y decodifica los datos 
 * de los nodos. xdr_wp hace esta tarea automaticamente. 
 * Este programa actua como servidor TCP/IP y es la contraparte de tcp-encode
 */

#include <sys/types.h>
#include <rpc/xdr.h>

typedef struct n {
  struct n *iz;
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

  if (argc != 2) {
    printf ("USO: %s <fname>\n", argv[0]); exit(1);
  }

  fp = fopen (argv[1], "r");
  if (fp==NULL) {printf ("FDOPEN\n"); exit(1);}
  ap = (nodo *)malloc (sizeof (nodo));

  xdrp = &xdr; 
  xdrstdio_create (xdrp, fp, XDR_DECODE);
  xdr_nodo (xdrp, ap);
  recorrer (ap);
  if (fclose (fp) != 0) perror ("FCLOSE");
  xdr_destroy (xdrp);
  exit (0);
}

bool_t
xdr_nodo (XDR *xdrp, nodo *p) {
  printf("Izquierdo antes: %p\n", (void *)p->iz);
  if (!xdr_pointer (xdrp, (char **)&(p->iz), sizeof(nodo),(xdrproc_t)xdr_nodo))
    return (FALSE);
  printf("Izquierdo despues: %p\n", (void *)p->iz);
  if (xdr_int (xdrp, &p->i) == FALSE) return(FALSE);
  printf("Derecho antes: %p\n", (void *)p->der);
  if (!xdr_pointer (xdrp,(char **)&(p->der), sizeof(nodo),(xdrproc_t)xdr_nodo))
    return (FALSE);
  printf("Derecho despues: %p\n", (void *)p->der);
  return (TRUE);
}

void
recorrer (nodo *p) {
  if (p != NULL) {
    recorrer (p->iz);
    printf ("%d\n", p->i);
    recorrer (p->der);
  }
}

/*

Compilar

gcc -Wall -Wextra file-decode-arbol-STR.c -o decode-tree \
    $(pkg-config --cflags --libs libtirpc)

*/