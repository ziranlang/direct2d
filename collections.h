/* Application-provided font loaders and collections. A collection owns its
 * faces. Family, match and font views hold a strong reference to it. */
#ifndef ZIRAN_DWRITE_COLLECTIONS_H
#define ZIRAN_DWRITE_COLLECTIONS_H

typedef struct IDWriteFontCollectionLoaderVtbl {
  DW_UNKNOWN(IDWriteFontCollectionLoader)
  HRESULT (*CreateEnumeratorFromKey)(IDWriteFontCollectionLoader *, IDWriteFactory *,
                                     const void *, UINT32,
                                     IDWriteFontFileEnumerator **);
} IDWriteFontCollectionLoaderVtbl;

#define IDWriteFontCollectionLoader_QueryInterface(self, a, b)                         \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontCollectionLoader_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontCollectionLoader_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontCollectionLoader_CreateEnumeratorFromKey(self, a, b, c, d)          \
  (self)->lpVtbl->CreateEnumeratorFromKey(self, a, b, c, d)

typedef struct IDWriteFontFileEnumeratorVtbl {
  DW_UNKNOWN(IDWriteFontFileEnumerator)
  HRESULT (*MoveNext)(IDWriteFontFileEnumerator *, BOOL *);
  HRESULT (*GetCurrentFontFile)(IDWriteFontFileEnumerator *, IDWriteFontFile **);
} IDWriteFontFileEnumeratorVtbl;

#define IDWriteFontFileEnumerator_QueryInterface(self, a, b)                           \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontFileEnumerator_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontFileEnumerator_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontFileEnumerator_MoveNext(self, a) (self)->lpVtbl->MoveNext(self, a)
#define IDWriteFontFileEnumerator_GetCurrentFontFile(self, a)                          \
  (self)->lpVtbl->GetCurrentFontFile(self, a)

typedef struct IDWriteLocalizedStringsVtbl {
  DW_UNKNOWN(IDWriteLocalizedStrings)
  UINT32 (*GetCount)(IDWriteLocalizedStrings *);
  HRESULT (*FindLocaleName)(IDWriteLocalizedStrings *, const WCHAR *, UINT32 *, BOOL *);
  HRESULT (*GetLocaleNameLength)(IDWriteLocalizedStrings *, UINT32, UINT32 *);
  HRESULT (*GetLocaleName)(IDWriteLocalizedStrings *, UINT32, WCHAR *, UINT32);
  HRESULT (*GetStringLength)(IDWriteLocalizedStrings *, UINT32, UINT32 *);
  HRESULT (*GetString)(IDWriteLocalizedStrings *, UINT32, WCHAR *, UINT32);
} IDWriteLocalizedStringsVtbl;

#define IDWriteLocalizedStrings_QueryInterface(self, a, b)                             \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteLocalizedStrings_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteLocalizedStrings_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteLocalizedStrings_GetCount(self) (self)->lpVtbl->GetCount(self)
#define IDWriteLocalizedStrings_FindLocaleName(self, a, b, c)                          \
  (self)->lpVtbl->FindLocaleName(self, a, b, c)
#define IDWriteLocalizedStrings_GetLocaleNameLength(self, a, b)                        \
  (self)->lpVtbl->GetLocaleNameLength(self, a, b)
#define IDWriteLocalizedStrings_GetLocaleName(self, a, b, c)                           \
  (self)->lpVtbl->GetLocaleName(self, a, b, c)
#define IDWriteLocalizedStrings_GetStringLength(self, a, b)                            \
  (self)->lpVtbl->GetStringLength(self, a, b)
#define IDWriteLocalizedStrings_GetString(self, a, b, c)                               \
  (self)->lpVtbl->GetString(self, a, b, c)

typedef struct IDWriteFontCollectionVtbl {
  DW_UNKNOWN(IDWriteFontCollection)
  UINT32 (*GetFontFamilyCount)(IDWriteFontCollection *);
  HRESULT (*GetFontFamily)(IDWriteFontCollection *, UINT32, IDWriteFontFamily **);
  HRESULT (*FindFamilyName)(IDWriteFontCollection *, const WCHAR *, UINT32 *, BOOL *);
  HRESULT (*GetFontFromFontFace)(IDWriteFontCollection *, IDWriteFontFace *,
                                 IDWriteFont **);
} IDWriteFontCollectionVtbl;

#define IDWriteFontCollection_QueryInterface(self, a, b)                               \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontCollection_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontCollection_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontCollection_GetFontFamilyCount(self)                                 \
  (self)->lpVtbl->GetFontFamilyCount(self)
#define IDWriteFontCollection_GetFontFamily(self, a, b)                                \
  (self)->lpVtbl->GetFontFamily(self, a, b)
#define IDWriteFontCollection_FindFamilyName(self, a, b, c)                            \
  (self)->lpVtbl->FindFamilyName(self, a, b, c)
#define IDWriteFontCollection_GetFontFromFontFace(self, a, b)                          \
  (self)->lpVtbl->GetFontFromFontFace(self, a, b)

