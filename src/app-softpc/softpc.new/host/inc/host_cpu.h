/*
 * VPC-XT Revision 1.0
 *
 * Title        : Sparc 2.0 Definitions for the CPU
 *
 * Description  : Structures, macros and definitions for access to the
 *                CPU registers
 *
 * Author       : Andrew Guthrie
 *
 * Notes        : This file is included by cpu.h and should NOT
 *                be included directly by any other module.
 */

/* SccsID[]="@(#)host_cpu.h     1.22 4/15/91 Copyright Insignia Solutions Ltd."; */

#ifdef CPU_30_STYLE

#ifndef _HOST_CPU_H
#define _HOST_CPU_H


#ifdef MONITOR
#error "Unsupported SoftPC mirror configuration: MONITOR"
#endif
#line 39

/*
 * Union representing different ways of accessing a register
 *
 * Should probably not be here, but is for historical reasons.
 *
 * If it goes, then host_cpu.h should have reached nirvana (i.e. be totally empty)!
 */

#ifdef BIGEND
#error "Unsupported SoftPC mirror configuration: BIGEND"
#endif /* BIGEND */
#line 90


#ifdef LITTLEND

typedef union
    {
        word    X;
    struct
        {                               /* as two bytes */
        half_word low;
        half_word high;
        } byte;
    } reg;

#endif /* LITTLEND */






#endif
#else /* CPU_30_STYLE */
#error "Unsupported SoftPC mirror configuration: !CPU_30_STYLE"
#endif /* CPU_30_STYLE */
