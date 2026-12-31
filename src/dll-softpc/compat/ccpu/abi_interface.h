#ifndef DLL_SOFTPC_COMPAT_CCPU_ABI_H
#define DLL_SOFTPC_COMPAT_CCPU_ABI_H

/* Match the recovered CCPU ABI (IU32 is unsigned long on Windows). No CPU
 * state is duplicated here; these are the original register accessors. */
#define DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(name) \
    extern unsigned long c_get##name(void); \
    extern void c_set##name(unsigned long value)
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EAX);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(ECX);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EDX);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EBX);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(ESP);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EBP);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(ESI);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EDI);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EIP);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EFLAGS);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(CR0);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(CR2);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(CR3);
#undef DLL_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER
/* The original segment setters catch CPU exceptions and return their number. */
#define DLL_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(name) \
    extern unsigned short c_get##name(void); \
    extern long c_set##name(unsigned short value); \
    extern unsigned long c_get##name##_BASE(void); \
    extern unsigned long c_get##name##_LIMIT(void); \
    extern unsigned short c_get##name##_AR(void); \
    extern unsigned short c_get##name##_SELECTOR(void); \
    extern void c_set##name##_SELECTOR(unsigned short value); \
    extern void c_set##name##_BASE_LIMIT_AR(unsigned long base, \
        unsigned long limit, unsigned short ar)
DLL_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(ES);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(CS);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(SS);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(DS);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(FS);
DLL_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(GS);
#undef DLL_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT
extern unsigned long c_getGDT_BASE(void), c_getIDT_BASE(void);
extern unsigned short c_getGDT_LIMIT(void), c_getIDT_LIMIT(void);
extern unsigned long c_getLDT_BASE(void), c_getLDT_LIMIT(void);
extern unsigned short c_getLDT_SELECTOR(void);
extern unsigned long c_getTR_BASE(void), c_getTR_LIMIT(void);
extern unsigned short c_getTR_SELECTOR(void), c_getTR_AR(void);

extern long c_getCPL(void);
extern void c_setCPL(long value);
extern void c_setGDT_BASE_LIMIT(unsigned long base, unsigned short limit);
extern void c_setIDT_BASE_LIMIT(unsigned long base, unsigned short limit);
extern void c_setLDT_SELECTOR(unsigned short selector);
extern void c_setLDT_BASE_LIMIT(unsigned long base, unsigned long limit);
extern void c_setTR_SELECTOR(unsigned short selector);
extern void c_setTR_BASE_LIMIT_AR(unsigned long base, unsigned long limit,
    unsigned short ar);

void setup_breakpoints(void);
void c_cpu_init(void);
void c_cpu_reset(void);
void c_cpu_simulate(void);
void c_cpu_unsimulate(void);
void c_cpu_terminate(void);

#endif
