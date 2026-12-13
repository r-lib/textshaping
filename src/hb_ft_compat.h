#pragma once

#include <hb-ft.h>

// HB_OT_MATH_GLYPH_PART_FLAG_EXTENDER was called
// HB_MATH_GLYPH_PART_FLAG_EXTENDER before harfbuzz 2.6.0; older headers
// (e.g. RHEL/Rocky Linux 8's harfbuzz 1.7.5) only have the old name.
#if !HB_VERSION_ATLEAST(2, 6, 0)
#define HB_OT_MATH_GLYPH_PART_FLAG_EXTENDER HB_MATH_GLYPH_PART_FLAG_EXTENDER
#endif

// hb_ft_font_create_referenced() should always be available when harfbuzz is
// built with FreeType support, but some systems ship a libharfbuzz without it
// or with headers that don't match the library. configure link-tests the
// symbol and defines TEXTSHAPING_NO_HB_FT_REFERENCED when it is missing, in
// which case we replicate its semantics (the hb_font_t keeps the FT_Face
// alive) with the older two-argument hb_ft_font_create().
static inline hb_font_t* ts_hb_ft_font_create_referenced(FT_Face ft_face) {
#ifdef TEXTSHAPING_NO_HB_FT_REFERENCED
  FT_Reference_Face(ft_face);
  return hb_ft_font_create(ft_face, (hb_destroy_func_t) FT_Done_Face);
#else
  return hb_ft_font_create_referenced(ft_face);
#endif
}