typedef struct IDWriteFontListVtbl {
  DW_UNKNOWN(IDWriteFontList)
  HRESULT (*GetFontCollection)(IDWriteFontList *, IDWriteFontCollection **);
  UINT32 (*GetFontCount)(IDWriteFontList *);
  HRESULT (*GetFont)(IDWriteFontList *, UINT32, IDWriteFont **);
} IDWriteFontListVtbl;

#define IDWriteFontList_QueryInterface(self, a, b)                                     \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontList_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontList_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontList_GetFontCollection(self, a)                                     \
  (self)->lpVtbl->GetFontCollection(self, a)
#define IDWriteFontList_GetFontCount(self) (self)->lpVtbl->GetFontCount(self)
#define IDWriteFontList_GetFont(self, a, b) (self)->lpVtbl->GetFont(self, a, b)

typedef struct IDWriteFontFamilyVtbl {
  DW_UNKNOWN(IDWriteFontFamily)
  HRESULT (*GetFontCollection)(IDWriteFontFamily *, IDWriteFontCollection **);
  UINT32 (*GetFontCount)(IDWriteFontFamily *);
  HRESULT (*GetFont)(IDWriteFontFamily *, UINT32, IDWriteFont **);
  HRESULT (*GetFamilyNames)(IDWriteFontFamily *, IDWriteLocalizedStrings **);
  HRESULT (*GetFirstMatchingFont)(IDWriteFontFamily *, DWRITE_FONT_WEIGHT,
                                  DWRITE_FONT_STRETCH, DWRITE_FONT_STYLE,
                                  IDWriteFont **);
  HRESULT (*GetMatchingFonts)(IDWriteFontFamily *, DWRITE_FONT_WEIGHT,
                              DWRITE_FONT_STRETCH, DWRITE_FONT_STYLE,
                              IDWriteFontList **);
} IDWriteFontFamilyVtbl;

#define IDWriteFontFamily_QueryInterface(self, a, b)                                   \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontFamily_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontFamily_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontFamily_GetFontCollection(self, a)                                   \
  (self)->lpVtbl->GetFontCollection(self, a)
#define IDWriteFontFamily_GetFontCount(self) (self)->lpVtbl->GetFontCount(self)
#define IDWriteFontFamily_GetFont(self, a, b) (self)->lpVtbl->GetFont(self, a, b)
#define IDWriteFontFamily_GetFamilyNames(self, a)                                      \
  (self)->lpVtbl->GetFamilyNames(self, a)
#define IDWriteFontFamily_GetFirstMatchingFont(self, a, b, c, d)                       \
  (self)->lpVtbl->GetFirstMatchingFont(self, a, b, c, d)
#define IDWriteFontFamily_GetMatchingFonts(self, a, b, c, d)                           \
  (self)->lpVtbl->GetMatchingFonts(self, a, b, c, d)

typedef struct IDWriteFontVtbl {
  DW_UNKNOWN(IDWriteFont)
  HRESULT (*GetFontFamily)(IDWriteFont *, IDWriteFontFamily **);
  DWRITE_FONT_WEIGHT (*GetWeight)(IDWriteFont *);
  DWRITE_FONT_STRETCH (*GetStretch)(IDWriteFont *);
  DWRITE_FONT_STYLE (*GetStyle)(IDWriteFont *);
  BOOL (*IsSymbolFont)(IDWriteFont *);
  HRESULT (*GetFaceNames)(IDWriteFont *, IDWriteLocalizedStrings **);
  HRESULT (*GetInformationalStrings)(IDWriteFont *, DWRITE_INFORMATIONAL_STRING_ID,
                                     IDWriteLocalizedStrings **, BOOL *);
  DWRITE_FONT_SIMULATIONS (*GetSimulations)(IDWriteFont *);
  void (*GetMetrics)(IDWriteFont *, DWRITE_FONT_METRICS *);
  HRESULT (*HasCharacter)(IDWriteFont *, UINT32, BOOL *);
  HRESULT (*CreateFontFace)(IDWriteFont *, IDWriteFontFace **);
} IDWriteFontVtbl;

#define IDWriteFont_QueryInterface(self, a, b)                                         \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFont_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFont_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFont_GetFontFamily(self, a) (self)->lpVtbl->GetFontFamily(self, a)
#define IDWriteFont_GetWeight(self) (self)->lpVtbl->GetWeight(self)
#define IDWriteFont_GetStretch(self) (self)->lpVtbl->GetStretch(self)
#define IDWriteFont_GetStyle(self) (self)->lpVtbl->GetStyle(self)
#define IDWriteFont_IsSymbolFont(self) (self)->lpVtbl->IsSymbolFont(self)
#define IDWriteFont_GetFaceNames(self, a) (self)->lpVtbl->GetFaceNames(self, a)
#define IDWriteFont_GetInformationalStrings(self, a, b, c)                             \
  (self)->lpVtbl->GetInformationalStrings(self, a, b, c)
#define IDWriteFont_GetSimulations(self) (self)->lpVtbl->GetSimulations(self)
#define IDWriteFont_GetMetrics(self, a) (self)->lpVtbl->GetMetrics(self, a)
#define IDWriteFont_HasCharacter(self, a, b) (self)->lpVtbl->HasCharacter(self, a, b)
#define IDWriteFont_CreateFontFace(self, a) (self)->lpVtbl->CreateFontFace(self, a)

