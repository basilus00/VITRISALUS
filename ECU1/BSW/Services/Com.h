#ifndef COM_H
#define COM_H

#include "Std_Types.h"
#include "PDU_R.h"
#include "Det.h"

// COM return status
#define COM_OK         E_OK
#define COM_NOT_OK     E_NOT_OK

// COM error codes
#define COM_E_PARAM_POINTER    0x01U  // NULL pointer error
#define COM_E_PARAM_CONFIG     0x02U  // Invalid configuration error
#define COM_E_NOT_INITIALIZED  0x03U  // Module not initialized

// Configuration definition for COM
typedef struct {
    uint8 comChannel;  // Communication channel (e.g., CAN Channel)
    uint8 signalId;    // Signal ID
    boolean isEnabled; // Enable/disable status
} Com_ConfigType;

// Data type definition for communication signals
typedef struct {
    uint8 signalValue; // Signal value (e.g., rain density)
    uint8 signalId;    // Signal ID
} Com_SignalType;

// Data type definition for PDU
typedef struct {
    PduIdType PduId;          // PDU ID
    uint8* SduDataPtr;        // Pointer to SDU data
    PduLengthType SduLength;  // SDU length
} Com_PduType;

// Initialize COM module
FUNC(void, COM_CODE) Com_Init(P2CONST(Com_ConfigType, AUTOMATIC, RTE_APPL_DATA) config);

// Send signal
FUNC(Std_ReturnType, COM_CODE) Com_SendSignal(Com_SignalIdType SignalId, P2CONST(void, AUTOMATIC, RTE_APPL_DATA) SignalDataPtr);

// Receive signal
FUNC(Std_ReturnType, COM_CODE) Com_ReceiveSignal(Com_SignalIdType SignalId, P2VAR(void, AUTOMATIC, RTE_APPL_DATA) SignalDataPtr);

// Process PDU packet
FUNC(Std_ReturnType, COM_CODE) Com_TriggerIPDUSend(PduIdType PduId);

#endif // COM_H