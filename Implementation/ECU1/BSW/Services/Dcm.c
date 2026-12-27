#include "Dcm.h"
#include "Compiler.h"  // Include Compiler.h
#include <stdio.h>
#include <string.h>

/* Global state simulation variables */
STATIC VAR(uint8, DCM_VAR) is_initialized = 0;
STATIC VAR(uint8, DCM_VAR) current_session = 0;

/* Initialize Dcm module */
FUNC(void, DCM_CODE) Dcm_Init(
    P2CONST(Dcm_ConfigType, DCM_CONST, AUTOMATIC) config
) {
    if (config == NULL_PTR) {
        Det_ReportError(4, 0, 0, DCM_E_PARAM_POINTER);
        return;
    }

    if (config->isEnabled) {
        is_initialized = 1;
        current_session = config->sessionId;
        printf("Dcm Module Initialized (Session ID %d, Protocol %d)\n",
               config->sessionId, config->protocol);
    } else {
        is_initialized = 0;
        Det_ReportError(4, 0, 0, DCM_E_PARAM_CONFIG);
    }
}

/* Process diagnostic request */
FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessRequest(
    P2CONST(Dcm_RequestType, DCM_CONST, AUTOMATIC) request,
    P2VAR(Dcm_ResponseType, DCM_VAR, AUTOMATIC) response
) {
    if (!is_initialized) {
        Det_ReportError(4, 0, 1, DCM_E_NOT_INITIALIZED);
        return DCM_NOT_OK;
    }

    if (request == NULL_PTR || response == NULL_PTR) {
        Det_ReportError(4, 0, 1, DCM_E_PARAM_POINTER);
        return DCM_NOT_OK;
    }

    printf("Dcm: Processing Request - ID = 0x%02X, Length = %d, Data = ",
           request->requestId, request->dataLength);
    for (VAR(uint8, AUTOMATIC) i = 0; i < request->dataLength; i++) {
        printf("0x%02X ", request->data[i]);
    }
    printf("\n");

    response->responseId = request->requestId + 0x40;
    response->dataLength = 2;
    response->data = (P2VAR(uint8, DCM_VAR, AUTOMATIC))malloc(response->dataLength * sizeof(uint8));
    if (response->data == NULL_PTR) {
        Det_ReportError(4, 0, 1, DCM_E_MEMORY);
        return DCM_NOT_OK;
    }

    response->data[0] = 0x01;
    response->data[1] = 0x00;

    printf("Dcm: Response - ID = 0x%02X, Length = %d, Data = ",
           response->responseId, response->dataLength);
    for (VAR(uint8, AUTOMATIC) j = 0; j < response->dataLength; j++) {
        printf("0x%02X ", response->data[j]);
    }
    printf("\n");

    return DCM_OK;
}