typedef struct DwRegistration {
  struct DwRegistration *next;
  IUnknown *loader;
} DwRegistration;

typedef struct {
  D2dObject base;
  DwRegistration *files, *collections;
} DwFactory;

D2D_API void dw_free_registry(DwRegistration *r) {
  while (r) {
    DwRegistration *next = r->next;
    IUnknown_Release(r->loader);
    free(r);
    r = next;
  }
}

D2D_API void dw_factory_destroy(void *self) {
  DwFactory *f = (DwFactory *)self;
  dw_free_registry(f->files);
  dw_free_registry(f->collections);
}

D2D_API DwRegistration **dw_lookup(DwRegistration **head, IUnknown *l) {
  while (*head && (*head)->loader != l) {
    head = &(*head)->next;
  }
  return head;
}

D2D_API HRESULT dw_register(DwRegistration **head, IUnknown *l, BOOL add) {
  if (!l) {
    return E_INVALIDARG;
  }
  DwRegistration **slot = dw_lookup(head, l);
  DwRegistration *r = *slot;
  if (add) {
    if (r) {
      return DWRITE_E_ALREADYREGISTERED;
    }
    r = (DwRegistration *)calloc(1, sizeof *r);
    if (!r) {
      return E_OUTOFMEMORY;
    }
    r->loader = l;
    IUnknown_AddRef(l);
    *slot = r;
  } else {
    if (!r) {
      return E_INVALIDARG;
    }
    *slot = r->next;
    IUnknown_Release(l);
    free(r);
  }
  return S_OK;
}

D2D_API HRESULT dw_register_file(IDWriteFactory *f, IDWriteFontFileLoader *l) {
  return dw_register(&((DwFactory *)f)->files, (IUnknown *)l, TRUE);
}

D2D_API HRESULT dw_unregister_file(IDWriteFactory *f, IDWriteFontFileLoader *l) {
  return dw_register(&((DwFactory *)f)->files, (IUnknown *)l, FALSE);
}

D2D_API HRESULT dw_register_collection(IDWriteFactory *f,
                                       IDWriteFontCollectionLoader *l) {
  return dw_register(&((DwFactory *)f)->collections, (IUnknown *)l, TRUE);
}

D2D_API HRESULT dw_unregister_collection(IDWriteFactory *f,
                                         IDWriteFontCollectionLoader *l) {
  return dw_register(&((DwFactory *)f)->collections, (IUnknown *)l, FALSE);
}

D2D_API HRESULT dw_custom_file(IDWriteFactory *f, const void *key, UINT32 n,
                               IDWriteFontFileLoader *l, IDWriteFontFile **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!*dw_lookup(&((DwFactory *)f)->files, (IUnknown *)l)) {
    return E_INVALIDARG;
  }
  return dw_file_reference(l, key, n, out);
}

typedef struct {
  WCHAR locale[16];
  WCHAR *value;
} DwName;

typedef struct {
  D2dObject base;
  UINT32 count;
  DwName *names;
} DwStrings;

D2D_API int dw_equal_name(const WCHAR *a, const WCHAR *b) {
  while (*a && *b) {
    UINT32 x = *a++, y = *b++;
    if (x >= 'A' && x <= 'Z') {
      x += 32;
    }
    if (y >= 'A' && y <= 'Z') {
      y += 32;
    }
    if (x != y) {
      return 0;
    }
  }
  return *a == *b;
}

D2D_API void dw_strings_destroy(void *self) {
  DwStrings *s = (DwStrings *)self;
  for (UINT32 i = 0; i < s->count; i++) {
    free(s->names[i].value);
  }
  free(s->names);
}

D2D_API UINT32 dw_strings_count(IDWriteLocalizedStrings *self) {
  return ((DwStrings *)self)->count;
}

D2D_API HRESULT dw_strings_find(IDWriteLocalizedStrings *self, const WCHAR *locale,
                                UINT32 *index, BOOL *found) {
  if (!locale || !index || !found) {
    return E_INVALIDARG;
  }
  DwStrings *s = (DwStrings *)self;
  *index = ~0u;
  *found = FALSE;
  for (UINT32 i = 0; i < s->count; i++) {
    if (dw_equal_name(s->names[i].locale, locale)) {
      *index = i;
      *found = TRUE;
      break;
    }
  }
  return S_OK;
}

D2D_API HRESULT dw_strings_locale_len(IDWriteLocalizedStrings *self, UINT32 i,
                                      UINT32 *out) {
  DwStrings *s = (DwStrings *)self;
  if (i >= s->count || !out) {
    return E_INVALIDARG;
  }
  *out = d2d_wide_length(s->names[i].locale);
  return S_OK;
}

D2D_API HRESULT dw_strings_locale(IDWriteLocalizedStrings *self, UINT32 i, WCHAR *out,
                                  UINT32 n) {
  DwStrings *s = (DwStrings *)self;
  if (i >= s->count) {
    return E_INVALIDARG;
  }
  return dw_copy_name(s->names[i].locale, out, n);
}

