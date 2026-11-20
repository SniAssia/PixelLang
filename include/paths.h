#ifndef PIXELLANG_PATHS_H
#define PIXELLANG_PATHS_H
/* Compare existing inode identities and normalized destinations, including a
   missing final component. -1 means allocation or symlink resolution failure. */
int paths_same(const char *a,const char *b);
#endif
