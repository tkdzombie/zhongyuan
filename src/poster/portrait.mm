// Build the short vertical take in its own executable with the same Metal pipeline and geometry.
#include "../render/metal.h"
#define stage featureStage
#include "../render/shots.h"
#undef stage
#include "beacon.h"
#include "../render/main.mm"