D2D_API HRESULT dw_strings_len(IDWriteLocalizedStrings *self, UINT32 i, UINT32 *out) {
  DwStrings *s = (DwStrings *)self;
  if (i >= s->count || !out) {
    return E_INVALIDARG;
  }
  *out = d2d_wide_length(s->names[i].value);
  return S_OK;
}

D2D_API HRESULT dw_strings_value(IDWriteLocalizedStrings *self, UINT32 i, WCHAR *out,
                                 UINT32 n) {
  DwStrings *s = (DwStrings *)self;
  if (i >= s->count) {
    return E_INVALIDARG;
  }
  return dw_copy_name(s->names[i].value, out, n);
}
DW_OBJECT(IDWriteLocalizedStrings, dw_localizedstrings)
static const IDWriteLocalizedStringsVtbl dw_localizedstrings_methods = {
    dw_localizedstrings_query,
    dw_localizedstrings_add_ref,
    dw_localizedstrings_release,
    dw_strings_count,
    dw_strings_find,
    dw_strings_locale_len,
    dw_strings_locale,
    dw_strings_len,
    dw_strings_value};

D2D_API const char *dw_language(unsigned id) {
  switch (id) {
  case 0:
    return "";
  case 0x409:
    return "en-us";
  case 0x809:
    return "en-gb";
  case 0x407:
    return "de-de";
  case 0x40c:
    return "fr-fr";
  case 0x410:
    return "it-it";
  case 0x40a:
  case 0xc0a:
    return "es-es";
  case 0x416:
    return "pt-br";
  case 0x411:
    return "ja-jp";
  case 0x804:
    return "zh-cn";
  case 0x404:
    return "zh-tw";
  case 0x412:
    return "ko-kr";
  case 0x419:
    return "ru-ru";
  default:
    return NULL;
  }
}

D2D_API HRESULT dw_names(DwFace *f, int which, IDWriteLocalizedStrings **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  ZrTtView table = zr_tt_table(f->font.data, "name");
  int count = zr_tt_u16(table, 2), base = zr_tt_u16(table, 4);
  if (count > (table.n - 6) / 12) {
    return DWRITE_E_FILEFORMAT;
  }
  DwStrings *s = (DwStrings *)d2d_object(sizeof *s, &dw_localizedstrings_methods,
                                         dw_localizedstrings_iids);
  if (!s) {
    return E_OUTOFMEMORY;
  }
  s->base.destroy = dw_strings_destroy;
  for (int i = 0; i < count; i++) {
    int at = 6 + 12 * i, platform = zr_tt_u16(table, at);
    if ((platform != 3 && platform != 0) || zr_tt_u16(table, at + 6) != which) {
      continue;
    }
    const char *locale = dw_language(zr_tt_u16(table, at + 4));
    if (!locale) {
      continue;
    }
    int len = zr_tt_u16(table, at + 8);
    ZrTtView raw = zr_tt_slice(table, base + zr_tt_u16(table, at + 10), len);
    if (!raw.p || !len || len % 2) {
      continue;
    }
    DwName item = {0};
    for (int j = 0; locale[j]; j++) {
      item.locale[j] = (WCHAR)locale[j];
    }
    UINT32 index;
    BOOL duplicate;
    dw_strings_find((IDWriteLocalizedStrings *)s, item.locale, &index, &duplicate);
    if (duplicate) {
      continue;
    }
    DwName *next = (DwName *)realloc(s->names, (s->count + 1) * sizeof *next);
    if (!next) {
      d2d_release(s);
      return E_OUTOFMEMORY;
    }
    s->names = next;
    item.value = (WCHAR *)calloc(1 + len / 2, sizeof(WCHAR));
    if (!item.value) {
      d2d_release(s);
      return E_OUTOFMEMORY;
    }
    for (int j = 0; j < len; j += 2) {
      item.value[j / 2] = zr_tt_u16(raw, j);
    }
    s->names[s->count++] = item;
  }
  if (!s->count) {
    d2d_release(s);
    return S_FALSE;
  }
  *out = (IDWriteLocalizedStrings *)s;
  return S_OK;
}

typedef struct {
  DwFace *face;
  UINT32 family;
  DWRITE_FONT_WEIGHT weight;
  DWRITE_FONT_STRETCH stretch;
  DWRITE_FONT_STYLE style;
  DWRITE_FONT_SIMULATIONS sims;
} DwVariant;

typedef struct {
  D2dObject base;
  DwStrings **names;
  UINT32 families, count;
  DwVariant *variants;
  BOOL system;
} DwCollection;

typedef struct {
  D2dObject base;
  DwCollection *owner;
  UINT32 family, count;
  UINT32 *indices;
} DwList;

typedef struct {
  D2dObject base;
  DwCollection *owner;
  DwVariant item;
} DwFont;

D2D_API HRESULT dw_collection_family(IDWriteFontCollection *, UINT32,
                                     IDWriteFontFamily **);

D2D_API HRESULT dw_font_family(IDWriteFont *self, IDWriteFontFamily **out) {
  DwFont *f = (DwFont *)self;
  return dw_collection_family((IDWriteFontCollection *)f->owner, f->item.family, out);
}

