#ifndef INCLUDE_JUDGEMENT_H
#define INCLUDE_JUDGEMENT_H

#include "appstate.h"
#include "controller.h"

void
judgement_tick(void **judgement, struct Appstate *st, struct ObjSuperMeth *ctx);

int
judgement_render(void **note_, struct Appstate *st);

#endif
