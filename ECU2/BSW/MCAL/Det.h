#ifndef DET_H
#define DET_H

#include "Compiler.h"    // Include Compiler.h
#include "Std_Types.h"

/* Error reporting macro */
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