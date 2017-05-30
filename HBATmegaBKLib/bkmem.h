/*
 * bkmem.h
 *
 * Created: 30.05.2017 13:48:55
 *  Author: Anton
 */ 


#ifndef BKMEM_H_
#define BKMEM_H_


#ifndef DEVICE_MODULE_ARRAY_SIZE
/* prevent compiler error by supplying a default */
# warning "DEVICE_MODULE_ARRAY_SIZE not defined for <bkmem.h>"
/** \def DEVICE_MODULE_ARRAY_SIZE
    \brief DEVICE_MODULE_ARRAY_SIZE is the number of configured modules

    The macro F_CPU specifies the CPU frequency to be considered by
    the delay macros.  This macro is normally supplied by the
    environment (e.g. from within a project header, or the project's
    Makefile).  The value 1 MHz here is only provided as a "vanilla"
    fallback if no such user-provided definition could be found.

    In terms of the delay functions, the CPU frequency can be given as
    a floating-point constant (e.g. 3.6864E6 for 3.6864 MHz).
    However, the macros in <util/setbaud.h> require it to be an
    integer value.
 */
# define DEVICE_MODULE_ARRAY_SIZE 25
#endif

extern uint8_t error_flags;
extern module_var_typ module_var[DEVICE_MODULE_ARRAY_SIZE];

extern PROGMEM const module_parm_typ module_parm[DEVICE_MODULE_ARRAY_SIZE];
//extern const module_parm_typ module_parm[module_anz] __attribute__ ((section (".ftext")));

extern EEMEM uint16_t eeBuskopplerVersion;
extern EEMEM uint8_t eeBuskopplerNr;
extern EEMEM uint8_t eeFirmwareOK;
extern EEMEM uint8_t eeShouldEnterBootloader;




#endif /* BKMEM_H_ */