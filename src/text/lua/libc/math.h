/*
** math.h, for the Lua files: mathematics.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_math_h
#define lua_libc_math_h

/*
** The disc calls single-precision functions, except where the library has
** one routine for two functions, told apart by an argument, and where only
** the double-precision function is called
*/

double sub_6CD0C8 (double x, unsigned int quadrant);
double sub_6CCE98 (double x, int decimal);
double atan2 (double y, double x);
double fabs (double x);
double floor (double x);
double fmod (double x, double y);
double frexp (double x, int *exponent);
double ldexp (double x, int exponent);
double pow (double x, double y);
float acosf (float x);
float asinf (float x);
float atanf (float x);
float ceilf (float x);
float expf (float x);
float floorf (float x);
float sqrtf (float x);
float tanf (float x);

#define cos(x)	sub_6CD0C8(x, 1)
#define sin(x)	sub_6CD0C8(x, 0)
#define log(x)	sub_6CCE98(x, 0)
#define log10(x)	sub_6CCE98(x, 1)

/* given back to the compiler, under the gate's -fno-builtin */
#define fabs	__builtin_fabs
#define sqrtf	__builtin_sqrtf

#endif
