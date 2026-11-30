/*
 * Este programa recibe un arbol serializado y codificado por medio de una
 * conexion TCP/IP, recrea el arbol (lo "deserializa") y decodifica los datos 
 * de los nodos. xdr_wp hace esta tarea automaticamente. 
 * Este programa actua como servidor TCP/IP y es la contraparte de tcp-encode
 */

#include <sys/types.h>
#include <rpc/xdr.h>
#include <unistd.h>

typedef struct n {
  struct n *iz;
  int    i;
  struct n *der;
} nodo;

bool_t  xdr_nodo(XDR *xdrp, nodo *p);
void	recorrer (nodo *p);
int     errexit(const char *format, ...);
int     passiveTCP(const char *svc, int qlen);

int main (int argc, char *argv[]) {
  XDR xdr, *xdrp;
  FILE *fp;
  int sd, ns;
  int qlen = 5;
  socklen_t len;
  struct sockaddr sa;
  int pt;
  nodo *ap, *p;

  if (argc != 2) {
    errexit ("USO: tcp-decode <puertoTCP>\n");
  }

  pt = atoi (argv[1]);
  sd = passiveTCP (argv[1], qlen);
  if (sd < 0) errexit ("passiveTCP\n");
  len = 0;
  ns = accept (sd, &sa, &len);
  fp = fdopen (ns, "r");
  ap = (nodo *)malloc (sizeof (nodo));
  ap->iz = NULL;
  ap->der = NULL;

  xdrp = &xdr; 
  xdrstdio_create (xdrp, fp, XDR_DECODE);
  ap;
  p = ap;
  xdr_nodo (xdrp, p);

printf ("ARBOL: \n");
  recorrer (ap);
  xdr_destroy (xdrp);
  if (fclose (fp) != 0) perror ("FCLOSE");
  exit (0);
}

bool_t
xdr_nodo (XDR *xdrp, nodo *p) {
  if (!xdr_pointer (xdrp, (char **)&(p->iz), sizeof(nodo),(xdrproc_t)xdr_nodo))
    return (FALSE);
  if (xdr_int (xdrp, &p->i) == FALSE) return(FALSE);
  if (!xdr_pointer (xdrp,(char **)&(p->der), sizeof(nodo),(xdrproc_t)xdr_nodo))
    return (FALSE);
  return (TRUE);
}

void
recorrer (nodo *p) {
//printf ("ptr: %u\n", p);
  if (p != NULL) {
    recorrer (p->iz);
    printf ("%d\n", p->i);
    recorrer (p->der);
  }
}
