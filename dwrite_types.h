/* Public C99 data types and COM identities. Interface pointers may be
 * exchanged independently of which methods the portable backend implements. */
#ifndef ZIRAN_DWRITE_TYPES_H
#define ZIRAN_DWRITE_TYPES_H
typedef struct IDWriteBitmapRenderTarget IDWriteBitmapRenderTarget;

struct IDWriteBitmapRenderTarget {
  const struct IDWriteBitmapRenderTargetVtbl *lpVtbl;
};

static const IID IID_IDWriteBitmapRenderTarget = {
    0x5e5a32a3, 0x8dff, 0x4773, {0x9f, 0xf6, 0x6, 0x96, 0xea, 0xb7, 0x72, 0x67}};
typedef struct IDWriteFont IDWriteFont;

struct IDWriteFont {
  const struct IDWriteFontVtbl *lpVtbl;
};

static const IID IID_IDWriteFont = {
    0xacd16696, 0x8c14, 0x4f5d, {0x87, 0x7e, 0xfe, 0x3f, 0xc1, 0xd3, 0x27, 0x37}};

struct IDWriteFontCollection {
  const struct IDWriteFontCollectionVtbl *lpVtbl;
};

static const IID IID_IDWriteFontCollection = {
    0xa84cee02, 0x3eea, 0x4eee, {0xa8, 0x27, 0x87, 0xc1, 0xa0, 0x2a, 0xf, 0xcc}};
typedef struct IDWriteFontCollectionLoader IDWriteFontCollectionLoader;

struct IDWriteFontCollectionLoader {
  const struct IDWriteFontCollectionLoaderVtbl *lpVtbl;
};

static const IID IID_IDWriteFontCollectionLoader = {
    0xcca920e4, 0x52f0, 0x492b, {0xbf, 0xa8, 0x29, 0xc7, 0x2e, 0xe0, 0xa4, 0x68}};
typedef struct IDWriteFontFace IDWriteFontFace;

struct IDWriteFontFace {
  const struct IDWriteFontFaceVtbl *lpVtbl;
};

static const IID IID_IDWriteFontFace = {
    0x5f49804d, 0x7024, 0x4d43, {0xbf, 0xa9, 0xd2, 0x59, 0x84, 0xf5, 0x38, 0x49}};
typedef struct IDWriteFontFamily IDWriteFontFamily;

struct IDWriteFontFamily {
  const struct IDWriteFontFamilyVtbl *lpVtbl;
};

static const IID IID_IDWriteFontFamily = {
    0xda20d8ef, 0x812a, 0x4c43, {0x98, 0x2, 0x62, 0xec, 0x4a, 0xbd, 0x7a, 0xdd}};
typedef struct IDWriteFontFile IDWriteFontFile;

struct IDWriteFontFile {
  const struct IDWriteFontFileVtbl *lpVtbl;
};

static const IID IID_IDWriteFontFile = {
    0x739d886a, 0xcef5, 0x47dc, {0x87, 0x69, 0x1a, 0x8b, 0x41, 0xbe, 0xbb, 0xb0}};
typedef struct IDWriteFontFileEnumerator IDWriteFontFileEnumerator;

struct IDWriteFontFileEnumerator {
  const struct IDWriteFontFileEnumeratorVtbl *lpVtbl;
};

static const IID IID_IDWriteFontFileEnumerator = {
    0x72755049, 0x5ff7, 0x435d, {0x83, 0x48, 0x4b, 0xe9, 0x7c, 0xfa, 0x6c, 0x7c}};
typedef struct IDWriteFontFileLoader IDWriteFontFileLoader;

struct IDWriteFontFileLoader {
  const struct IDWriteFontFileLoaderVtbl *lpVtbl;
};

static const IID IID_IDWriteFontFileLoader = {
    0x727cad4e, 0xd6af, 0x4c9e, {0x8a, 0x8, 0xd6, 0x95, 0xb1, 0x1c, 0xaa, 0x49}};
typedef struct IDWriteFontFileStream IDWriteFontFileStream;

struct IDWriteFontFileStream {
  const struct IDWriteFontFileStreamVtbl *lpVtbl;
};

static const IID IID_IDWriteFontFileStream = {
    0x6d4865fe, 0xab8, 0x4d91, {0x8f, 0x62, 0x5d, 0xd6, 0xbe, 0x34, 0xa3, 0xe0}};
typedef struct IDWriteFontList IDWriteFontList;

struct IDWriteFontList {
  const struct IDWriteFontListVtbl *lpVtbl;
};