D2D_API DWRITE_FONT_WEIGHT dw_font_weight(IDWriteFont *self) {
  return ((DwFont *)self)->item.weight;
}

D2D_API DWRITE_FONT_STRETCH dw_font_stretch(IDWriteFont *self) {
  return ((DwFont *)self)->item.stretch;
}

D2D_API DWRITE_FONT_STYLE dw_font_style(IDWriteFont *self) {
  return ((DwFont *)self)->item.style;
}

D2D_API BOOL dw_font_symbol(IDWriteFont *self) {
  return ((DwFont *)self)->item.face->symbol;
}

D2D_API HRESULT dw_font_names(IDWriteFont *self, IDWriteLocalizedStrings **out) {
  return dw_names(((DwFont *)self)->item.face, 2, out);
}

D2D_API HRESULT dw_font_info(IDWriteFont *self, DWRITE_INFORMATIONAL_STRING_ID id,
                             IDWriteLocalizedStrings **out, BOOL *exists) {
  static const int ids[] = {-1, 0, 5, 7,  8,  9,  10, 11, 12, 13,
                            14, 1, 2, 16, 17, 19, 4,  6,  20, 21};
  if (!out || !exists) {
    return E_INVALIDARG;
  }
  *out = NULL;
  *exists = FALSE;
  if ((unsigned)id >= sizeof ids / sizeof ids[0] || !id) {
    return S_OK;
  }
  HRESULT hr = dw_names(((DwFont *)self)->item.face, ids[id], out);
  *exists = hr == S_OK;
  return FAILED(hr) ? hr : S_OK;
}

D2D_API DWRITE_FONT_SIMULATIONS dw_font_sims(IDWriteFont *self) {
  return ((DwFont *)self)->item.sims;
}

D2D_API void dw_font_metrics(IDWriteFont *self, DWRITE_FONT_METRICS *m) {
  *m = ((DwFont *)self)->item.face->metrics;
}

D2D_API HRESULT dw_font_has(IDWriteFont *self, UINT32 cp, BOOL *out) {
  if (!out) {
    return E_POINTER;
  }
  *out = cp <= 0x10ffff &&
         zr_tt_index(&((DwFont *)self)->item.face->font.face, (int)cp) != 0;
  return S_OK;
}

D2D_API HRESULT dw_font_face(IDWriteFont *self, IDWriteFontFace **out) {
  if (!out) {
    return E_POINTER;
  }
  DwVariant *v = &((DwFont *)self)->item;
  if (v->sims) {
    return dw_create_face(NULL, DWRITE_FONT_FACE_TYPE_TRUETYPE, 1, &v->face->file, 0,
                          v->sims, out);
  }
  *out = (IDWriteFontFace *)v->face;
  d2d_add_ref(*out);
  return S_OK;
}
DW_OBJECT(IDWriteFont, dw_font)
static const IDWriteFontVtbl dw_font_methods = {
    dw_font_query,   dw_font_add_ref, dw_font_release, dw_font_family, dw_font_weight,
    dw_font_stretch, dw_font_style,   dw_font_symbol,  dw_font_names,  dw_font_info,
    dw_font_sims,    dw_font_metrics, dw_font_has,     dw_font_face};

D2D_API void dw_font_destroy(void *self) {
  d2d_release(((DwFont *)self)->owner);
}

D2D_API HRESULT dw_make_font(DwCollection *c, UINT32 i, IDWriteFont **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (i >= c->count) {
    return E_INVALIDARG;
  }
  DwFont *f = (DwFont *)d2d_object(sizeof *f, &dw_font_methods, dw_font_iids);
  if (!f) {
    return E_OUTOFMEMORY;
  }
  f->base.destroy = dw_font_destroy;
  f->owner = c;
  d2d_add_ref(c);
  f->item = c->variants[i];
  *out = (IDWriteFont *)f;
  return S_OK;
}

D2D_API void dw_list_destroy(void *self) {
  DwList *l = (DwList *)self;
  d2d_release(l->owner);
  free(l->indices);
}

D2D_API HRESULT dw_list_owner(IDWriteFontList *self, IDWriteFontCollection **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = (IDWriteFontCollection *)((DwList *)self)->owner;
  d2d_add_ref(*out);
  return S_OK;
}

D2D_API UINT32 dw_list_count(IDWriteFontList *self) {
  return ((DwList *)self)->count;
}

D2D_API HRESULT dw_list_font(IDWriteFontList *self, UINT32 i, IDWriteFont **out) {
  DwList *l = (DwList *)self;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (i >= l->count) {
    return E_INVALIDARG;
  }
  return dw_make_font(l->owner, l->indices[i], out);
}
DW_OBJECT(IDWriteFontList, dw_fontlist)
static const IDWriteFontListVtbl dw_fontlist_methods = {
    dw_fontlist_query, dw_fontlist_add_ref, dw_fontlist_release,
    dw_list_owner,     dw_list_count,       dw_list_font};

D2D_API HRESULT dw_family_list_owner(IDWriteFontFamily *self,
                                     IDWriteFontCollection **out) {
  return dw_list_owner((IDWriteFontList *)self, out);
}

