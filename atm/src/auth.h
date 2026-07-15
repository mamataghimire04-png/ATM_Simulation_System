#ifndef AUTH_H
#define AUTH_H

#include "types.h"

/* Returns index into accounts[] on success, -1 on failure */
int  user_login(Account accounts[], int count);
int  admin_login(void);

#endif
