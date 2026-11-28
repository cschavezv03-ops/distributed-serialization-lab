/*
 * manejo de listas encadenadas con XDR
 * DECODIFICA y DESERIALIZA desde archivo portable.ptr
 * ver archivo portable.ptr con "od -b portable.ptr"
 * El contenido es: TRUE TRUE FALSE 3 3 3.0 2 2 2.0 1 1 1.0
 * xdr_wl "regenera" lista encadenada
 */

#include <errno.h>
#include <sys/types.h>
#include <rpc/xdr.h>

typedef struct w {
  int    i;
  char	 c;
  float  f;
  struct w *np;
} wl;

bool_t xdr_wl(XDR *xdrp, wl *wp);

int
main (int argc, char *argv[]) {
  XDR xdr, *xdrp;
  FILE *fp;
  wl *wlp, *wp;

  if (argc != 2) {
    printf ("USO: xdrio <fname>\n");
    exit (1);
  }
  if ((fp = fopen(argv[1], "r")) == NULL) {
    printf ("FOPEN\n");
    exit (1);
  }

  xdrp = &xdr;
  xdrstdio_create (xdrp, fp, XDR_DECODE);
  wlp = malloc (sizeof (wl));
  xdr_wl (xdrp, wlp);
  if (fclose (fp) != 0) perror ("FCLOSE");

  wp = wlp;
  while (wp != NULL) {
    printf ("%d, %x, %e\n", wp->i, wp->c, wp->f);
    wp = wp->np;
  }

  exit (0);
}

bool_t
xdr_wl (XDR *xdrp, wl *wp) {
  if (xdr_float (xdrp, &wp->f) == FALSE) return (FALSE);
  //if (xdr_int (xdrp, &wp->i) == FALSE) return(FALSE);
  if (xdr_char (xdrp, &wp->c) == FALSE) return(FALSE);
  if (xdr_int (xdrp, &wp->i) == FALSE) return(FALSE);
  //if (xdr_float (xdrp, &wp->f) == FALSE) return (FALSE);
  if (!xdr_pointer (xdrp, (char **)&(wp->np), sizeof (wl), (xdrproc_t)xdr_wl))
    return (FALSE);
  return (TRUE);
}

/*
Para compilar

gcc -Wall -Wextra file-decode-lista-STR.c -o decode \
    $(pkg-config --cflags --libs libtirpc)

*/