/*
 * manejo de listas encadenadas con XDR
 * USO: ptr-encode <nombre_archivo>
 * CODIFICA y SERIALIZA una lista encadenada y la graba en el archivo 
 * ver archivo con "od -b <nombre_archivo>"
 * El contenido es: TRUE TRUE FALSE 3 C 3.5 2 B 2.5 1 A 1.5
 * La lista encadenada es: 1 A 1.5 -> 2 B 2.5 -> 3 C 3.5 NULL
 * xdr_wl "genera" la lista encadenada. Recorre la lista RECURSIVAMENTE
 */

#include <errno.h>
#include <sys/types.h>
#include <rpc/xdr.h>

typedef struct w {     // estructura de cada nodo de la lista
  int    i;
  char   c;
  float  f;
  struct w *np;
} wl;

bool_t xdr_wl(XDR *xdrp, wl *wp);

int
main (int argc, char *argv[]) {
  XDR xdr, *xdrp;
  FILE *fp;
  wl *wp, *wp1;
  unsigned char *pi, *pf;

  if (argc != 2) {
    printf ("USO: %s <fname>\n", argv[0]);
    exit (1);
  }
  if ((fp = fopen(argv[1], "w")) == NULL) {
    printf ("FOPEN\n");
    exit (1);
  }

// Construir la lista encadenada

  wp = malloc (sizeof (wl));
  wp->i = 1;
  wp->c = 'A';
  wp->f = 1.5;
  wp1 = malloc (sizeof (wl));
  wp->np = wp1;

  wp1->i = 2;
  wp1->c = 'B';
  wp1->f = 2.5;
  wp1 = malloc (sizeof (wl));
  wp->np->np = wp1;

  wp1->i = 3;
  wp1->c = 'C';
  wp1->f = 3.5;
  wp1->np = NULL;

// Desplegar la lista encadenada
  wp1 = wp;
  while (wp1 != NULL) {
    pi = (unsigned char *)&(wp1->i);
    pf = (unsigned char *)&(wp1->f);
    printf ("%d, %x, %f\n", wp1->i, wp1->c, wp1->f);
// Desplegar el int y el float de cada nodo 
    printf ("i: %u %u %u %u\n", pi[0], pi[1], pi[2], pi[3]);
    printf ("f: %u %u %u %u\n", pf[0], pf[1], pf[2], pf[3]);
    wp1 = wp1->np;
  }

  xdrp = &xdr;
  xdrstdio_create (xdrp, fp, XDR_ENCODE); // asociar XDR a STREAM
printf ("pos: %d\n", xdr_getpos(xdrp));
  xdr_wl (xdrp, wp);			  // Serializar y codificar lista
printf ("pos: %d\n", xdr_getpos(xdrp));

  if (fclose (fp) != 0) perror ("FCLOSE");
  exit (0);
}


// Filtro XDR - recorre la lista recursivamente, codifica y serializa
bool_t
xdr_wl (XDR *xdrp, wl *wp) {
  if (xdr_int (xdrp, &wp->i) == FALSE) return(FALSE);
  if (xdr_char (xdrp, &wp->c) == FALSE) return(FALSE);
  if (xdr_float (xdrp, &wp->f) == FALSE) return (FALSE);
  if (!xdr_pointer (xdrp, (char **)&(wp->np), sizeof (wl), (xdrproc_t)xdr_wl))
    return (FALSE);
  return (TRUE);
}

/*
Para compilar:

gcc file-encode-lista-STR.c -o encode \
    $(pkg-config --cflags --libs libtirpc)

*/