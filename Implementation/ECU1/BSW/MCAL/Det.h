#ifndef DET_H
#define DET_H

#include "Compiler.h"    
#include "Std_Types.h"

/* Error reporting macro */
#define DET_REPORT_ERROR(moduleId, instanceId, apiId, errorId) \
    Det_ReportError(moduleId, instanceId, apiId, errorId)

    
#define PDUR_E_PARAM_POINTER        0x09  /* Error: NULL pointer passed to function */
#define PDUR_E_NOT_INITIALIZED      0x0A  /* Error: PDU Router not initialized */
#define PDUR_E_TRANSMIT_FAILED      0x0B
#define CANIF_E_PARAM_POINTER       0x11  /* Error: NULL pointer in CAN Interface */
#define CANIF_E_NOT_INITIALIZED     0x12  /* Error: CAN Interface not initialized */
#define CAN_E_PARAM_POINTER         0x21  /* Error: NULL pointer in CAN driver */
#define CAN_E_NOT_INITIALIZED       0x22  /* Error: CAN driver not initialized */
#define CAN_E_PARAM_CONFIG 0x01  // Invalid configuration error code
#define CANIF_E_SEND_FAILED 0x02 

// Error codes for RTE RainWiperControl
#define RTE_E_PARAM_POINTER    0x01U  // NULL pointer error
#define RTE_E_PARAM_CONFIG     0x02U  // Configuration error
#define RTE_E_NOT_INITIALIZED  0x03U  // Not initialized error
#define RTE_E_READ_FAILED      0x04U  // Read error
#define RTE_E_SEND_FAILED      0x05U  // Transmit error

#define DET_REPORT_ERROR(moduleId, instanceId, apiId, errorId) \
    Det_ReportError(moduleId, instanceId, apiId, errorId)


/* Function declaration */
FUNC(void, DET_CODE) Det_ReportError(
    VAR(uint8, DET_VAR) ModuleId,
    VAR(uint8, DET_VAR) InstanceId,
    VAR(uint8, DET_VAR) ApiId,
    VAR(uint8, DET_VAR) ErrorId
);

#endif /* DET_H */