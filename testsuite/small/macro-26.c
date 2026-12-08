/* { dg-options "-DCE_EXTRACT_FUNCTIONS=f -DCE_EXPORT_SYMBOLS=lock" }*/

/* Reduced from glibc intl/dcigettext.c (_nl_find_msg), which declares a
   static local with __libc_lock_define_initialized (static, lock).  The
   declaration ends at a macro argument that is not the last token of the
   expansion (the ';' comes from the macro body), and removing it used to
   hit the begin_id == end_id assertion of TextModifications.  */

#define define_lock(CLASS, NAME) CLASS int NAME;

int f(void)
{
  define_lock (static, lock)
  return lock++;
}

/* { dg-final { scan-tree-dump "static int \*klpe_lock;" } } */
/* { dg-final { scan-tree-dump "return \(\*klpe_lock\)\+\+;" } } */
/* { dg-final { scan-tree-dump-not "define_lock \(static, lock\)" } } */
