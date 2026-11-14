#ifndef __DRALLY_H
#define __DRALLY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>
#include <SDL3/SDL.h>

#include "types.h"
#include "race_scale.h"

typedef void (*void_cb)(void);

#define S(s, type, offset)     (*(type *)((__POINTER__)(s)+(offset)))

#define Q(q)    (*(__QWORD__ *)(q))
#define D(d)	(*(__DWORD__ *)(d))
#define W(w)	(*(__WORD__ *)(w))
#define P(p)    (*(__POINTER__ *)(p))

FILE * strupr_fopen(const char * file_name, const char * mode);

typedef double  m64fp;
typedef float   m32fp;

#define F32(f)  (*(m32fp *)(f))

#define dR_PI   3.141592653589793238462643383279502884197169399375105820974

#include "types.h"

void incCounter(int counter_id);
void decCounter(int counter_id);
__DWORD__ getCounter(int counter_id);
void resetCounter(int counter_id);
void setCounter(int counter_id, __DWORD__ val);

void switch_b(__POINTER__, __POINTER__);

#include "drally_globals.h"
#include "drally_functions.h"

#endif // __DRALLY_H
