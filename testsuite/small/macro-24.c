/* { dg-options "-DCE_EXTRACT_FUNCTIONS=f -DCE_EXPORT_SYMBOLS=transmem_list -DCE_RENAME_SYMBOLS" }*/

/* Reduced from glibc intl/dcigettext.c (_nl_find_msg).  The struct tag has
   the same name as the externalized variable, and only the identifier that
   names the variable must be rewritten, not the tag inside the macro
   argument.  */

#define offsetof(TYPE, MEMBER) __builtin_offsetof (TYPE, MEMBER)

struct transmem_list
{
  struct transmem_list *next;
  char data[1];
};

static struct transmem_list *transmem_list;

unsigned long f(void)
{
  transmem_list = 0;
  return offsetof (struct transmem_list, data);
}

/* { dg-final { scan-tree-dump "offsetof \(struct transmem_list, data\)" } } */
/* { dg-final { scan-tree-dump-not "struct \(\*klpe_transmem_list\)" } } */
