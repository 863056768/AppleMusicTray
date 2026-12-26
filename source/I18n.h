#pragma once
enum { LANG_EN_UI, LANG_CN_UI, LANG_TW_UI, UI_JA, UI_KO, UI_DE, UI_FR, UI_ES, UI_PT, UI_COUNT };
static int uiLanguage;
#ifdef _WIN32
static int languageFor(LANGID id){
 switch(PRIMARYLANGID(id)){
 case LANG_JAPANESE:return UI_JA;
 case LANG_KOREAN:return UI_KO;
 case LANG_GERMAN:return UI_DE;
 case LANG_FRENCH:return UI_FR;
 case LANG_SPANISH:return UI_ES;
 case LANG_PORTUGUESE:return UI_PT;
 case LANG_CHINESE:break;
 default:return LANG_EN_UI;
 }
 switch(SUBLANGID(id)){
 case 1: case 3: case 5: case 0x1f:return LANG_TW_UI;
 default:return LANG_CN_UI;
 }
}
static void refreshLanguage(void){uiLanguage=languageFor(GetUserDefaultUILanguage());}
#else
static void refreshLanguage(void){}
#endif
#define TXT(key) (strings[TXT_##key][uiLanguage])
enum {
#define ROW(key,en,cn,tw,ja,ko,de,fr,es,pt) TXT_##key,
#include "Strings.inc"
#undef ROW
 TXT_COUNT
};
static LPCWSTR const strings[TXT_COUNT][UI_COUNT]={
#define ROW(key,en,cn,tw,ja,ko,de,fr,es,pt) {W(en),W(cn),W(tw),W(ja),W(ko),W(de),W(fr),W(es),W(pt)},
#include "Strings.inc"
#undef ROW
};
