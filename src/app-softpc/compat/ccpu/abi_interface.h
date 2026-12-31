#ifndef APP_SOFTPC_COMPAT_CCPU_ABI_H
#define APP_SOFTPC_COMPAT_CCPU_ABI_H

/* Match the recovered CCPU ABI (IU32 is unsigned long on Windows). No CPU
 * state is duplicated here; these are the original register accessors. */
#define APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(name) \
    extern unsigned long c_get##name(void); \
    extern void c_set##name(unsigned long value)
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EAX);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(ECX);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EDX);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EBX);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(ESP);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EBP);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(ESI);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EDI);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EIP);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(EFLAGS);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(CR0);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(CR2);
APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER(CR3);
#undef APP_SOFTPC_COMPAT_CCPU_DECLARE_REGISTER
/* The original segment setters catch CPU exceptions and return their number. */
#define APP_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(name) \
    extern unsigned short c_get##name(void); \
    extern long c_set##name(unsigned short value); \
    extern unsigned long c_get##name##_BASE(void); \
    extern unsigned long c_get##name##_LIMIT(void); \
    extern unsigned short c_get##name##_AR(void); \
    extern unsigned short c_get##name##_SELECTOR(void); \
    extern void c_set##name##_SELECTOR(unsigned short value); \
    extern void c_set##name##_BASE_LIMIT_AR(unsigned long base, \
        unsigned long limit, unsigned short ar)
APP_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(ES);
APP_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(CS);
APP_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(SS);
APP_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(DS);
APP_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(FS);
APP_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT(GS);
#undef APP_SOFTPC_COMPAT_CCPU_DECLARE_SEGMENT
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
