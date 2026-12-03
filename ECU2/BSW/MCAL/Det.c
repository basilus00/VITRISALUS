#include "Det.h"
#include "Compiler.h"  // Include Compiler.h
#include <stdio.h>

/* Development error reporting function (simulation) */
FUNC(void, DET_CODE) Det_ReportError(
    VAR(uint8, DET_VAR) ModuleId,
    VAR(uint8, DET_VAR) InstanceId,
    VAR(uint8, DET_VAR) ApiId,
    VAR(uint8, DET_VAR) ErrorId
) {
    /*printf("DET Error: Module = %u, Instance = %u, API = %u, Error = %u\n",
           ModuleId, InstanceId, ApiId, ErrorId);*/
}