/* { dg-options "-DCE_EXTRACT_FUNCTIONS=f -DCE_EXPORT_SYMBOLS=s -DCE_RENAME_SYMBOLS" }*/

/* A struct member has the same name as the externalized variable.  The
   member name inside the macro argument must not be rewritten.  */

#define ID(x) x

struct t
{
  int s;
};

static int s;

int f(struct t *p)
{
  s = 1;
  return ID (p->s);
}

/* { dg-final { scan-tree-dump "ID \(p->s\)" } } */
/* { dg-final { scan-tree-dump-not "p->\(\*klpe_s\)" } } */
