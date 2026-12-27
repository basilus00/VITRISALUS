#ifndef DCM_H_
#define DCM_H_

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"

/* ============================ Macro Definitions ============================ */

#define DCM_OK         ((Std_ReturnType)0x00)
#define DCM_NOT_OK     ((Std_ReturnType)0x01)

/* Error codes for Det_ReportError */
#define DCM_E_PARAM_POINTER     0x01
#define DCM_E_PARAM_CONFIG      0x02
#define DCM_E_NOT_INITIALIZED   0x03
#define DCM_E_MEMORY            0x04


/* ============================ Data Types ============================ */

/* Initialization configuration for DCM */
typedef struct {
    uint8 isEnabled;
    uint8 sessionId;
    uint8 protocol;
} Dcm_ConfigType;

/* Diagnostic request */
typedef struct {
    uint8 requestId;
    uint8 dataLength;
    P2VAR(uint8, DCM_VAR, AUTOMATIC) data;
} Dcm_RequestType;

/* Diagnostic response */
typedef struct {
    uint8 responseId;
    uint8 dataLength;
    P2VAR(uint8, DCM_VAR, AUTOMATIC) data;
} Dcm_ResponseType;

/* ============================ API ============================ */

/* Initialize DCM module */
FUNC(void, DCM_CODE) Dcm_Init(
    P2CONST(Dcm_ConfigType, DCM_CONST, AUTOMATIC) config
);

/* Process diagnostic request */
FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessRequest(
    P2CONST(Dcm_RequestType, DCM_CONST, AUTOMATIC) request,
    P2VAR(Dcm_ResponseType, DCM_VAR, AUTOMATIC) response
);

#endif /* DCM_H_ */