D2D_API UINT32 dw_family_list_count(IDWriteFontFamily *self) {
  return dw_list_count((IDWriteFontList *)self);
}

D2D_API HRESULT dw_family_list_font(IDWriteFontFamily *self, UINT32 i,
                                    IDWriteFont **out) {
  return dw_list_font((IDWriteFontList *)self, i, out);
}

D2D_API HRESULT dw_family_names(IDWriteFontFamily *self,
                                IDWriteLocalizedStrings **out) {
  if (!out) {
    return E_POINTER;
  }
  DwList *l = (DwList *)self;
  *out = (IDWriteLocalizedStrings *)l->owner->names[l->family];
  d2d_add_ref(*out);
  return S_OK;
}

D2D_API HRESULT dw_new_list(DwCollection *c, UINT32 family, const void *methods,
                            const IID *const *iids, DwList **out) {
  *out = NULL;
  if (family >= c->families) {
    return E_INVALIDARG;
  }
  DwList *l = (DwList *)d2d_object(sizeof *l, methods, iids);
  if (!l) {
    return E_OUTOFMEMORY;
  }
  l->owner = c;
  d2d_add_ref(c);
  l->base.destroy = dw_list_destroy;
  l->family = family;
  l->indices = (UINT32 *)malloc(c->count * sizeof(UINT32));
  if (!l->indices) {
    d2d_release(l);
    return E_OUTOFMEMORY;
  }
  *out = l;
  return S_OK;
}

D2D_API int dw_style_distance(DwVariant *v, int stretch, int style) {
  return abs((int)v->stretch - stretch) * 4 + abs((int)v->style - style);
}

D2D_API HRESULT dw_matching(IDWriteFontFamily *self, DWRITE_FONT_WEIGHT weight,
                            DWRITE_FONT_STRETCH stretch, DWRITE_FONT_STYLE style,
                            IDWriteFontList **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if ((unsigned)weight > 999 || (unsigned)stretch > 9 || (unsigned)style > 2) {
    return E_INVALIDARG;
  }
  DwList *l = (DwList *)self, *result = NULL;
  DwCollection *c = l->owner;
  HRESULT hr =
      dw_new_list(c, l->family, &dw_fontlist_methods, dw_fontlist_iids, &result);
  if (FAILED(hr)) {
    return hr;
  }
  int best = 100;
  for (UINT32 i = 0; i < l->count; i++) {
    UINT32 index = l->indices[i];
    DwVariant *v = c->variants + index;
    int dist = dw_style_distance(v, stretch, style);
    if (dist > best) {
      continue;
    }
    if (dist < best) {
      result->count = 0;
      best = dist;
    }
    UINT32 pos = result->count++;
    int delta = abs((int)v->weight - (int)weight);
    while (pos && abs((int)c->variants[result->indices[pos - 1]].weight - (int)weight) >
                      delta) {
      result->indices[pos] = result->indices[pos - 1];
      pos--;
    }
    result->indices[pos] = index;
  }
  *out = (IDWriteFontList *)result;
  return S_OK;
}

D2D_API HRESULT dw_match_first(IDWriteFontFamily *self, DWRITE_FONT_WEIGHT w,
                               DWRITE_FONT_STRETCH s, DWRITE_FONT_STYLE style,
                               IDWriteFont **out) {
  IDWriteFontList *l = NULL;
  HRESULT hr = dw_matching(self, w, s, style, &l);
  if (FAILED(hr)) {
    return hr;
  }
  hr = dw_list_font(l, 0, out);
  d2d_release(l);
  return hr;
}
DW_OBJECT(IDWriteFontFamily, dw_fontfamily)
static const IDWriteFontFamilyVtbl dw_fontfamily_methods = {
    dw_fontfamily_query,  dw_fontfamily_add_ref, dw_fontfamily_release,
    dw_family_list_owner, dw_family_list_count,  dw_family_list_font,
    dw_family_names,      dw_match_first,        dw_matching};

D2D_API UINT32 dw_family_count(IDWriteFontCollection *self) {
  return ((DwCollection *)self)->families;
}

D2D_API HRESULT dw_collection_family(IDWriteFontCollection *self, UINT32 i,
                                     IDWriteFontFamily **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  DwCollection *c = (DwCollection *)self;
  DwList *l = NULL;
  HRESULT hr = dw_new_list(c, i, &dw_fontfamily_methods, dw_fontfamily_iids, &l);
  if (FAILED(hr)) {
    return hr;
  }
  for (UINT32 j = 0; j < c->count; j++) {
    if (c->variants[j].family == i) {
      l->indices[l->count++] = j;
    }
  }
  *out = (IDWriteFontFamily *)l;
  return S_OK;
}

D2D_API HRESULT dw_find_family(IDWriteFontCollection *self, const WCHAR *name,
                               UINT32 *index, BOOL *found) {
  if (!name || !index || !found) {
    return E_INVALIDARG;
  }
  DwCollection *c = (DwCollection *)self;
  *index = ~0u;
  *found = FALSE;
  for (UINT32 i = 0; i < c->families; i++) {
    DwStrings *s = c->names[i];
    for (UINT32 j = 0; j < s->count; j++) {
      if (dw_equal_name(name, s->names[j].value)) {
        *found = TRUE;
        *index = i;
        return S_OK;
      }
    }
  }
  return S_OK;
}