static const IID IID_IDWriteFontList = {
    0x1a0d8438, 0x1d97, 0x4ec1, {0xae, 0xf9, 0xa2, 0xfb, 0x86, 0xed, 0x6a, 0xcb}};
typedef struct IDWriteGdiInterop IDWriteGdiInterop;

struct IDWriteGdiInterop {
  const struct IDWriteGdiInteropVtbl *lpVtbl;
};

static const IID IID_IDWriteGdiInterop = {
    0x1edd9491, 0x9853, 0x4299, {0x89, 0x8f, 0x64, 0x32, 0x98, 0x3b, 0x6f, 0x3a}};
typedef struct IDWriteGlyphRunAnalysis IDWriteGlyphRunAnalysis;

struct IDWriteGlyphRunAnalysis {
  const struct IDWriteGlyphRunAnalysisVtbl *lpVtbl;
};

static const IID IID_IDWriteGlyphRunAnalysis = {
    0x7d97dbf7, 0xe085, 0x42d4, {0x81, 0xe3, 0x6a, 0x88, 0x3b, 0xde, 0xd1, 0x18}};
typedef struct IDWriteInlineObject IDWriteInlineObject;

struct IDWriteInlineObject {
  const struct IDWriteInlineObjectVtbl *lpVtbl;
};

static const IID IID_IDWriteInlineObject = {
    0x8339fde3, 0x106f, 0x47ab, {0x83, 0x73, 0x1c, 0x62, 0x95, 0xeb, 0x10, 0xb3}};
typedef struct IDWriteLocalFontFileLoader IDWriteLocalFontFileLoader;

struct IDWriteLocalFontFileLoader {
  const struct IDWriteLocalFontFileLoaderVtbl *lpVtbl;
};

static const IID IID_IDWriteLocalFontFileLoader = {
    0xb2d9f3ec, 0xc9fe, 0x4a11, {0xa2, 0xec, 0xd8, 0x62, 0x8, 0xf7, 0xc0, 0xa2}};
typedef struct IDWriteLocalizedStrings IDWriteLocalizedStrings;

struct IDWriteLocalizedStrings {
  const struct IDWriteLocalizedStringsVtbl *lpVtbl;
};

static const IID IID_IDWriteLocalizedStrings = {
    0x8256209, 0x99a, 0x4b34, {0xb8, 0x6d, 0xc2, 0x2b, 0x11, 0xe, 0x77, 0x71}};
typedef struct IDWritePixelSnapping IDWritePixelSnapping;

struct IDWritePixelSnapping {
  const struct IDWritePixelSnappingVtbl *lpVtbl;
};

static const IID IID_IDWritePixelSnapping = {
    0xeaf3a2da, 0xecf4, 0x4d24, {0xb6, 0x44, 0xb3, 0x4f, 0x68, 0x42, 0x2, 0x4b}};
typedef struct IDWriteTextAnalysisSink IDWriteTextAnalysisSink;

struct IDWriteTextAnalysisSink {
  const struct IDWriteTextAnalysisSinkVtbl *lpVtbl;
};

static const IID IID_IDWriteTextAnalysisSink = {
    0x5810cd44, 0xca0, 0x4701, {0xb3, 0xfa, 0xbe, 0xc5, 0x18, 0x2a, 0xe4, 0xf6}};
typedef struct IDWriteTextAnalysisSource IDWriteTextAnalysisSource;

struct IDWriteTextAnalysisSource {
  const struct IDWriteTextAnalysisSourceVtbl *lpVtbl;
};

static const IID IID_IDWriteTextAnalysisSource = {
    0x688e1a58, 0x5094, 0x47c8, {0xad, 0xc8, 0xfb, 0xce, 0xa6, 0xa, 0xe9, 0x2b}};
typedef struct IDWriteTextAnalyzer IDWriteTextAnalyzer;

struct IDWriteTextAnalyzer {
  const struct IDWriteTextAnalyzerVtbl *lpVtbl;
};

static const IID IID_IDWriteTextAnalyzer = {
    0xb7e6163e, 0x7f46, 0x43b4, {0x84, 0xb3, 0xe4, 0xe6, 0x24, 0x9c, 0x36, 0x5d}};
typedef struct IDWriteTextLayout IDWriteTextLayout;

struct IDWriteTextLayout {
  const struct IDWriteTextLayoutVtbl *lpVtbl;
};

static const IID IID_IDWriteTextLayout = {
    0x53737037, 0x6d14, 0x410b, {0x9b, 0xfe, 0xb, 0x18, 0x2b, 0xb7, 0x9, 0x61}};
