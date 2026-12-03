#ifndef HUMANINPUT_H
#define HUMANINPUT_H

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"

/*----------------------------------------------------------------------------*/
/* Enum defining wiper modes                                                  */
/*----------------------------------------------------------------------------*/
// typedef enum {
//     WIPER_MODE_OFF = 0,
//     WIPER_MODE_AUTO,
//     WIPER_MODE_LOW,
//     WIPER_MODE_MEDIUM,
//     WIPER_MODE_HIGH,
//     WIPER_MODE_CLEAN
// } WiperModeType;

/*----------------------------------------------------------------------------*/
/* API Declarations                                                           */
/*----------------------------------------------------------------------------*/

/* API providing calibration data */

FUNC(void, AUTOMATIC) ProvideHumanInputData(void);

#endif /* HUMANINPUT_H */