D2D_API HRESULT dw_from_face(IDWriteFontCollection *self, IDWriteFontFace *face,
                             IDWriteFont **out) {
  if (!face || !out) {
    return E_INVALIDARG;
  }
  *out = NULL;
  DwCollection *c = (DwCollection *)self;
  DwFace *f = (DwFace *)face;
  for (UINT32 i = 0; i < c->count; i++) {
    if (c->variants[i].face->file == f->file && c->variants[i].sims == f->simulations) {
      return dw_make_font(c, i, out);
    }
  }
  return (HRESULT)0x88985002;
}
DW_OBJECT(IDWriteFontCollection, dw_fontcollection)
static const IDWriteFontCollectionVtbl dw_fontcollection_methods = {
    dw_fontcollection_query,
    dw_fontcollection_add_ref,
    dw_fontcollection_release,
    dw_family_count,
    dw_collection_family,
    dw_find_family,
    dw_from_face};

D2D_API void dw_collection_destroy(void *self) {
  DwCollection *c = (DwCollection *)self;
  for (UINT32 i = 0; i < c->families; i++) {
    d2d_release(c->names[i]);
  }
  for (UINT32 i = 0; i < c->count; i++) {
    d2d_release(c->variants[i].face);
  }
  free(c->names);
  free(c->variants);
}

D2D_API HRESULT dw_add_variant(DwCollection *c, DwVariant v) {
  if (c->count >= 0x1000000) {
    return E_OUTOFMEMORY;
  }
  DwVariant *items = (DwVariant *)realloc(c->variants, (c->count + 1) * sizeof *items);
  if (!items) {
    return E_OUTOFMEMORY;
  }
  c->variants = items;
  items[c->count++] = v;
  d2d_add_ref(v.face);
  return S_OK;
}

D2D_API HRESULT dw_add_face(DwCollection *c, DwFace *f) {
  IDWriteLocalizedStrings *names = NULL;
  HRESULT hr = dw_names(f, 1, &names);
  if (hr != S_OK) {
    return hr;
  }
  UINT32 family;
  BOOL found;
  dw_find_family((IDWriteFontCollection *)c, ((DwStrings *)names)->names[0].value,
                 &family, &found);
  if (!found) {
    DwStrings **more =
        (DwStrings **)realloc(c->names, (c->families + 1) * sizeof *more);
    if (!more) {
      d2d_release(names);
      return E_OUTOFMEMORY;
    }
    c->names = more;
    family = c->families++;
    c->names[family] = (DwStrings *)names;
  } else {
    d2d_release(names);
  }
  ZrTtView os = zr_tt_table(f->font.data, "OS/2");
  int w = zr_tt_u16(os, 4), s = zr_tt_u16(os, 6), flags = zr_tt_u16(os, 62);
  DwVariant v = {f,
                 family,
                 (DWRITE_FONT_WEIGHT)(w ? w : 400),
                 (DWRITE_FONT_STRETCH)(s ? s : 5),
                 flags & 1 ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL,
                 DWRITE_FONT_SIMULATIONS_NONE};
  return dw_add_variant(c, v);
}

/* Synthesize missing bold and oblique styles only after all physical faces
 * have been enumerated, so real variants take precedence. */
D2D_API HRESULT dw_variants(DwCollection *c) {
  for (int pass = 0; pass < 2; pass++) {
    UINT32 count = c->count;
    for (UINT32 i = 0; i < count; i++) {
      DwVariant v = c->variants[i];
      if (pass ? v.style != DWRITE_FONT_STYLE_NORMAL : v.weight >= 600) {
        continue;
      }
      BOOL found = FALSE;
      for (UINT32 j = 0; j < count; j++) {
        DwVariant *q = c->variants + j;
        if (q->family != v.family || q->stretch != v.stretch) {
          continue;
        }
        if (pass ? (q->weight == v.weight && q->style != DWRITE_FONT_STYLE_NORMAL)
                 : (q->style == v.style && q->weight >= 600)) {
          found = TRUE;
          break;
        }
      }
      if (found) {
        continue;
      }
      if (pass) {
        v.style = DWRITE_FONT_STYLE_OBLIQUE;
        v.sims |= DWRITE_FONT_SIMULATIONS_OBLIQUE;
      } else {
        v.weight = DWRITE_FONT_WEIGHT_BOLD;
        v.sims |= DWRITE_FONT_SIMULATIONS_BOLD;
      }
      HRESULT hr = dw_add_variant(c, v);
      if (FAILED(hr)) {
        return hr;
      }
    }
  }
  return S_OK;
}

