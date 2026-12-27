#ifndef STD_TYPES_H
#define STD_TYPES_H

/* Platform Types */
typedef signed char         sint8;
typedef unsigned char       uint8;
typedef signed short        sint16;
typedef unsigned short      uint16;
typedef signed long         sint32;
typedef unsigned long       uint32;
typedef float               float32;
typedef double              float64;
typedef unsigned char       boolean;
typedef uint16 Com_SignalIdType;

/* AUTOSAR Std_VersionInfoType definition */
typedef struct {
    uint16 vendorID;         /* Vendor ID */
    uint16 moduleID;         /* Module ID */
    uint8 sw_major_version;  /* Software major version */
    uint8 sw_minor_version;  /* Software minor version */
    uint8 sw_patch_version;  /* Software patch version */
} Std_VersionInfoType;

/* AUTOSAR Types */
typedef uint8 Std_ReturnType;

/* Message Types */
typedef struct {
    uint8 wiperSpeed;       // Wiper speed signal
    uint8 warningLight;     // Warning indicator light signal
} MessageType;

// Data structure definition for WiperSpeed and warningLight
typedef struct {
    uint8 WiperSpeed;      // Assume WiperSpeed is uint8; adjust if needed
    uint8 warningLight;  // Assume warningLight is uint8 (e.g., 0 = OK, 1 = Warning); adjust if needed
} CombinedSignalDataType;


/* AUTOSAR Defines */
#define TRUE      			1U
#define FALSE     			0U
#define E_NOT_OK    		1U
#define E_OK      			0U
#define STD_HIGH    		1U
#define STD_LOW     		0U
#define E_OK			    0U
#define E_NOK		    	1U

/* Test Types */
typedef struct {
    uint8 rainDensity;
    uint8 wiperSpeed;
    uint8 warningLight;
} WiperControlData;

typedef enum {
    WIPER_MODE_OFF = 0,
    WIPER_MODE_AUTO,
    WIPER_MODE_LOW,
    WIPER_MODE_MEDIUM,
    WIPER_MODE_HIGH,
    WIPER_MODE_CLEAN
} WiperModeType;

typedef uint16 PduIdType;

#endif /* STD_TYPE_H */