typedef struct IDWriteTextRenderer IDWriteTextRenderer;

struct IDWriteTextRenderer {
  const struct IDWriteTextRendererVtbl *lpVtbl;
};

static const IID IID_IDWriteTextRenderer = {
    0xef8a8135, 0x5cc6, 0x45fe, {0x88, 0x25, 0xc5, 0xa0, 0x72, 0x4e, 0xb8, 0x19}};
typedef struct IDWriteTypography IDWriteTypography;

struct IDWriteTypography {
  const struct IDWriteTypographyVtbl *lpVtbl;
};

static const IID IID_IDWriteTypography = {
    0x55f1112b, 0x1dc2, 0x4b3c, {0x95, 0x41, 0xf4, 0x68, 0x94, 0xed, 0x85, 0xb6}};
#define DWRITE_ALPHA_MAX 255
#define DWRITE_ERR_BASE 0x5000
#define DWRITE_MAKE_OPENTYPE_TAG(a, b, c, d)                                           \
  ((UINT32)(BYTE)(a) | ((UINT32)(BYTE)(b) << 8) | ((UINT32)(BYTE)(c) << 16) |          \
   ((UINT32)(BYTE)(d) << 24))

typedef enum {
  DWRITE_FONT_FILE_TYPE_UNKNOWN = 0,
  DWRITE_FONT_FILE_TYPE_CFF = 1,
  DWRITE_FONT_FILE_TYPE_TRUETYPE = 2,
  DWRITE_FONT_FILE_TYPE_OPENTYPE_COLLECTION = 3,
  DWRITE_FONT_FILE_TYPE_TYPE1_PFM = 4,
  DWRITE_FONT_FILE_TYPE_TYPE1_PFB = 5,
  DWRITE_FONT_FILE_TYPE_VECTOR = 6,
  DWRITE_FONT_FILE_TYPE_BITMAP = 7,
  DWRITE_FONT_FILE_TYPE_TRUETYPE_COLLECTION = DWRITE_FONT_FILE_TYPE_OPENTYPE_COLLECTION
} DWRITE_FONT_FILE_TYPE;

typedef enum {
  DWRITE_FONT_FACE_TYPE_CFF = 0,
  DWRITE_FONT_FACE_TYPE_TRUETYPE = 1,
  DWRITE_FONT_FACE_TYPE_OPENTYPE_COLLECTION = 2,
  DWRITE_FONT_FACE_TYPE_TYPE1 = 3,
  DWRITE_FONT_FACE_TYPE_VECTOR = 4,
  DWRITE_FONT_FACE_TYPE_BITMAP = 5,
  DWRITE_FONT_FACE_TYPE_UNKNOWN = 6,
  DWRITE_FONT_FACE_TYPE_RAW_CFF = 7,
  DWRITE_FONT_FACE_TYPE_TRUETYPE_COLLECTION = DWRITE_FONT_FACE_TYPE_OPENTYPE_COLLECTION
} DWRITE_FONT_FACE_TYPE;

#define DWRITE_FONT_WEIGHT_EXTRA_LIGHT (200)
#define DWRITE_FONT_WEIGHT_ULTRA_LIGHT (200)
#define DWRITE_FONT_WEIGHT_SEMI_LIGHT (350)
#define DWRITE_FONT_WEIGHT_REGULAR (400)
#define DWRITE_FONT_WEIGHT_DEMI_BOLD (600)
#define DWRITE_FONT_WEIGHT_EXTRA_BOLD (800)
#define DWRITE_FONT_WEIGHT_ULTRA_BOLD (800)
#define DWRITE_FONT_WEIGHT_HEAVY (900)
#define DWRITE_FONT_WEIGHT_EXTRA_BLACK (950)
#define DWRITE_FONT_WEIGHT_ULTRA_BLACK (950)
#define DWRITE_FONT_STRETCH_ULTRA_CONDENSED (1)
#define DWRITE_FONT_STRETCH_EXTRA_CONDENSED (2)
#define DWRITE_FONT_STRETCH_SEMI_CONDENSED (4)
#define DWRITE_FONT_STRETCH_MEDIUM (5)
#define DWRITE_FONT_STRETCH_SEMI_EXPANDED (6)
#define DWRITE_FONT_STRETCH_EXTRA_EXPANDED (8)