D2D_API HRESULT dw_custom_collection(IDWriteFactory *f, IDWriteFontCollectionLoader *l,
                                     const void *key, UINT32 n,
                                     IDWriteFontCollection **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!*dw_lookup(&((DwFactory *)f)->collections, (IUnknown *)l)) {
    return E_INVALIDARG;
  }
  IDWriteFontFileEnumerator *it = NULL;
  HRESULT hr = IDWriteFontCollectionLoader_CreateEnumeratorFromKey(l, f, key, n, &it);
  if (FAILED(hr)) {
    return hr;
  }
  DwCollection *c = (DwCollection *)d2d_object(sizeof *c, &dw_fontcollection_methods,
                                               dw_fontcollection_iids);
  if (!c) {
    IDWriteFontFileEnumerator_Release(it);
    return E_OUTOFMEMORY;
  }
  c->base.destroy = dw_collection_destroy;
  for (;;) {
    BOOL has = FALSE;
    hr = IDWriteFontFileEnumerator_MoveNext(it, &has);
    if (FAILED(hr) || !has) {
      break;
    }
    IDWriteFontFile *file = NULL;
    hr = IDWriteFontFileEnumerator_GetCurrentFontFile(it, &file);
    if (FAILED(hr)) {
      break;
    }
    IDWriteFontFace *face = NULL;
    hr = dw_create_face(f, DWRITE_FONT_FACE_TYPE_TRUETYPE, 1, &file, 0,
                        DWRITE_FONT_SIMULATIONS_NONE, &face);
    IDWriteFontFile_Release(file);
    if (hr == DWRITE_E_FILEFORMAT) {
      continue;
    }
    if (FAILED(hr)) {
      break;
    }
    hr = dw_add_face(c, (DwFace *)face);
    d2d_release(face);
    if (FAILED(hr)) {
      break;
    }
  }
  IDWriteFontFileEnumerator_Release(it);
  if (SUCCEEDED(hr)) {
    hr = dw_variants(c);
  }
  if (FAILED(hr)) {
    d2d_release(c);
    return hr;
  }
  *out = (IDWriteFontCollection *)c;
  return S_OK;
}

/* A host installs the TrueType resources available to this image. Keep the
 * physical faces alive independently of each immutable collection snapshot. */
typedef struct DwInstalledFont {
  struct DwInstalledFont *next;
  WCHAR *path;
  IDWriteFontFace *face;
  UINT32 registrations;
} DwInstalledFont;

static DwInstalledFont *dw_installed;

D2D_API DwInstalledFont **dw_installed_slot(const WCHAR *path) {
  DwInstalledFont **slot = &dw_installed;
  while (*slot && !dw_equal_name((*slot)->path, path)) {
    slot = &(*slot)->next;
  }
  return slot;
}

D2D_API int AddFontResourceW(const WCHAR *path) {
  if (!path || !*path) {
    return 0;
  }
  DwInstalledFont **slot = dw_installed_slot(path);
  if (*slot) {
    if ((*slot)->registrations == 0xffffffffu) {
      return 0;
    }
    (*slot)->registrations++;
    return 1;
  }
  IDWriteFontFile *file = NULL;
  if (FAILED(dw_local_file(NULL, path, NULL, &file))) {
    return 0;
  }
  IDWriteFontFace *face = NULL;
  HRESULT hr = dw_create_face(NULL, DWRITE_FONT_FACE_TYPE_TRUETYPE, 1, &file, 0,
                              DWRITE_FONT_SIMULATIONS_NONE, &face);
  IDWriteFontFile_Release(file);
  if (FAILED(hr)) {
    return 0;
  }
  size_t bytes = (d2d_wide_length(path) + 1) * sizeof(WCHAR);
  DwInstalledFont *entry = (DwInstalledFont *)calloc(1, sizeof *entry);
  if (entry) {
    entry->path = (WCHAR *)malloc(bytes);
  }
  if (!entry || !entry->path) {
    free(entry);
    IDWriteFontFace_Release(face);
    return 0;
  }
  memcpy(entry->path, path, bytes);
  entry->face = face;
  entry->registrations = 1;
  *slot = entry;
  return 1;
}

D2D_API BOOL RemoveFontResourceW(const WCHAR *path) {
  if (!path) {
    return FALSE;
  }
  DwInstalledFont **slot = dw_installed_slot(path);
  DwInstalledFont *entry = *slot;
  if (!entry) {
    return FALSE;
  }
  if (!--entry->registrations) {
    *slot = entry->next;
    IDWriteFontFace_Release(entry->face);
    free(entry->path);
    free(entry);
  }
  return TRUE;
}

D2D_API HRESULT dw_system_collection(IDWriteFactory *factory,
                                     IDWriteFontCollection **out, BOOL update) {
  (void)factory;
  (void)update; /* Registered resources are immediately visible. */
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  DwCollection *c = (DwCollection *)d2d_object(sizeof *c, &dw_fontcollection_methods,
                                               dw_fontcollection_iids);
  if (!c) {
    return E_OUTOFMEMORY;
  }
  c->base.destroy = dw_collection_destroy;
  c->system = TRUE;
  HRESULT hr = S_OK;
  for (DwInstalledFont *item = dw_installed; item; item = item->next) {
    hr = dw_add_face(c, (DwFace *)item->face);
    if (FAILED(hr)) {
      break;
    }
  }
  if (SUCCEEDED(hr)) {
    hr = dw_variants(c);
  }
  if (FAILED(hr)) {
    d2d_release(c);
    return hr;
  }
  *out = (IDWriteFontCollection *)c;
  return S_OK;
}
#endif
