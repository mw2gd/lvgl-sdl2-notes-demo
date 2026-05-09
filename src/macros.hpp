
#ifndef __MACROS__
#define __MACROS__

//=========================================================
// Debug Macros
//=========================================================

//=========================================================
// Macro: DEBUG_PRINT
// Description: print on debug build
//=========================================================
#if defined(DEBUG) && DEBUG > 0
 #define DEBUG_PRINT(fmt, args...) fprintf(stdout, "DEBUG: %s:%d:%s(): " fmt, \
    __FILE__, __LINE__, __func__, ##args)
#else
 #define DEBUG_PRINT(fmt, args...) /* Don't do anything in release builds */
#endif

//=========================================================
// Constants
//=========================================================
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

#define SUCCESS  0
#define FAILURE -1

#endif