typedef enum {
  DWRITE_INFORMATIONAL_STRING_NONE = 0,
  DWRITE_INFORMATIONAL_STRING_COPYRIGHT_NOTICE = 1,
  DWRITE_INFORMATIONAL_STRING_VERSION_STRINGS = 2,
  DWRITE_INFORMATIONAL_STRING_TRADEMARK = 3,
  DWRITE_INFORMATIONAL_STRING_MANUFACTURER = 4,
  DWRITE_INFORMATIONAL_STRING_DESIGNER = 5,
  DWRITE_INFORMATIONAL_STRING_DESIGNER_URL = 6,
  DWRITE_INFORMATIONAL_STRING_DESCRIPTION = 7,
  DWRITE_INFORMATIONAL_STRING_FONT_VENDOR_URL = 8,
  DWRITE_INFORMATIONAL_STRING_LICENSE_DESCRIPTION = 9,
  DWRITE_INFORMATIONAL_STRING_LICENSE_INFO_URL = 10,
  DWRITE_INFORMATIONAL_STRING_WIN32_FAMILY_NAMES = 11,
  DWRITE_INFORMATIONAL_STRING_WIN32_SUBFAMILY_NAMES = 12,
  DWRITE_INFORMATIONAL_STRING_TYPOGRAPHIC_FAMILY_NAMES = 13,
  DWRITE_INFORMATIONAL_STRING_TYPOGRAPHIC_SUBFAMILY_NAMES = 14,
  DWRITE_INFORMATIONAL_STRING_SAMPLE_TEXT = 15,
  DWRITE_INFORMATIONAL_STRING_FULL_NAME = 16,
  DWRITE_INFORMATIONAL_STRING_POSTSCRIPT_NAME = 17,
  DWRITE_INFORMATIONAL_STRING_POSTSCRIPT_CID_NAME = 18,
  DWRITE_INFORMATIONAL_STRING_WEIGHT_STRETCH_STYLE_FAMILY_NAME = 19,
  DWRITE_INFORMATIONAL_STRING_DESIGN_SCRIPT_LANGUAGE_TAG = 20,
  DWRITE_INFORMATIONAL_STRING_SUPPORTED_SCRIPT_LANGUAGE_TAG = 21,
  DWRITE_INFORMATIONAL_STRING_PREFERRED_FAMILY_NAMES =
      DWRITE_INFORMATIONAL_STRING_TYPOGRAPHIC_FAMILY_NAMES,
  DWRITE_INFORMATIONAL_STRING_PREFERRED_SUBFAMILY_NAMES =
      DWRITE_INFORMATIONAL_STRING_TYPOGRAPHIC_SUBFAMILY_NAMES,
  DWRITE_INFORMATIONAL_STRING_WWS_FAMILY_NAME =
      DWRITE_INFORMATIONAL_STRING_WEIGHT_STRETCH_STYLE_FAMILY_NAME
} DWRITE_INFORMATIONAL_STRING_ID;

typedef enum {
  DWRITE_FONT_SIMULATIONS_NONE = 0,
  DWRITE_FONT_SIMULATIONS_BOLD = 1,
  DWRITE_FONT_SIMULATIONS_OBLIQUE = 2
} DWRITE_FONT_SIMULATIONS;

#define DWRITE_RENDERING_MODE_CLEARTYPE_GDI_CLASSIC (DWRITE_RENDERING_MODE_GDI_CLASSIC)
#define DWRITE_RENDERING_MODE_CLEARTYPE_GDI_NATURAL (DWRITE_RENDERING_MODE_GDI_NATURAL)
#define DWRITE_RENDERING_MODE_CLEARTYPE_NATURAL (DWRITE_RENDERING_MODE_NATURAL)
#define DWRITE_RENDERING_MODE_CLEARTYPE_NATURAL_SYMMETRIC                              \
  (DWRITE_RENDERING_MODE_NATURAL_SYMMETRIC)
#define DWRITE_WORD_WRAPPING_EMERGENCY_BREAK (2)
#define DWRITE_WORD_WRAPPING_WHOLE_WORD (3)
#define DWRITE_WORD_WRAPPING_CHARACTER (4)
#define DWRITE_READING_DIRECTION_TOP_TO_BOTTOM (2)
#define DWRITE_READING_DIRECTION_BOTTOM_TO_TOP (3)
#define DWRITE_FLOW_DIRECTION_BOTTOM_TO_TOP (1)
#define DWRITE_FLOW_DIRECTION_LEFT_TO_RIGHT (2)
#define DWRITE_FLOW_DIRECTION_RIGHT_TO_LEFT (3)

