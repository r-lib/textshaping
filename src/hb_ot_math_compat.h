#pragma once

#include <hb.h>
#include <hb-ot.h>

// HarfBuzz < 2.6.0 spells this flag without the OT_ prefix (same value,
// 0x1). RHEL/Rocky/Alma 8 ship HarfBuzz 1.7.5.
#if !HB_VERSION_ATLEAST(2, 6, 0)
#define HB_OT_MATH_GLYPH_PART_FLAG_EXTENDER HB_MATH_GLYPH_PART_FLAG_EXTENDER
#endif
