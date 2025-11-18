#ifndef TINE_DIAGNOSTICS_H
#define TINE_DIAGNOSTICS_H

#include "tine/common.h"

// Error reporting system - stub for now
void diagnostics_init(void);
void diagnostics_error(int line, int column, const char* message);
void diagnostics_warning(int line, int column, const char* message);
bool diagnostics_has_errors(void);
void diagnostics_reset(void);

#endif // TINE_DIAGNOSTICS_H