typedef enum {
  DWRITE_TRIMMING_GRANULARITY_NONE = 0,
  DWRITE_TRIMMING_GRANULARITY_CHARACTER = 1,
  DWRITE_TRIMMING_GRANULARITY_WORD = 2
} DWRITE_TRIMMING_GRANULARITY;

typedef enum {
  DWRITE_BREAK_CONDITION_NEUTRAL = 0,
  DWRITE_BREAK_CONDITION_CAN_BREAK = 1,
  DWRITE_BREAK_CONDITION_MAY_NOT_BREAK = 2,
  DWRITE_BREAK_CONDITION_MUST_BREAK = 3
} DWRITE_BREAK_CONDITION;

#define DWRITE_LINE_SPACING_METHOD_PROPORTIONAL (2)

typedef enum {
  DWRITE_FONT_FEATURE_TAG_ALTERNATIVE_FRACTIONS =
      DWRITE_MAKE_OPENTYPE_TAG('a', 'f', 'r', 'c'),
  DWRITE_FONT_FEATURE_TAG_PETITE_CAPITALS_FROM_CAPITALS =
      DWRITE_MAKE_OPENTYPE_TAG('c', '2', 'p', 'c'),
  DWRITE_FONT_FEATURE_TAG_SMALL_CAPITALS_FROM_CAPITALS =
      DWRITE_MAKE_OPENTYPE_TAG('c', '2', 's', 'c'),
  DWRITE_FONT_FEATURE_TAG_CONTEXTUAL_ALTERNATES =
      DWRITE_MAKE_OPENTYPE_TAG('c', 'a', 'l', 't'),
  DWRITE_FONT_FEATURE_TAG_CASE_SENSITIVE_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('c', 'a', 's', 'e'),
  DWRITE_FONT_FEATURE_TAG_GLYPH_COMPOSITION_DECOMPOSITION =
      DWRITE_MAKE_OPENTYPE_TAG('c', 'c', 'm', 'p'),
  DWRITE_FONT_FEATURE_TAG_CONTEXTUAL_LIGATURES =
      DWRITE_MAKE_OPENTYPE_TAG('c', 'l', 'i', 'g'),
  DWRITE_FONT_FEATURE_TAG_CAPITAL_SPACING =
      DWRITE_MAKE_OPENTYPE_TAG('c', 'p', 's', 'p'),
  DWRITE_FONT_FEATURE_TAG_CONTEXTUAL_SWASH =
      DWRITE_MAKE_OPENTYPE_TAG('c', 's', 'w', 'h'),
  DWRITE_FONT_FEATURE_TAG_CURSIVE_POSITIONING =
      DWRITE_MAKE_OPENTYPE_TAG('c', 'u', 'r', 's'),
  DWRITE_FONT_FEATURE_TAG_DEFAULT = DWRITE_MAKE_OPENTYPE_TAG('d', 'f', 'l', 't'),
  DWRITE_FONT_FEATURE_TAG_DISCRETIONARY_LIGATURES =
      DWRITE_MAKE_OPENTYPE_TAG('d', 'l', 'i', 'g'),
  DWRITE_FONT_FEATURE_TAG_EXPERT_FORMS = DWRITE_MAKE_OPENTYPE_TAG('e', 'x', 'p', 't'),
  DWRITE_FONT_FEATURE_TAG_FRACTIONS = DWRITE_MAKE_OPENTYPE_TAG('f', 'r', 'a', 'c'),
  DWRITE_FONT_FEATURE_TAG_FULL_WIDTH = DWRITE_MAKE_OPENTYPE_TAG('f', 'w', 'i', 'd'),
  DWRITE_FONT_FEATURE_TAG_HALF_FORMS = DWRITE_MAKE_OPENTYPE_TAG('h', 'a', 'l', 'f'),
  DWRITE_FONT_FEATURE_TAG_HALANT_FORMS = DWRITE_MAKE_OPENTYPE_TAG('h', 'a', 'l', 'n'),
  DWRITE_FONT_FEATURE_TAG_ALTERNATE_HALF_WIDTH =
      DWRITE_MAKE_OPENTYPE_TAG('h', 'a', 'l', 't'),
  DWRITE_FONT_FEATURE_TAG_HISTORICAL_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('h', 'i', 's', 't'),
  DWRITE_FONT_FEATURE_TAG_HORIZONTAL_KANA_ALTERNATES =
      DWRITE_MAKE_OPENTYPE_TAG('h', 'k', 'n', 'a'),
  DWRITE_FONT_FEATURE_TAG_HISTORICAL_LIGATURES =
      DWRITE_MAKE_OPENTYPE_TAG('h', 'l', 'i', 'g'),
  DWRITE_FONT_FEATURE_TAG_HALF_WIDTH = DWRITE_MAKE_OPENTYPE_TAG('h', 'w', 'i', 'd'),
  DWRITE_FONT_FEATURE_TAG_HOJO_KANJI_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('h', 'o', 'j', 'o'),
  DWRITE_FONT_FEATURE_TAG_JIS04_FORMS = DWRITE_MAKE_OPENTYPE_TAG('j', 'p', '0', '4'),
  DWRITE_FONT_FEATURE_TAG_JIS78_FORMS = DWRITE_MAKE_OPENTYPE_TAG('j', 'p', '7', '8'),
  DWRITE_FONT_FEATURE_TAG_JIS83_FORMS = DWRITE_MAKE_OPENTYPE_TAG('j', 'p', '8', '3'),
  DWRITE_FONT_FEATURE_TAG_JIS90_FORMS = DWRITE_MAKE_OPENTYPE_TAG('j', 'p', '9', '0'),
  DWRITE_FONT_FEATURE_TAG_KERNING = DWRITE_MAKE_OPENTYPE_TAG('k', 'e', 'r', 'n'),
  DWRITE_FONT_FEATURE_TAG_STANDARD_LIGATURES =
      DWRITE_MAKE_OPENTYPE_TAG('l', 'i', 'g', 'a'),
  DWRITE_FONT_FEATURE_TAG_LINING_FIGURES = DWRITE_MAKE_OPENTYPE_TAG('l', 'n', 'u', 'm'),
  DWRITE_FONT_FEATURE_TAG_LOCALIZED_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('l', 'o', 'c', 'l'),
  DWRITE_FONT_FEATURE_TAG_MARK_POSITIONING =
      DWRITE_MAKE_OPENTYPE_TAG('m', 'a', 'r', 'k'),
  DWRITE_FONT_FEATURE_TAG_MATHEMATICAL_GREEK =
      DWRITE_MAKE_OPENTYPE_TAG('m', 'g', 'r', 'k'),
  DWRITE_FONT_FEATURE_TAG_MARK_TO_MARK_POSITIONING =
      DWRITE_MAKE_OPENTYPE_TAG('m', 'k', 'm', 'k'),
  DWRITE_FONT_FEATURE_TAG_ALTERNATE_ANNOTATION_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('n', 'a', 'l', 't'),
  DWRITE_FONT_FEATURE_TAG_NLC_KANJI_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('n', 'l', 'c', 'k'),
  DWRITE_FONT_FEATURE_TAG_OLD_STYLE_FIGURES =
      DWRITE_MAKE_OPENTYPE_TAG('o', 'n', 'u', 'm'),
  DWRITE_FONT_FEATURE_TAG_ORDINALS = DWRITE_MAKE_OPENTYPE_TAG('o', 'r', 'd', 'n'),
  DWRITE_FONT_FEATURE_TAG_PROPORTIONAL_ALTERNATE_WIDTH =
      DWRITE_MAKE_OPENTYPE_TAG('p', 'a', 'l', 't'),
  DWRITE_FONT_FEATURE_TAG_PETITE_CAPITALS =
      DWRITE_MAKE_OPENTYPE_TAG('p', 'c', 'a', 'p'),
  DWRITE_FONT_FEATURE_TAG_PROPORTIONAL_FIGURES =
      DWRITE_MAKE_OPENTYPE_TAG('p', 'n', 'u', 'm'),
  DWRITE_FONT_FEATURE_TAG_PROPORTIONAL_WIDTHS =
      DWRITE_MAKE_OPENTYPE_TAG('p', 'w', 'i', 'd'),
  DWRITE_FONT_FEATURE_TAG_QUARTER_WIDTHS = DWRITE_MAKE_OPENTYPE_TAG('q', 'w', 'i', 'd'),
  DWRITE_FONT_FEATURE_TAG_REQUIRED_LIGATURES =
      DWRITE_MAKE_OPENTYPE_TAG('r', 'l', 'i', 'g'),
  DWRITE_FONT_FEATURE_TAG_RUBY_NOTATION_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('r', 'u', 'b', 'y'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_ALTERNATES =
      DWRITE_MAKE_OPENTYPE_TAG('s', 'a', 'l', 't'),
  DWRITE_FONT_FEATURE_TAG_SCIENTIFIC_INFERIORS =
      DWRITE_MAKE_OPENTYPE_TAG('s', 'i', 'n', 'f'),
  DWRITE_FONT_FEATURE_TAG_SMALL_CAPITALS = DWRITE_MAKE_OPENTYPE_TAG('s', 'm', 'c', 'p'),
  DWRITE_FONT_FEATURE_TAG_SIMPLIFIED_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('s', 'm', 'p', 'l'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_1 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '1'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_2 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '2'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_3 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '3'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_4 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '4'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_5 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '5'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_6 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '6'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_7 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '7'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_8 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '8'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_9 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '0', '9'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_10 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '0'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_11 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '1'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_12 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '2'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_13 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '3'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_14 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '4'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_15 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '5'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_16 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '6'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_17 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '7'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_18 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '8'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_19 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '1', '9'),
  DWRITE_FONT_FEATURE_TAG_STYLISTIC_SET_20 =
      DWRITE_MAKE_OPENTYPE_TAG('s', 's', '2', '0'),
  DWRITE_FONT_FEATURE_TAG_SUBSCRIPT = DWRITE_MAKE_OPENTYPE_TAG('s', 'u', 'b', 's'),
  DWRITE_FONT_FEATURE_TAG_SUPERSCRIPT = DWRITE_MAKE_OPENTYPE_TAG('s', 'u', 'p', 's'),
  DWRITE_FONT_FEATURE_TAG_SWASH = DWRITE_MAKE_OPENTYPE_TAG('s', 'w', 's', 'h'),
  DWRITE_FONT_FEATURE_TAG_TITLING = DWRITE_MAKE_OPENTYPE_TAG('t', 'i', 't', 'l'),
  DWRITE_FONT_FEATURE_TAG_TRADITIONAL_NAME_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('t', 'n', 'a', 'm'),
  DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES =
      DWRITE_MAKE_OPENTYPE_TAG('t', 'n', 'u', 'm'),
  DWRITE_FONT_FEATURE_TAG_TRADITIONAL_FORMS =
      DWRITE_MAKE_OPENTYPE_TAG('t', 'r', 'a', 'd'),
  DWRITE_FONT_FEATURE_TAG_THIRD_WIDTHS = DWRITE_MAKE_OPENTYPE_TAG('t', 'w', 'i', 'd'),
  DWRITE_FONT_FEATURE_TAG_UNICASE = DWRITE_MAKE_OPENTYPE_TAG('u', 'n', 'i', 'c'),
  DWRITE_FONT_FEATURE_TAG_VERTICAL_WRITING =
      DWRITE_MAKE_OPENTYPE_TAG('v', 'e', 'r', 't'),
  DWRITE_FONT_FEATURE_TAG_VERTICAL_ALTERNATES_AND_ROTATION =
      DWRITE_MAKE_OPENTYPE_TAG('v', 'r', 't', '2'),
  DWRITE_FONT_FEATURE_TAG_SLASHED_ZERO = DWRITE_MAKE_OPENTYPE_TAG('z', 'e', 'r', 'o')
} DWRITE_FONT_FEATURE_TAG;

typedef enum {
  DWRITE_SCRIPT_SHAPES_DEFAULT = 0,
  DWRITE_SCRIPT_SHAPES_NO_VISUAL = 1
} DWRITE_SCRIPT_SHAPES;

typedef enum {
  DWRITE_NUMBER_SUBSTITUTION_METHOD_FROM_CULTURE = 0,
  DWRITE_NUMBER_SUBSTITUTION_METHOD_CONTEXTUAL = 1,
  DWRITE_NUMBER_SUBSTITUTION_METHOD_NONE = 2,
  DWRITE_NUMBER_SUBSTITUTION_METHOD_NATIONAL = 3,
  DWRITE_NUMBER_SUBSTITUTION_METHOD_TRADITIONAL = 4
} DWRITE_NUMBER_SUBSTITUTION_METHOD;

typedef enum {
  DWRITE_TEXTURE_ALIASED_1x1 = 0,
  DWRITE_TEXTURE_CLEARTYPE_3x1 = 1
} DWRITE_TEXTURE_TYPE;

typedef uint16_t UINT16;
typedef int16_t INT16;
typedef uint8_t UINT8;

typedef enum {
  DWRITE_MEASURING_MODE_NATURAL,
  DWRITE_MEASURING_MODE_GDI_CLASSIC,
  DWRITE_MEASURING_MODE_GDI_NATURAL
} DWRITE_MEASURING_MODE;

typedef struct {
  UINT16 designUnitsPerEm, ascent, descent;
  INT16 lineGap;
  UINT16 capHeight, xHeight;
  INT16 underlinePosition;
  UINT16 underlineThickness;
  INT16 strikethroughPosition;
  UINT16 strikethroughThickness;
} DWRITE_FONT_METRICS;

typedef struct {
  INT32 leftSideBearing;
  UINT32 advanceWidth;
  INT32 rightSideBearing, topSideBearing;
  UINT32 advanceHeight;
  INT32 bottomSideBearing, verticalOriginY;
} DWRITE_GLYPH_METRICS;

typedef struct {
  FLOAT advanceOffset, ascenderOffset;
} DWRITE_GLYPH_OFFSET;

typedef struct {
  FLOAT m11, m12, m21, m22, dx, dy;
} DWRITE_MATRIX;

typedef struct {
  DWRITE_TRIMMING_GRANULARITY granularity;
  UINT32 delimiter, delimiterCount;
} DWRITE_TRIMMING;

typedef struct {
  IDWriteFontFace *fontFace;
  FLOAT fontEmSize;
  UINT32 glyphCount;
  const UINT16 *glyphIndices;
  const FLOAT *glyphAdvances;
  const DWRITE_GLYPH_OFFSET *glyphOffsets;
  BOOL isSideways;
  UINT32 bidiLevel;
} DWRITE_GLYPH_RUN;

typedef struct {
  const WCHAR *localeName, *string;
  UINT32 stringLength;
  const UINT16 *clusterMap;
  UINT32 textPosition;
} DWRITE_GLYPH_RUN_DESCRIPTION;

typedef struct {
  FLOAT width, thickness, offset, runHeight;
  DWRITE_READING_DIRECTION readingDirection;
  DWRITE_FLOW_DIRECTION flowDirection;
  const WCHAR *localeName;
  DWRITE_MEASURING_MODE measuringMode;
} DWRITE_UNDERLINE;

typedef struct {
  FLOAT width, thickness, offset;
  DWRITE_READING_DIRECTION readingDirection;
  DWRITE_FLOW_DIRECTION flowDirection;
  const WCHAR *localeName;
  DWRITE_MEASURING_MODE measuringMode;
} DWRITE_STRIKETHROUGH;

typedef struct {
  FLOAT width, height, baseline;
  BOOL supportsSideways;
} DWRITE_INLINE_OBJECT_METRICS;

typedef struct {
  FLOAT left, top, right, bottom;
} DWRITE_OVERHANG_METRICS;

typedef struct {
  DWRITE_FONT_FEATURE_TAG nameTag;
  UINT32 parameter;
} DWRITE_FONT_FEATURE;

typedef struct {
  UINT32 startPosition, length;
} DWRITE_TEXT_RANGE;

typedef struct {
  UINT32 length, trailingWhitespaceLength, newlineLength;
  FLOAT height, baseline;
  BOOL isTrimmed;
} DWRITE_LINE_METRICS;

typedef struct {
  FLOAT left, top, width, widthIncludingTrailingWhitespace, height, layoutWidth,
      layoutHeight;
  UINT32 maxBidiReorderingDepth, lineCount;
} DWRITE_TEXT_METRICS;

typedef struct {
  FLOAT width;
  UINT16 length;
  UINT16 canWrapLineAfter : 1, isWhitespace : 1, isNewline : 1, isSoftHyphen : 1,
      isRightToLeft : 1, padding : 11;
} DWRITE_CLUSTER_METRICS;

typedef struct {
  UINT32 textPosition, length;
  FLOAT left, top, width, height;
  UINT32 bidiLevel;
  BOOL isText, isTrimmed;
} DWRITE_HIT_TEST_METRICS;

typedef struct {
  UINT16 script;
  DWRITE_SCRIPT_SHAPES shapes;
} DWRITE_SCRIPT_ANALYSIS;

typedef struct {
  UINT8 breakConditionBefore : 2, breakConditionAfter : 2, isWhitespace : 1,
      isSoftHyphen : 1, padding : 2;
} DWRITE_LINE_BREAKPOINT;

typedef struct {
  DWRITE_FONT_FEATURE *features;
  UINT32 featureCount;
} DWRITE_TYPOGRAPHIC_FEATURES;

typedef struct {
  UINT16 isShapedAlone : 1, reserved1 : 1, canBreakShapingAfter : 1, reserved : 13;
} DWRITE_SHAPING_TEXT_PROPERTIES;

typedef struct {
  UINT16 justification : 4, isClusterStart : 1, isDiacritic : 1, isZeroWidthSpace : 1,
      reserved : 9;
} DWRITE_SHAPING_GLYPH_PROPERTIES;

#endif
