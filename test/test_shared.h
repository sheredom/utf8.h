/* Shared test cases for utf8.h.

   Each test translation unit must define UTF8_SUITE before including this
   header: #define UTF8_SUITE c #include "test_shared.h"

   The UTF8_TEST macro expands UTF8_SUITE before UTEST token pasting, giving
   each standard-specific translation unit unique test symbols.
*/

#ifndef UTF8_SUITE
#error "Define UTF8_SUITE before including test_shared.h"
#endif

#define UTF8_TEST_NAME3(set, name) set##_##name
#define UTF8_TEST_NAME2(set, name) UTF8_TEST_NAME3(set, name)
#define UTF8_TEST2(suite, name) UTEST(suite, name)
#define UTF8_TEST(set, name) UTF8_TEST2(UTF8_SUITE, UTF8_TEST_NAME2(set, name))

#if !defined(_MSC_VER)
#include <strings.h>
#endif

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wold-style-cast"
#pragma clang diagnostic ignored "-Wsign-compare"
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wsign-conversion"
#pragma clang diagnostic ignored "-Wshorten-64-to-32"
#pragma clang diagnostic ignored "-Wglobal-constructors"
#if __has_warning("-Wimplicit-void-ptr-cast")
#pragma clang diagnostic ignored "-Wimplicit-void-ptr-cast"
#endif
#if __has_warning("-Wunsafe-buffer-usage")
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
#endif
#if __has_warning("-Wunsafe-buffer-usage-in-libc-call")
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage-in-libc-call"
#endif
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif

#if !defined(__cplusplus)

static const char data[] = {
    '\xce', '\x93', '\xce', '\xb1', '\xce', '\xb6', '\xce', '\xad', '\xce',
    '\xb5', '\xcf', '\x82', '\x20', '\xce', '\xba', '\xce', '\xb1', '\xe1',
    '\xbd', '\xb6', '\x20', '\xce', '\xbc', '\xcf', '\x85', '\xcf', '\x81',
    '\xcf', '\x84', '\xce', '\xb9', '\xe1', '\xbd', '\xb2', '\xcf', '\x82',
    '\x20', '\xce', '\xb4', '\xe1', '\xbd', '\xb2', '\xce', '\xbd', '\x20',
    '\xce', '\xb8', '\xe1', '\xbd', '\xb0', '\x20', '\xce', '\xb2', '\xcf',
    '\x81', '\xe1', '\xbf', '\xb6', '\x20', '\xcf', '\x80', '\xce', '\xb9',
    '\xe1', '\xbd', '\xb0', '\x20', '\xcf', '\x83', '\xcf', '\x84', '\xe1',
    '\xbd', '\xb8', '\x20', '\xcf', '\x87', '\xcf', '\x81', '\xcf', '\x85',
    '\xcf', '\x83', '\xce', '\xb1', '\xcf', '\x86', '\xe1', '\xbd', '\xb6',
    '\x20', '\xce', '\xbe', '\xce', '\xad', '\xcf', '\x86', '\xcf', '\x89',
    '\xcf', '\x84', '\xce', '\xbf', '\x0a', '\0'};

static const char cmp[] = {'\xce', '\xbc', '\xcf', '\x85', '\0'};

static const char lt[] = {'\xce', '\x93', '\xce', '\xb1', '\xce',
                   '\xb6', '\xce', '\xac', '\0'};

static const char gt[] = {'\xce', '\x93', '\xce', '\xb1', '\xce',
                   '\xb6', '\xce', '\xae', '\0'};

static const char spn[] = {'\xce', '\x93', '\xce', '\xb1', '\xce', '\xb6',
                    '\xce', '\xad', '\xce', '\xb5', '\xcf', '\x82',
                    '\x20', '\xce', '\xba', '\0'};

static const char pbrk[] = {'\xcf', '\x82', '\x20', '\xce', '\xb5', '\0'};

static const char ascii1[] = "I lIke GOATS YARHAR.";
static const char ascii2[] = "i LIKE goats yarHAR.";
static const char allascii1[] = "abcdefghijklmnopqrstuvwyzABCDEFGHIJKLMNOPQRSTUVWYZ";
static const char allascii2[] = "ABCDEFGHIJKLMNOPQRSTUVWYZabcdefghijklmnopqrstuvwyz";
static const char haystack[] = "foobar";
static const char needle[] = "oba";
static const char endfailneedle[] = "ra";
static const char cspnmultisearch[] = "another test; string|one more";
static const char cspnmultidelims[] = "|;";
static const char spnasciisearch[] = ",,hello,,world";
static const char spnasciidelims[] = ",";

struct LowerUpperPair {
  int lower;
  int upper;
};

static const struct LowerUpperPair lowupPairs[] = {
    /* ascii */
    {0x0061, 0x0041},
    {0x0062, 0x0042},
    {0x0063, 0x0043},
    {0x0064, 0x0044},
    {0x0065, 0x0045},
    {0x0066, 0x0046},
    {0x0067, 0x0047},
    {0x0068, 0x0048},
    {0x0069, 0x0049},
    {0x006a, 0x004a},
    {0x006b, 0x004b},
    {0x006c, 0x004c},
    {0x006d, 0x004d},
    {0x006e, 0x004e},
    {0x006f, 0x004f},
    {0x0070, 0x0050},
    {0x0071, 0x0051},
    {0x0072, 0x0052},
    {0x0073, 0x0053},
    {0x0074, 0x0054},
    {0x0075, 0x0055},
    {0x0076, 0x0056},
    {0x0077, 0x0057},
    {0x0078, 0x0058},
    {0x0079, 0x0059},
    {0x007a, 0x005a},

    /* Latin-1 Supplement */
    {0x00e0, 0x00c0},
    {0x00e1, 0x00c1},
    {0x00e2, 0x00c2},
    {0x00e3, 0x00c3},
    {0x00e4, 0x00c4},
    {0x00e5, 0x00c5},
    {0x00e6, 0x00c6},
    {0x00e7, 0x00c7},
    {0x00e8, 0x00c8},
    {0x00e9, 0x00c9},
    {0x00ea, 0x00ca},
    {0x00eb, 0x00cb},
    {0x00ec, 0x00cc},
    {0x00ed, 0x00cd},
    {0x00ee, 0x00ce},
    {0x00ef, 0x00cf},
    {0x00f0, 0x00d0},
    {0x00f1, 0x00d1},
    {0x00f2, 0x00d2},
    {0x00f3, 0x00d3},
    {0x00f4, 0x00d4},
    {0x00f5, 0x00d5},
    {0x00f6, 0x00d6},
    {0x00f8, 0x00d8},
    {0x00f9, 0x00d9},
    {0x00fa, 0x00da},
    {0x00fb, 0x00db},
    {0x00fc, 0x00dc},
    {0x00fd, 0x00dd},
    {0x00fe, 0x00de},
    {0x00ff, 0x0178},

    /* Latin Extended-A */
    {0x0101, 0x0100},
    {0x0103, 0x0102},
    {0x0105, 0x0104},
    {0x0107, 0x0106},
    {0x0109, 0x0108},
    {0x010b, 0x010a},
    {0x010d, 0x010c},
    {0x010f, 0x010e},
    {0x0111, 0x0110},
    {0x0113, 0x0112},
    {0x0115, 0x0114},
    {0x0117, 0x0116},
    {0x0119, 0x0118},
    {0x011b, 0x011a},
    {0x011d, 0x011c},
    {0x011f, 0x011e},
    {0x0121, 0x0120},
    {0x0123, 0x0122},
    {0x0125, 0x0124},
    {0x0127, 0x0126},
    {0x0129, 0x0128},
    {0x012b, 0x012a},
    {0x012d, 0x012c},
    {0x012f, 0x012e},
    {0x0133, 0x0132},
    {0x0135, 0x0134},
    {0x0137, 0x0136},
    {0x013a, 0x0139},
    {0x013c, 0x013b},
    {0x013e, 0x013d},
    {0x0140, 0x013f},
    {0x0142, 0x0141},
    {0x0144, 0x0143},
    {0x0146, 0x0145},
    {0x0148, 0x0147},
    {0x014b, 0x014a},
    {0x014d, 0x014c},
    {0x014f, 0x014e},
    {0x0151, 0x0150},
    {0x0153, 0x0152},
    {0x0155, 0x0154},
    {0x0157, 0x0156},
    {0x0159, 0x0158},
    {0x015b, 0x015a},
    {0x015d, 0x015c},
    {0x015f, 0x015e},
    {0x0161, 0x0160},
    {0x0163, 0x0162},
    {0x0165, 0x0164},
    {0x0167, 0x0166},
    {0x0169, 0x0168},
    {0x016b, 0x016a},
    {0x016d, 0x016c},
    {0x016f, 0x016e},
    {0x0171, 0x0170},
    {0x0173, 0x0172},
    {0x0175, 0x0174},
    {0x0177, 0x0176},
    {0x017a, 0x0179},
    {0x017c, 0x017b},
    {0x017e, 0x017d},

    /* Latin Extended-B */
    {0x0180, 0x0243},
    {0x01dd, 0x018e},
    {0x019a, 0x023d},
    {0x019e, 0x0220},
    {0x0292, 0x01b7},
    {0x01c6, 0x01c4},
    {0x01c9, 0x01c7},
    {0x01cc, 0x01ca},
    {0x01f3, 0x01f1},
    {0x01bf, 0x01f7},
    {0x0183, 0x0182},
    {0x0185, 0x0184},
    {0x0188, 0x0187},
    {0x018c, 0x018b},
    {0x0192, 0x0191},
    {0x0199, 0x0198},
    {0x01a1, 0x01a0},
    {0x01a3, 0x01a2},
    {0x01a5, 0x01a4},
    {0x01a8, 0x01a7},
    {0x01ad, 0x01ac},
    {0x01b0, 0x01af},
    {0x01b4, 0x01b3},
    {0x01b6, 0x01b5},
    {0x01b9, 0x01b8},
    {0x01bd, 0x01bc},
    {0x01ce, 0x01cd},
    {0x01d0, 0x01cf},
    {0x01d2, 0x01d1},
    {0x01d4, 0x01d3},
    {0x01d6, 0x01d5},
    {0x01d8, 0x01d7},
    {0x01da, 0x01d9},
    {0x01dc, 0x01db},
    {0x01df, 0x01de},
    {0x01e1, 0x01e0},
    {0x01e3, 0x01e2},
    {0x01e5, 0x01e4},
    {0x01e7, 0x01e6},
    {0x01e9, 0x01e8},
    {0x01eb, 0x01ea},
    {0x01ed, 0x01ec},
    {0x01ef, 0x01ee},
    {0x01f5, 0x01f4},
    {0x01f9, 0x01f8},
    {0x01fb, 0x01fa},
    {0x01fd, 0x01fc},
    {0x01ff, 0x01fe},
    {0x0201, 0x0200},
    {0x0203, 0x0202},
    {0x0205, 0x0204},
    {0x0207, 0x0206},
    {0x0209, 0x0208},
    {0x020b, 0x020a},
    {0x020d, 0x020c},
    {0x020f, 0x020e},
    {0x0211, 0x0210},
    {0x0213, 0x0212},
    {0x0215, 0x0214},
    {0x0217, 0x0216},
    {0x0219, 0x0218},
    {0x021b, 0x021a},
    {0x021d, 0x021c},
    {0x021f, 0x021e},
    {0x0223, 0x0222},
    {0x0225, 0x0224},
    {0x0227, 0x0226},
    {0x0229, 0x0228},
    {0x022b, 0x022a},
    {0x022d, 0x022c},
    {0x022f, 0x022e},
    {0x0231, 0x0230},
    {0x0233, 0x0232},
    {0x023c, 0x023b},
    {0x0242, 0x0241},
    {0x0247, 0x0246},
    {0x0249, 0x0248},
    {0x024b, 0x024a},
    {0x024d, 0x024c},
    {0x024f, 0x024e},

    /* Greek and Coptic */
    {0x037b, 0x03fd},
    {0x037c, 0x03fe},
    {0x037d, 0x03ff},

    {0x03f3, 0x037f},
    {0x03ac, 0x0386},

    {0x03ad, 0x0388},
    {0x03ae, 0x0389},
    {0x03af, 0x038a},

    {0x03cc, 0x038c},

    {0x03cd, 0x038e},
    {0x03ce, 0x038f},

    {0x0371, 0x0370},
    {0x0373, 0x0372},
    {0x0377, 0x0376},

    {0x03B1, 0x0391},
    {0x03B2, 0x0392},
    {0x03B3, 0x0393},
    {0x03B4, 0x0394},
    {0x03B5, 0x0395},
    {0x03B6, 0x0396},
    {0x03B7, 0x0397},
    {0x03B8, 0x0398},
    {0x03B9, 0x0399},
    {0x03BA, 0x039A},
    {0x03BB, 0x039B},
    {0x03BC, 0x039C},
    {0x03BD, 0x039D},
    {0x03BE, 0x039E},
    {0x03BF, 0x039F},
    {0x03C0, 0x03A0},
    {0x03C1, 0x03A1},

    {0x03C3, 0x03A3},
    {0x03C4, 0x03A4},
    {0x03C5, 0x03A5},
    {0x03C6, 0x03A6},
    {0x03C7, 0x03A7},
    {0x03C8, 0x03A8},
    {0x03C9, 0x03A9},
    {0x03ca, 0x03aa},
    {0x03cb, 0x03ab},

    {0x03d1, 0x03f4},

    {0x03d7, 0x03cf},

    {0x03d9, 0x03d8},
    {0x03db, 0x03da},
    {0x03dd, 0x03dc},
    {0x03df, 0x03de},
    {0x03e1, 0x03e0},
    {0x03e3, 0x03e2},
    {0x03e5, 0x03e4},
    {0x03e7, 0x03e6},
    {0x03e9, 0x03e8},
    {0x03eb, 0x03ea},
    {0x03ed, 0x03ec},
    {0x03ef, 0x03ee},

    {0x03f2, 0x03f9},

    {0x03f8, 0x03f7},

    {0x03fb, 0x03fa},

    /* Cyrillic */
    {0x0450, 0x0400},
    {0x0451, 0x0401},
    {0x0452, 0x0402},
    {0x0453, 0x0403},
    {0x0454, 0x0404},
    {0x0455, 0x0405},
    {0x0456, 0x0406},
    {0x0457, 0x0407},
    {0x0458, 0x0408},
    {0x0459, 0x0409},
    {0x045a, 0x040a},
    {0x045b, 0x040b},
    {0x045c, 0x040c},
    {0x045d, 0x040d},
    {0x045e, 0x040e},
    {0x045f, 0x040f},

    {0x0430, 0x0410},
    {0x0431, 0x0411},
    {0x0432, 0x0412},
    {0x0433, 0x0413},
    {0x0434, 0x0414},
    {0x0435, 0x0415},
    {0x0436, 0x0416},
    {0x0437, 0x0417},
    {0x0438, 0x0418},
    {0x0439, 0x0419},
    {0x043a, 0x041a},
    {0x043b, 0x041b},
    {0x043c, 0x041c},
    {0x043d, 0x041d},
    {0x043e, 0x041e},
    {0x043f, 0x041f},
    {0x0440, 0x0420},
    {0x0441, 0x0421},
    {0x0442, 0x0422},
    {0x0443, 0x0423},
    {0x0444, 0x0424},
    {0x0445, 0x0425},
    {0x0446, 0x0426},
    {0x0447, 0x0427},
    {0x0448, 0x0428},
    {0x0449, 0x0429},
    {0x044a, 0x042a},
    {0x044b, 0x042b},
    {0x044c, 0x042c},
    {0x044d, 0x042d},
    {0x044e, 0x042e},
    {0x044f, 0x042f},

    {0x0461, 0x0460},
    {0x0463, 0x0462},
    {0x0465, 0x0464},
    {0x0467, 0x0466},
    {0x0469, 0x0468},
    {0x046b, 0x046a},
    {0x046d, 0x046c},
    {0x046f, 0x046e},
    {0x0471, 0x0470},
    {0x0473, 0x0472},
    {0x0475, 0x0474},
    {0x0477, 0x0476},
    {0x0479, 0x0478},
    {0x047b, 0x047a},
    {0x047d, 0x047c},
    {0x047f, 0x047e},
    {0x0481, 0x0480},

    {0x048b, 0x048a},
    {0x048d, 0x048c},
    {0x048f, 0x048e},
    {0x0491, 0x0490},
    {0x0493, 0x0492},
    {0x0495, 0x0494},
    {0x0497, 0x0496},
    {0x0499, 0x0498},
    {0x049b, 0x049a},
    {0x049d, 0x049c},
    {0x049f, 0x049e},
    {0x04a1, 0x04a0},
    {0x04a3, 0x04a2},
    {0x04a5, 0x04a4},
    {0x04a7, 0x04a6},
    {0x04a9, 0x04a8},
    {0x04ab, 0x04aa},
    {0x04ad, 0x04ac},
    {0x04af, 0x04ae},
    {0x04b1, 0x04b0},
    {0x04b3, 0x04b2},
    {0x04b5, 0x04b4},
    {0x04b7, 0x04b6},
    {0x04b9, 0x04b8},
    {0x04bb, 0x04ba},
    {0x04bd, 0x04bc},
    {0x04bf, 0x04be},
    {0x04cf, 0x04c0},
    {0x04c2, 0x04c1},
    {0x04c4, 0x04c3},
    {0x04c6, 0x04c5},
    {0x04c8, 0x04c7},
    {0x04ca, 0x04c9},
    {0x04cc, 0x04cb},
    {0x04ce, 0x04cd},
    {0x04d1, 0x04d0},
    {0x04d3, 0x04d2},
    {0x04d5, 0x04d4},
    {0x04d7, 0x04d6},
    {0x04d9, 0x04d8},
    {0x04db, 0x04da},
    {0x04dd, 0x04dc},
    {0x04df, 0x04de},
    {0x04e1, 0x04e0},
    {0x04e3, 0x04e2},
    {0x04e5, 0x04e4},
    {0x04e7, 0x04e6},
    {0x04e9, 0x04e8},
    {0x04eb, 0x04ea},
    {0x04ed, 0x04ec},
    {0x04ef, 0x04ee},
    {0x04f1, 0x04f0},
    {0x04f3, 0x04f2},
    {0x04f5, 0x04f4},
    {0x04f7, 0x04f6},
    {0x04f9, 0x04f8},
    {0x04fb, 0x04fa},
    {0x04fd, 0x04fc},
    {0x04ff, 0x04fe},

    /* armenian */
    {0x0561, 0x0531},
    {0x0562, 0x0532},
    {0x0563, 0x0533},
    {0x0564, 0x0534},
    {0x0565, 0x0535},
    {0x0566, 0x0536},
    {0x0567, 0x0537},
    {0x0568, 0x0538},
    {0x0569, 0x0539},
    {0x056a, 0x053a},
    {0x056b, 0x053b},
    {0x056c, 0x053c},
    {0x056d, 0x053d},
    {0x056e, 0x053e},
    {0x056f, 0x053f},
    {0x0570, 0x0540},
    {0x0571, 0x0541},
    {0x0572, 0x0542},
    {0x0573, 0x0543},
    {0x0574, 0x0544},
    {0x0575, 0x0545},
    {0x0576, 0x0546},
    {0x0577, 0x0547},
    {0x0578, 0x0548},
    {0x0579, 0x0549},
    {0x057a, 0x054a},
    {0x057b, 0x054b},
    {0x057c, 0x054c},
    {0x057d, 0x054d},
    {0x057e, 0x054e},
    {0x057f, 0x054f},
    {0x0580, 0x0550},
    {0x0581, 0x0551},
    {0x0582, 0x0552},
    {0x0583, 0x0553},
    {0x0584, 0x0554},
    {0x0585, 0x0555},
    {0x0586, 0x0556},
    /* cherokee */
    {0xab70, 0x13a0},
    {0xab71, 0x13a1},
    {0xab72, 0x13a2},
    {0xab73, 0x13a3},
    {0xab74, 0x13a4},
    {0xab75, 0x13a5},
    {0xab76, 0x13a6},
    {0xab77, 0x13a7},
    {0xab78, 0x13a8},
    {0xab79, 0x13a9},
    {0xab7a, 0x13aa},
    {0xab7b, 0x13ab},
    {0xab7c, 0x13ac},
    {0xab7d, 0x13ad},
    {0xab7e, 0x13ae},
    {0xab7f, 0x13af},
    {0xab80, 0x13b0},
    {0xab81, 0x13b1},
    {0xab82, 0x13b2},
    {0xab83, 0x13b3},
    {0xab84, 0x13b4},
    {0xab85, 0x13b5},
    {0xab86, 0x13b6},
    {0xab87, 0x13b7},
    {0xab88, 0x13b8},
    {0xab89, 0x13b9},
    {0xab8a, 0x13ba},
    {0xab8b, 0x13bb},
    {0xab8c, 0x13bc},
    {0xab8d, 0x13bd},
    {0xab8e, 0x13be},
    {0xab8f, 0x13bf},
    {0xab90, 0x13c0},
    {0xab91, 0x13c1},
    {0xab92, 0x13c2},
    {0xab93, 0x13c3},
    {0xab94, 0x13c4},
    {0xab95, 0x13c5},
    {0xab96, 0x13c6},
    {0xab97, 0x13c7},
    {0xab98, 0x13c8},
    {0xab99, 0x13c9},
    {0xab9a, 0x13ca},
    {0xab9b, 0x13cb},
    {0xab9c, 0x13cc},
    {0xab9d, 0x13cd},
    {0xab9e, 0x13ce},
    {0xab9f, 0x13cf},
    {0xaba0, 0x13d0},
    {0xaba1, 0x13d1},
    {0xaba2, 0x13d2},
    {0xaba3, 0x13d3},
    {0xaba4, 0x13d4},
    {0xaba5, 0x13d5},
    {0xaba6, 0x13d6},
    {0xaba7, 0x13d7},
    {0xaba8, 0x13d8},
    {0xaba9, 0x13d9},
    {0xabaa, 0x13da},
    {0xabab, 0x13db},
    {0xabac, 0x13dc},
    {0xabad, 0x13dd},
    {0xabae, 0x13de},
    {0xabaf, 0x13df},
    {0xabb0, 0x13e0},
    {0xabb1, 0x13e1},
    {0xabb2, 0x13e2},
    {0xabb3, 0x13e3},
    {0xabb4, 0x13e4},
    {0xabb5, 0x13e5},
    {0xabb6, 0x13e6},
    {0xabb7, 0x13e7},
    {0xabb8, 0x13e8},
    {0xabb9, 0x13e9},
    {0xabba, 0x13ea},
    {0xabbb, 0x13eb},
    {0xabbc, 0x13ec},
    {0xabbd, 0x13ed},
    {0xabbe, 0x13ee},
    {0xabbf, 0x13ef},
    {0x13f8, 0x13f0},
    {0x13f9, 0x13f1},
    {0x13fa, 0x13f2},
    {0x13fb, 0x13f3},
    {0x13fc, 0x13f4},
    {0x13fd, 0x13f5},

    /* End of array marker */
    {0, 0}};

static const char lowersStr[] = {
    '\x61', '\x62', '\x63', '\x64', '\x65', '\x66', '\x67', '\x68', '\x69',
    '\x6a', '\x6b', '\x6c', '\x6d', '\x6e', '\x6f', '\x70', '\x71', '\x72',
    '\x73', '\x74', '\x75', '\x76', '\x77', '\x78', '\x79', '\x7a', '\xc3',
    '\xa0', '\xc3', '\xa1', '\xc3', '\xa2', '\xc3', '\xa3', '\xc3', '\xa4',
    '\xc3', '\xa5', '\xc3', '\xa6', '\xc3', '\xa7', '\xc3', '\xa8', '\xc3',
    '\xa9', '\xc3', '\xaa', '\xc3', '\xab', '\xc3', '\xac', '\xc3', '\xad',
    '\xc3', '\xae', '\xc3', '\xaf', '\xc3', '\xb0', '\xc3', '\xb1', '\xc3',
    '\xb2', '\xc3', '\xb3', '\xc3', '\xb4', '\xc3', '\xb5', '\xc3', '\xb6',
    '\xc3', '\xb8', '\xc3', '\xb9', '\xc3', '\xba', '\xc3', '\xbb', '\xc3',
    '\xbc', '\xc3', '\xbd', '\xc3', '\xbe', '\xc3', '\xbf', '\xc4', '\x81',
    '\xc4', '\x83', '\xc4', '\x85', '\xc4', '\x87', '\xc4', '\x89', '\xc4',
    '\x8b', '\xc4', '\x8d', '\xc4', '\x8f', '\xc4', '\x91', '\xc4', '\x93',
    '\xc4', '\x95', '\xc4', '\x97', '\xc4', '\x99', '\xc4', '\x9b', '\xc4',
    '\x9d', '\xc4', '\x9f', '\xc4', '\xa1', '\xc4', '\xa3', '\xc4', '\xa5',
    '\xc4', '\xa7', '\xc4', '\xa9', '\xc4', '\xab', '\xc4', '\xad', '\xc4',
    '\xaf', '\xc4', '\xb3', '\xc4', '\xb5', '\xc4', '\xb7', '\xc4', '\xba',
    '\xc4', '\xbc', '\xc4', '\xbe', '\xc5', '\x80', '\xc5', '\x82', '\xc5',
    '\x84', '\xc5', '\x86', '\xc5', '\x88', '\xc5', '\x8b', '\xc5', '\x8d',
    '\xc5', '\x8f', '\xc5', '\x91', '\xc5', '\x93', '\xc5', '\x95', '\xc5',
    '\x97', '\xc5', '\x99', '\xc5', '\x9b', '\xc5', '\x9d', '\xc5', '\x9f',
    '\xc5', '\xa1', '\xc5', '\xa3', '\xc5', '\xa5', '\xc5', '\xa7', '\xc5',
    '\xa9', '\xc5', '\xab', '\xc5', '\xad', '\xc5', '\xaf', '\xc5', '\xb1',
    '\xc5', '\xb3', '\xc5', '\xb5', '\xc5', '\xb7', '\xc5', '\xba', '\xc5',
    '\xbc', '\xc5', '\xbe', '\xc6', '\x80', '\xc7', '\x9d', '\xc6', '\x9a',
    '\xc6', '\x9e', '\xca', '\x92', '\xc7', '\x86', '\xc7', '\x89', '\xc7',
    '\x8c', '\xc7', '\xb3', '\xc6', '\xbf', '\xc6', '\x83', '\xc6', '\x85',
    '\xc6', '\x88', '\xc6', '\x8c', '\xc6', '\x92', '\xc6', '\x99', '\xc6',
    '\xa1', '\xc6', '\xa3', '\xc6', '\xa5', '\xc6', '\xa8', '\xc6', '\xad',
    '\xc6', '\xb0', '\xc6', '\xb4', '\xc6', '\xb6', '\xc6', '\xb9', '\xc6',
    '\xbd', '\xc7', '\x8e', '\xc7', '\x90', '\xc7', '\x92', '\xc7', '\x94',
    '\xc7', '\x96', '\xc7', '\x98', '\xc7', '\x9a', '\xc7', '\x9c', '\xc7',
    '\x9f', '\xc7', '\xa1', '\xc7', '\xa3', '\xc7', '\xa5', '\xc7', '\xa7',
    '\xc7', '\xa9', '\xc7', '\xab', '\xc7', '\xad', '\xc7', '\xaf', '\xc7',
    '\xb5', '\xc7', '\xb9', '\xc7', '\xbb', '\xc7', '\xbd', '\xc7', '\xbf',
    '\xc8', '\x81', '\xc8', '\x83', '\xc8', '\x85', '\xc8', '\x87', '\xc8',
    '\x89', '\xc8', '\x8b', '\xc8', '\x8d', '\xc8', '\x8f', '\xc8', '\x91',
    '\xc8', '\x93', '\xc8', '\x95', '\xc8', '\x97', '\xc8', '\x99', '\xc8',
    '\x9b', '\xc8', '\x9d', '\xc8', '\x9f', '\xc8', '\xa3', '\xc8', '\xa5',
    '\xc8', '\xa7', '\xc8', '\xa9', '\xc8', '\xab', '\xc8', '\xad', '\xc8',
    '\xaf', '\xc8', '\xb1', '\xc8', '\xb3', '\xc8', '\xbc', '\xc9', '\x82',
    '\xc9', '\x87', '\xc9', '\x89', '\xc9', '\x8b', '\xc9', '\x8d', '\xc9',
    '\x8f', '\xcd', '\xbb', '\xcd', '\xbc', '\xcd', '\xbd', '\xcf', '\xb3',
    '\xce', '\xac', '\xce', '\xad', '\xce', '\xae', '\xce', '\xaf', '\xcf',
    '\x8c', '\xcf', '\x8d', '\xcf', '\x8e', '\xcd', '\xb1', '\xcd', '\xb3',
    '\xcd', '\xb7', '\xce', '\xb1', '\xce', '\xb2', '\xce', '\xb3', '\xce',
    '\xb4', '\xce', '\xb5', '\xce', '\xb6', '\xce', '\xb7', '\xce', '\xb8',
    '\xce', '\xb9', '\xce', '\xba', '\xce', '\xbb', '\xce', '\xbc', '\xce',
    '\xbd', '\xce', '\xbe', '\xce', '\xbf', '\xcf', '\x80', '\xcf', '\x81',
    '\xcf', '\x83', '\xcf', '\x84', '\xcf', '\x85', '\xcf', '\x86', '\xcf',
    '\x87', '\xcf', '\x88', '\xcf', '\x89', '\xcf', '\x8a', '\xcf', '\x8b',
    '\xcf', '\x97', '\xcf', '\x99', '\xcf', '\x9b', '\xcf', '\x9d', '\xcf',
    '\x9f', '\xcf', '\xa1', '\xcf', '\xa3', '\xcf', '\xa5', '\xcf', '\xa7',
    '\xcf', '\xa9', '\xcf', '\xab', '\xcf', '\xad', '\xcf', '\xaf', '\xcf',
    '\xb2', '\xcf', '\xb8', '\xcf', '\xbb', '\xd0', '\xb0', '\xd0', '\xb1',
    '\xd0', '\xb2', '\xd0', '\xb3', '\xd0', '\xb4', '\xd0', '\xb5', '\xd1',
    '\x91', '\xd0', '\xb6', '\xd0', '\xb7', '\xd0', '\xb8', '\xd0', '\xb9',
    '\xd0', '\xba', '\xd0', '\xbb', '\xd0', '\xbc', '\xd0', '\xbd', '\xd0',
    '\xbe', '\xd0', '\xbf', '\xd1', '\x80', '\xd1', '\x81', '\xd1', '\x82',
    '\xd1', '\x83', '\xd1', '\x84', '\xd1', '\x85', '\xd1', '\x86', '\xd1',
    '\x87', '\xd1', '\x88', '\xd1', '\x89', '\xd1', '\x8a', '\xd1', '\x8b',
    '\xd1', '\x8c', '\xd1', '\x8d', '\xd1', '\x8e', '\xd1', '\x8f', '\0'};

static const char uppersStr[] = {
    '\x41', '\x42', '\x43', '\x44', '\x45', '\x46', '\x47', '\x48', '\x49',
    '\x4a', '\x4b', '\x4c', '\x4d', '\x4e', '\x4f', '\x50', '\x51', '\x52',
    '\x53', '\x54', '\x55', '\x56', '\x57', '\x58', '\x59', '\x5a', '\xc3',
    '\x80', '\xc3', '\x81', '\xc3', '\x82', '\xc3', '\x83', '\xc3', '\x84',
    '\xc3', '\x85', '\xc3', '\x86', '\xc3', '\x87', '\xc3', '\x88', '\xc3',
    '\x89', '\xc3', '\x8a', '\xc3', '\x8b', '\xc3', '\x8c', '\xc3', '\x8d',
    '\xc3', '\x8e', '\xc3', '\x8f', '\xc3', '\x90', '\xc3', '\x91', '\xc3',
    '\x92', '\xc3', '\x93', '\xc3', '\x94', '\xc3', '\x95', '\xc3', '\x96',
    '\xc3', '\x98', '\xc3', '\x99', '\xc3', '\x9a', '\xc3', '\x9b', '\xc3',
    '\x9c', '\xc3', '\x9d', '\xc3', '\x9e', '\xc5', '\xb8', '\xc4', '\x80',
    '\xc4', '\x82', '\xc4', '\x84', '\xc4', '\x86', '\xc4', '\x88', '\xc4',
    '\x8a', '\xc4', '\x8c', '\xc4', '\x8e', '\xc4', '\x90', '\xc4', '\x92',
    '\xc4', '\x94', '\xc4', '\x96', '\xc4', '\x98', '\xc4', '\x9a', '\xc4',
    '\x9c', '\xc4', '\x9e', '\xc4', '\xa0', '\xc4', '\xa2', '\xc4', '\xa4',
    '\xc4', '\xa6', '\xc4', '\xa8', '\xc4', '\xaa', '\xc4', '\xac', '\xc4',
    '\xae', '\xc4', '\xb2', '\xc4', '\xb4', '\xc4', '\xb6', '\xc4', '\xb9',
    '\xc4', '\xbb', '\xc4', '\xbd', '\xc4', '\xbf', '\xc5', '\x81', '\xc5',
    '\x83', '\xc5', '\x85', '\xc5', '\x87', '\xc5', '\x8a', '\xc5', '\x8c',
    '\xc5', '\x8e', '\xc5', '\x90', '\xc5', '\x92', '\xc5', '\x94', '\xc5',
    '\x96', '\xc5', '\x98', '\xc5', '\x9a', '\xc5', '\x9c', '\xc5', '\x9e',
    '\xc5', '\xa0', '\xc5', '\xa2', '\xc5', '\xa4', '\xc5', '\xa6', '\xc5',
    '\xa8', '\xc5', '\xaa', '\xc5', '\xac', '\xc5', '\xae', '\xc5', '\xb0',
    '\xc5', '\xb2', '\xc5', '\xb4', '\xc5', '\xb6', '\xc5', '\xb9', '\xc5',
    '\xbb', '\xc5', '\xbd', '\xc9', '\x83', '\xc6', '\x8e', '\xc8', '\xbd',
    '\xc8', '\xa0', '\xc6', '\xb7', '\xc7', '\x84', '\xc7', '\x87', '\xc7',
    '\x8a', '\xc7', '\xb1', '\xc7', '\xb7', '\xc6', '\x82', '\xc6', '\x84',
    '\xc6', '\x87', '\xc6', '\x8b', '\xc6', '\x91', '\xc6', '\x98', '\xc6',
    '\xa0', '\xc6', '\xa2', '\xc6', '\xa4', '\xc6', '\xa7', '\xc6', '\xac',
    '\xc6', '\xaf', '\xc6', '\xb3', '\xc6', '\xb5', '\xc6', '\xb8', '\xc6',
    '\xbc', '\xc7', '\x8d', '\xc7', '\x8f', '\xc7', '\x91', '\xc7', '\x93',
    '\xc7', '\x95', '\xc7', '\x97', '\xc7', '\x99', '\xc7', '\x9b', '\xc7',
    '\x9e', '\xc7', '\xa0', '\xc7', '\xa2', '\xc7', '\xa4', '\xc7', '\xa6',
    '\xc7', '\xa8', '\xc7', '\xaa', '\xc7', '\xac', '\xc7', '\xae', '\xc7',
    '\xb4', '\xc7', '\xb8', '\xc7', '\xba', '\xc7', '\xbc', '\xc7', '\xbe',
    '\xc8', '\x80', '\xc8', '\x82', '\xc8', '\x84', '\xc8', '\x86', '\xc8',
    '\x88', '\xc8', '\x8a', '\xc8', '\x8c', '\xc8', '\x8e', '\xc8', '\x90',
    '\xc8', '\x92', '\xc8', '\x94', '\xc8', '\x96', '\xc8', '\x98', '\xc8',
    '\x9a', '\xc8', '\x9c', '\xc8', '\x9e', '\xc8', '\xa2', '\xc8', '\xa4',
    '\xc8', '\xa6', '\xc8', '\xa8', '\xc8', '\xaa', '\xc8', '\xac', '\xc8',
    '\xae', '\xc8', '\xb0', '\xc8', '\xb2', '\xc8', '\xbb', '\xc9', '\x81',
    '\xc9', '\x86', '\xc9', '\x88', '\xc9', '\x8a', '\xc9', '\x8c', '\xc9',
    '\x8e', '\xcf', '\xbd', '\xcf', '\xbe', '\xcf', '\xbf', '\xcd', '\xbf',
    '\xce', '\x86', '\xce', '\x88', '\xce', '\x89', '\xce', '\x8a', '\xce',
    '\x8c', '\xce', '\x8e', '\xce', '\x8f', '\xcd', '\xb0', '\xcd', '\xb2',
    '\xcd', '\xb6', '\xce', '\x91', '\xce', '\x92', '\xce', '\x93', '\xce',
    '\x94', '\xce', '\x95', '\xce', '\x96', '\xce', '\x97', '\xce', '\x98',
    '\xce', '\x99', '\xce', '\x9a', '\xce', '\x9b', '\xce', '\x9c', '\xce',
    '\x9d', '\xce', '\x9e', '\xce', '\x9f', '\xce', '\xa0', '\xce', '\xa1',
    '\xce', '\xa3', '\xce', '\xa4', '\xce', '\xa5', '\xce', '\xa6', '\xce',
    '\xa7', '\xce', '\xa8', '\xce', '\xa9', '\xce', '\xaa', '\xce', '\xab',
    '\xcf', '\x8f', '\xcf', '\x98', '\xcf', '\x9a', '\xcf', '\x9c', '\xcf',
    '\x9e', '\xcf', '\xa0', '\xcf', '\xa2', '\xcf', '\xa4', '\xcf', '\xa6',
    '\xcf', '\xa8', '\xcf', '\xaa', '\xcf', '\xac', '\xcf', '\xae', '\xcf',
    '\xb9', '\xcf', '\xb7', '\xcf', '\xba', '\xd0', '\x90', '\xd0', '\x91',
    '\xd0', '\x92', '\xd0', '\x93', '\xd0', '\x94', '\xd0', '\x95', '\xd0',
    '\x81', '\xd0', '\x96', '\xd0', '\x97', '\xd0', '\x98', '\xd0', '\x99',
    '\xd0', '\x9a', '\xd0', '\x9b', '\xd0', '\x9c', '\xd0', '\x9d', '\xd0',
    '\x9e', '\xd0', '\x9f', '\xd0', '\xa0', '\xd0', '\xa1', '\xd0', '\xa2',
    '\xd0', '\xa3', '\xd0', '\xa4', '\xd0', '\xa5', '\xd0', '\xa6', '\xd0',
    '\xa7', '\xd0', '\xa8', '\xd0', '\xa9', '\xd0', '\xaa', '\xd0', '\xab',
    '\xd0', '\xac', '\xd0', '\xad', '\xd0', '\xae', '\xd0', '\xaf', '\0'};

UTF8_TEST(utf8len, data) { ASSERT_EQ(53, utf8len(data)); }

UTF8_TEST(utf8nlen, data) { ASSERT_EQ(52, utf8nlen(data, 103)); }

UTF8_TEST(utf8len, truncated_trailing_lead_byte) {
  char s[3];
  s[0] = '\x2c';
  s[1] = '\xdf';
  s[2] = '\0';
  ASSERT_EQ(2, utf8len(s));
  ASSERT_EQ(1, utf8nlen(s, 2));
  ASSERT_EQ(2, utf8nlen(s, 3));
}

UTF8_TEST(utf8cat, empty_cat_data) {
  char cat[512] = {'\0'};

  ASSERT_EQ(0, utf8len(cat));

  ASSERT_EQ(53, utf8len(utf8cat(cat, data)));
}

UTF8_TEST(utf8cat, one_byte_cat_data) {
  char cat[512];

  cat[0] = 'a';
  cat[1] = '\0';

  ASSERT_EQ(1, utf8len(cat));

  ASSERT_EQ(54, utf8len(utf8cat(cat, data)));
}

UTF8_TEST(utf8cat, two_bytes_cat_data) {
  char cat[512];

  cat[0] = '\xce';
  cat[1] = '\x93';
  cat[2] = '\0';

  ASSERT_EQ(1, utf8len(cat));

  ASSERT_EQ(54, utf8len(utf8cat(cat, data)));
}

UTF8_TEST(utf8cat, three_bytes_cat_data) {
  char cat[512];

  cat[0] = '\xe1';
  cat[1] = '\xbd';
  cat[2] = '\xb6';
  cat[3] = '\0';

  ASSERT_EQ(1, utf8len(cat));

  ASSERT_EQ(54, utf8len(utf8cat(cat, data)));
}

UTF8_TEST(utf8cat, four_bytes_cat_data) {
  char cat[512];

  cat[0] = '\xf0';
  cat[1] = '\x90';
  cat[2] = '\x8d';
  cat[3] = '\x88';
  cat[4] = '\0';

  ASSERT_EQ(1, utf8len(cat));

  ASSERT_EQ(54, utf8len(utf8cat(cat, data)));
}

UTF8_TEST(utf8cat, cat_data_data) {
  char cat[512] = {'\0'};

  ASSERT_EQ(0, utf8len(cat));

  ASSERT_EQ(106, utf8len(utf8cat(utf8cat(cat, data), data)));
}

UTF8_TEST(utf8str, cmp) { ASSERT_EQ(data + 21, utf8str(data, cmp)); }

UTF8_TEST(utf8str, test) { ASSERT_EQ((void *)0, utf8str(data, "test")); }

UTF8_TEST(utf8str, empty) { ASSERT_EQ(data, utf8str(data, "")); }

UTF8_TEST(utf8str, partial) { ASSERT_EQ(haystack + 2, utf8str(haystack, needle)); }

UTF8_TEST(utf8str, endfail) {
  ASSERT_EQ((void *)0, utf8str(haystack, endfailneedle));
}

UTF8_TEST(utf8casestr, cmp) { ASSERT_EQ(data + 21, utf8casestr(data, cmp)); }

UTF8_TEST(utf8casestr, test) { ASSERT_EQ((void *)0, utf8casestr(data, "test")); }

UTF8_TEST(utf8casestr, empty) { ASSERT_EQ(data, utf8casestr(data, "")); }

UTF8_TEST(utf8casestr, partial) {
  ASSERT_EQ(haystack + 2, utf8casestr(haystack, needle));
}

UTF8_TEST(utf8casestr, endfail) {
  ASSERT_EQ((void *)0, utf8casestr(haystack, endfailneedle));
}

UTF8_TEST(utf8casestr, latin) {
  ASSERT_EQ(lowersStr, utf8casestr(lowersStr, uppersStr));
}

UTF8_TEST(utf8casestr, final_sigma) {
  /* "ΟΔΟΣ", the capital sigma matches both sigma and final sigma, just like
   * utf8casecmp does. */
  static const utf8_int8_t haystack_upper[] = {'\xce', '\x9f', '\xce', '\x94',
                                               '\xce', '\x9f', '\xce', '\xa3',
                                               '\0'};
  static const utf8_int8_t needle_final[] = {'\xce', '\xbf', '\xce', '\xb4',
                                             '\xce', '\xbf', '\xcf', '\x82',
                                             '\0'};
  static const utf8_int8_t needle_medial[] = {'\xce', '\xbf', '\xce', '\xb4',
                                              '\xce', '\xbf', '\xcf', '\x83',
                                              '\0'};

  ASSERT_EQ(0, utf8casecmp(haystack_upper, needle_final));
  ASSERT_EQ(0, utf8casecmp(haystack_upper, needle_medial));
  ASSERT_EQ(haystack_upper, utf8casestr(haystack_upper, needle_final));
  ASSERT_EQ(haystack_upper, utf8casestr(haystack_upper, needle_medial));
}

UTF8_TEST(utf8ncasestr, widths) {
  static const utf8_int8_t width_haystack[] = {
      'A', 0xc3, 0xa9, 0xe2, 0x82, 0xac, 0xf0, 0x9f, 0x8c, 0x8d};
  static const utf8_int8_t ascii_needle[] = {'a'};
  static const utf8_int8_t two_byte_needle[] = {0xc3, 0x89};
  static const utf8_int8_t three_byte_needle[] = {0xe2, 0x82, 0xac};
  static const utf8_int8_t four_byte_needle[] = {0xf0, 0x9f, 0x8c, 0x8d};
  static const utf8_int8_t missing_needle[] = {'z'};

  ASSERT_EQ(width_haystack,
            utf8ncasestr(width_haystack, sizeof(width_haystack), ascii_needle,
                         sizeof(ascii_needle)));
  ASSERT_EQ(width_haystack + 1,
            utf8ncasestr(width_haystack, sizeof(width_haystack),
                         two_byte_needle, sizeof(two_byte_needle)));
  ASSERT_EQ(width_haystack + 3,
            utf8ncasestr(width_haystack, sizeof(width_haystack),
                         three_byte_needle, sizeof(three_byte_needle)));
  ASSERT_EQ(width_haystack + 6,
            utf8ncasestr(width_haystack, sizeof(width_haystack),
                         four_byte_needle, sizeof(four_byte_needle)));
  ASSERT_EQ((void *)0,
            utf8ncasestr(width_haystack, sizeof(width_haystack),
                         missing_needle, sizeof(missing_needle)));
}

UTF8_TEST(utf8ncasestr, overlapping_first_codepoint) {
  /* The first sigma fails at the suffix. The second matches final sigma
   * through its uppercase mapping, and must still be tried. */
  static const utf8_int8_t sigma_haystack[] = {0xce, 0xa3, 0xce, 0xa3, 'X'};
  static const utf8_int8_t sigma_needle[] = {0xcf, 0x82, 'x'};

  ASSERT_EQ(sigma_haystack + 2,
            utf8ncasestr(sigma_haystack, sizeof(sigma_haystack), sigma_needle,
                         sizeof(sigma_needle)));
}

UTF8_TEST(utf8ncasestr, final_sigma) {
  static const utf8_int8_t haystack_upper[] = {'\xce', '\x9f', '\xce', '\x94',
                                               '\xce', '\x9f', '\xce', '\xa3'};
  static const utf8_int8_t needle_final[] = {'\xce', '\xbf', '\xce', '\xb4',
                                             '\xce', '\xbf', '\xcf', '\x82'};
  static const utf8_int8_t needle_medial[] = {'\xce', '\xbf', '\xce', '\xb4',
                                              '\xce', '\xbf', '\xcf', '\x83'};

  ASSERT_EQ(haystack_upper,
            utf8ncasestr(haystack_upper, sizeof(haystack_upper), needle_final,
                         sizeof(needle_final)));
  ASSERT_EQ(haystack_upper,
            utf8ncasestr(haystack_upper, sizeof(haystack_upper), needle_medial,
                         sizeof(needle_medial)));
}

UTF8_TEST(utf8ncasestr, multilingual_casefold) {
  static const utf8_int8_t greek_needle[] = {0xce, 0x9c, 0xce, 0xa5};
  static const utf8_int8_t greek_missing_needle[] = {0xce, 0x9c, 0xce, 0xa6};

  ASSERT_EQ(data + 21, utf8ncasestr(data, sizeof(data) - 1, cmp, sizeof(cmp) - 1));
  ASSERT_EQ(data + 21,
            utf8ncasestr(data, sizeof(data) - 1, greek_needle,
                         sizeof(greek_needle)));
  ASSERT_EQ((void *)0,
            utf8ncasestr(data, sizeof(data) - 1, greek_missing_needle,
                         sizeof(greek_missing_needle)));
  ASSERT_EQ(lowersStr,
            utf8ncasestr(lowersStr, sizeof(lowersStr) - 1, uppersStr,
                         sizeof(uppersStr) - 1));
}

UTF8_TEST(utf8ncasestr, zero_lengths_and_embedded_nul) {
  static const utf8_int8_t embedded_haystack[] = {'a', '\0', 'B'};
  static const utf8_int8_t embedded_needle[] = {'\0', 'b'};
  static const utf8_int8_t nonempty_needle[] = {'a'};

  ASSERT_EQ(embedded_haystack,
            utf8ncasestr(embedded_haystack, 0, embedded_needle, 0));
  ASSERT_EQ(embedded_haystack,
            utf8ncasestr(embedded_haystack, sizeof(embedded_haystack),
                         embedded_haystack, 0));
  ASSERT_EQ((void *)0,
            utf8ncasestr(embedded_haystack, 0, nonempty_needle,
                         sizeof(nonempty_needle)));
  ASSERT_EQ(embedded_haystack + 1,
            utf8ncasestr(embedded_haystack, sizeof(embedded_haystack),
                         embedded_needle, sizeof(embedded_needle)));
}

UTF8_TEST(utf8ncasestr, respects_slice_limits) {
  static const utf8_int8_t slice_haystack[] = {'f', 'o', 'o', 'b', 'a', 'r'};
  static const utf8_int8_t slice_needle[] = {'b', 'a', 'r'};

  ASSERT_EQ(slice_haystack + 3,
            utf8ncasestr(slice_haystack, sizeof(slice_haystack), slice_needle,
                         sizeof(slice_needle)));
  ASSERT_EQ((void *)0,
            utf8ncasestr(slice_haystack, sizeof(slice_haystack) - 1,
                         slice_needle, sizeof(slice_needle)));
}

UTF8_TEST(utf8ncasestr, incomplete_codepoints) {
  static const utf8_int8_t two_byte[] = {0xc3, 0xa9};
  static const utf8_int8_t three_byte[] = {0xe2, 0x82, 0xac};
  static const utf8_int8_t four_byte[] = {0xf0, 0x9f, 0x8c, 0x8d};

  ASSERT_EQ((void *)0,
            utf8ncasestr(two_byte, 1, two_byte, sizeof(two_byte)));
  ASSERT_EQ((void *)0,
            utf8ncasestr(three_byte, 2, three_byte, sizeof(three_byte)));
  ASSERT_EQ((void *)0,
            utf8ncasestr(four_byte, 3, four_byte, sizeof(four_byte)));
  ASSERT_EQ((void *)0, utf8ncasestr(two_byte, sizeof(two_byte), two_byte, 1));
  ASSERT_EQ((void *)0,
            utf8ncasestr(three_byte, sizeof(three_byte), three_byte, 2));
  ASSERT_EQ((void *)0,
            utf8ncasestr(four_byte, sizeof(four_byte), four_byte, 3));
}

UTF8_TEST(utf8ncasestr, rejects_invalid_scalars) {
#if defined(utf8_cplusplus) && utf8_cplusplus >= 202002L && defined(__cpp_char8_t)
  static const utf8_int8_t invalid_scalar_haystack[] = {(utf8_int8_t)0xff, 'A'};
  static const utf8_int8_t valid_ascii_needle[] = {'a'};
  static const utf8_int8_t overlong[] = {(utf8_int8_t)0xc0, (utf8_int8_t)0xaf};
  static const utf8_int8_t surrogate[] = {
      (utf8_int8_t)0xed, (utf8_int8_t)0xa0, (utf8_int8_t)0x80};
  static const utf8_int8_t above_maximum[] = {
      (utf8_int8_t)0xf4, (utf8_int8_t)0x90,
      (utf8_int8_t)0x80, (utf8_int8_t)0x80};
#else
  static const utf8_int8_t invalid_scalar_haystack[] = {'\xff', 'A'};
  static const utf8_int8_t valid_ascii_needle[] = {'a'};
  static const utf8_int8_t overlong[] = {'\xc0', '\xaf'};
  static const utf8_int8_t surrogate[] = {
      '\xed', '\xa0', '\x80'};
  static const utf8_int8_t above_maximum[] = {
      '\xf4', '\x90',
      '\x80', '\x80'};
#endif

  ASSERT_EQ(invalid_scalar_haystack + 1,
            utf8ncasestr(invalid_scalar_haystack, sizeof(invalid_scalar_haystack), valid_ascii_needle, sizeof(valid_ascii_needle)));
  ASSERT_EQ((void *)0, utf8ncasestr(invalid_scalar_haystack, sizeof(invalid_scalar_haystack),
                                  overlong, sizeof(overlong)));
  ASSERT_EQ((void *)0, utf8ncasestr(invalid_scalar_haystack, sizeof(invalid_scalar_haystack),
                                  surrogate, sizeof(surrogate)));
  ASSERT_EQ((void *)0, utf8ncasestr(invalid_scalar_haystack, sizeof(invalid_scalar_haystack),
                                  above_maximum, sizeof(above_maximum)));
}

UTF8_TEST(utf8chr, a) { ASSERT_EQ(data + 21, utf8chr(data, 0x3bc)); }

UTF8_TEST(utf8chr, b) { ASSERT_EQ(NULL, utf8chr(data, 0x20ac)); }

UTF8_TEST(utf8chr, null_terminator) { ASSERT_EQ(data + 104, utf8chr(data, '\0')); }

UTF8_TEST(utf8chr, 0x20) { ASSERT_EQ(data + 12, utf8chr(data, 0x20)); }

UTF8_TEST(utf8cmp, lt) { ASSERT_LT(0, utf8cmp(data, lt)); }

UTF8_TEST(utf8cmp, eq) { ASSERT_EQ(0, utf8cmp(data, data)); }

UTF8_TEST(utf8cmp, gt) { ASSERT_GT(0, utf8cmp(data, gt)); }

UTF8_TEST(utf8cpy, data) {
  char cpy[512] = {'\0'};

  ASSERT_EQ(53, utf8len(utf8cpy(cpy, data)));
}

// Matches \xce\x93 \xce\xb1 \xce\xb6 \xce\xad \xce\xb5 \xcf\x82 \x20 \xce\xba
// \xce\xb1
UTF8_TEST(utf8spn, spn) { ASSERT_EQ(9, utf8spn(data, spn)); }

UTF8_TEST(utf8spn, data) { ASSERT_EQ(53, utf8spn(data, data)); }

UTF8_TEST(utf8spn, ascii) { ASSERT_EQ(0, utf8spn(data, "ab")); }

UTF8_TEST(utf8spn, spnasciisearch) {
  ASSERT_EQ(2, utf8spn(spnasciisearch, spnasciidelims));
}

UTF8_TEST(utf8cspn, spn) { ASSERT_EQ(0, utf8cspn(data, spn)); }

UTF8_TEST(utf8cspn, data) { ASSERT_EQ(0, utf8cspn(data, data)); }

UTF8_TEST(utf8cspn, ascii) { ASSERT_EQ(53, utf8cspn(data, "ab")); }

UTF8_TEST(utf8cspn, cspnmultisearch) {
  ASSERT_EQ(12, utf8cspn(cspnmultisearch, cspnmultidelims));
}

UTF8_TEST(utf8rchr, a) { ASSERT_EQ(data + 21, utf8rchr(data, 0x3bc)); }

UTF8_TEST(utf8rchr, b) { ASSERT_EQ(NULL, utf8rchr(data, 0x20ac)); }

UTF8_TEST(utf8rchr, null_terminator) {
  ASSERT_EQ(data + 104, utf8rchr(data, '\0'));
}

UTF8_TEST(utf8rchr, 0x20) { ASSERT_EQ(data + 90, utf8rchr(data, 0x20)); }

UTF8_TEST(utf8rchr, overrun) {
  const char ascii[] = "Hello\0Hello ";
  ASSERT_EQ(4, utf8rchr(ascii, 'o') - ascii);
}

UTF8_TEST(utf8rchr, underrun) {
  const char ascii[] = "Helloo";
  ASSERT_EQ(5, utf8rchr(ascii, 'o') - ascii);
}

UTF8_TEST(utf8dup, data) {
  void *const dup = utf8dup(data);
  ASSERT_TRUE(dup);
  ASSERT_EQ(53, utf8len(dup));
  free(dup);
}

UTF8_TEST(utf8dup, ascii) {
  void *const dup = utf8dup("ab");
  ASSERT_TRUE(dup);
  ASSERT_EQ(2, utf8len(dup));
  free(dup);
}

UTF8_TEST(utf8dup, empty) {
  void *const dup = utf8dup("");
  ASSERT_TRUE(dup);
  ASSERT_EQ(0, utf8len(dup));
  free(dup);
}

UTF8_TEST(utf8ndup, ascii) {
  void *const dup = utf8ndup("1234567890", 4);
  ASSERT_TRUE(dup);
  ASSERT_EQ(4, utf8len(dup));
  free(dup);
}

UTF8_TEST(utf8ndup, ascii_larger) {
  void *const dup = utf8ndup("1234567890", 100);
  ASSERT_TRUE(dup);
  ASSERT_EQ(10, utf8len(dup));
  free(dup);
}

static utf8_int8_t *allocate_from_buffer(utf8_int8_t *user_data, size_t n) {
  (void)n;
  return user_data;
}

UTF8_TEST(utf8dup_ex, ascii) {
  char user_data[1024];
  void *const dup = utf8dup_ex("1234567890", allocate_from_buffer, user_data);
  ASSERT_TRUE(dup);
  ASSERT_EQ(dup, user_data);
  ASSERT_EQ(10, utf8len(dup));
}

UTF8_TEST(utf8ndup_ex, ascii) {
  char user_data[1024];
  void *const dup =
      utf8ndup_ex("1234567890", 4, allocate_from_buffer, user_data);
  ASSERT_TRUE(dup);
  ASSERT_EQ(dup, user_data);
  ASSERT_EQ(4, utf8len(dup));
}

UTF8_TEST(utf8size, data) { ASSERT_EQ(105, utf8size(data)); }

UTF8_TEST(utf8size, ascii) { ASSERT_EQ(3, utf8size("ab")); }

UTF8_TEST(utf8size, empty) { ASSERT_EQ(1, utf8size("")); }

UTF8_TEST(utf8size_lazy, data) { ASSERT_EQ(104, utf8size_lazy(data)); }

UTF8_TEST(utf8size_lazy, ascii) { ASSERT_EQ(2, utf8size_lazy("ab")); }

UTF8_TEST(utf8size_lazy, empty) { ASSERT_EQ(0, utf8size_lazy("")); }

UTF8_TEST(utf8nsize_lazy, data) { ASSERT_EQ(50, utf8nsize_lazy(data, 50)); }

UTF8_TEST(utf8nsize_lazy, ascii) { ASSERT_EQ(2, utf8nsize_lazy("ab", 50)); }

UTF8_TEST(utf8nsize_lazy, empty) { ASSERT_EQ(0, utf8nsize_lazy("", 50)); }

UTF8_TEST(utf8valid, a) {
  char invalid[6];

  invalid[0] = '\xf0';
  invalid[1] = '\x8f';
  invalid[2] = '\xbf';
  invalid[3] = '\xbf';
  invalid[4] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, b) {
  char invalid[6];

  invalid[0] = '\xf1';
  invalid[1] = '\x3f';
  invalid[2] = '\xbf';
  invalid[3] = '\xbf';
  invalid[4] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, c) {
  char invalid[6];

  invalid[0] = '\xf1';
  invalid[1] = '\xbf';
  invalid[2] = '\x3f';
  invalid[3] = '\xbf';
  invalid[4] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, d) {
  char invalid[6];

  invalid[0] = '\xf1';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';
  invalid[3] = '\x3f';
  invalid[4] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, e) {
  char invalid[6];

  invalid[0] = '\xe0';
  invalid[1] = '\x9f';
  invalid[2] = '\xbf';
  invalid[3] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, f) {
  char invalid[6];

  invalid[0] = '\xef';
  invalid[1] = '\x3f';
  invalid[2] = '\xbf';
  invalid[3] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, g) {
  char invalid[6];

  invalid[0] = '\xef';
  invalid[1] = '\xbf';
  invalid[2] = '\x3f';
  invalid[3] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, h) {
  char invalid[6];

  invalid[0] = '\xc1';
  invalid[1] = '\xbf';
  invalid[2] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, i) {
  char invalid[6];

  invalid[0] = '\xdf';
  invalid[1] = '\x3f';
  invalid[2] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, j) {
  char invalid[6];

  invalid[0] = '\x80';
  invalid[1] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, k) {
  char invalid[6];

  invalid[0] = '\xf8';
  invalid[1] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, l) {
  char invalid[6];

  invalid[0] = '\xf1';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';
  invalid[3] = '\xbf';
  invalid[4] = '\xbf';
  invalid[5] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, m) {
  char invalid[6];

  invalid[0] = '\xef';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';
  invalid[3] = '\xbf';
  invalid[4] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, n) {
  char invalid[6];

  invalid[0] = '\xdf';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';
  invalid[3] = '\0';

  ASSERT_EQ(invalid, utf8valid(invalid));
}

UTF8_TEST(utf8valid, data) { ASSERT_EQ(NULL, utf8valid(data)); }

UTF8_TEST(utf8valid, ascii) { ASSERT_EQ(NULL, utf8valid("ab")); }

UTF8_TEST(utf8valid, empty) { ASSERT_EQ(NULL, utf8valid("")); }

UTF8_TEST(utf8nvalid, a) {
  char valid[3];

  const char *invalid = valid;
  const size_t invalid_size = 1;

  valid[0] = '\xc2';
  valid[1] = '\x80';
  valid[2] = '\0';

  ASSERT_EQ(invalid, utf8nvalid(valid, invalid_size));
}

UTF8_TEST(utf8nvalid, b) {
  char valid[4];

  const char *invalid = valid;
  const size_t invalid_size = 2;

  valid[0] = '\xe0';
  valid[1] = '\x80';
  valid[2] = '\x80';
  valid[3] = '\0';

  ASSERT_EQ(invalid, utf8nvalid(valid, invalid_size));
}

UTF8_TEST(utf8nvalid, c) {
  char valid[5];

  const char *invalid = valid;
  const size_t invalid_size = 3;

  valid[0] = '\xf0';
  valid[1] = '\x80';
  valid[2] = '\x80';
  valid[3] = '\x80';
  valid[4] = '\0';
  ASSERT_EQ(invalid, utf8nvalid(valid, invalid_size));
}

UTF8_TEST(utf8nvalid, data) { ASSERT_EQ(NULL, utf8nvalid(data, 105)); }

UTF8_TEST(utf8nvalid, ascii) { ASSERT_EQ(NULL, utf8nvalid("ab", 3)); }

UTF8_TEST(utf8nvalid, empty) { ASSERT_EQ(NULL, utf8nvalid("", 1)); }

UTF8_TEST(utf8ncat, ascii_cat_data) {
  char cat[512] = {'\0'};
  cat[0] = 'a';
  cat[1] = '\0';
  ASSERT_EQ(2, utf8len(utf8ncat(cat, data, 2)));
}

UTF8_TEST(utf8ncat, cat_data) {
  char cat[512] = {'\0'};
  ASSERT_EQ(53, utf8len(utf8ncat(cat, data, 40000)));
}

UTF8_TEST(utf8ncat, bad_cat) {
  char cat[512] = {'\0'};
  ASSERT_EQ(cat, utf8valid(utf8ncat(cat, data, 1)));
}

UTF8_TEST(utf8ncat, zero_n) {
  char cat[512] = {'\0'};
  ASSERT_EQ(NULL, utf8valid(utf8ncat(cat, data, 0)));
}

UTF8_TEST(utf8ncmp, lt_large) { ASSERT_LT(0, utf8ncmp(data, lt, 4000)); }

UTF8_TEST(utf8ncmp, lt_small) { ASSERT_EQ(0, utf8ncmp(data, lt, 7)); }

UTF8_TEST(utf8ncmp, eq_large) { ASSERT_EQ(0, utf8ncmp(data, data, 4000)); }

UTF8_TEST(utf8ncmp, eq_small) { ASSERT_EQ(0, utf8ncmp(data, data, 7)); }

UTF8_TEST(utf8ncmp, gt_large) { ASSERT_GT(0, utf8ncmp(data, gt, 4000)); }

UTF8_TEST(utf8ncmp, gt_small) { ASSERT_EQ(0, utf8ncmp(data, gt, 7)); }

UTF8_TEST(utf8ncpy, data_null_terminated) {
  char cpy[512] = {'\0'};
  ASSERT_EQ('\0', *((char *)utf8ncpy(cpy, data, 106) + 105));
}

UTF8_TEST(utf8ncpy, data) {
  char cpy[512] = {'\0'};
  ASSERT_EQ(53, utf8len(utf8ncpy(cpy, data, 105)));
}

UTF8_TEST(utf8ncpy, check_no_buffer_overflow) {
  utf8_int32_t i;
  char buffer[11] = {0xdd, 0xdd, 0xdd, 0xdd, 0xdd, 0xdd,
                     0xdd, 0xdd, 0xdd, 0xdd, 0xdd};
  ASSERT_EQ(buffer, utf8ncpy(buffer, "foo", 10));

  ASSERT_EQ('f', buffer[0]);
  ASSERT_EQ('o', buffer[1]);
  ASSERT_EQ('o', buffer[2]);

  for (i = 3; 10 != i; i++) {
    ASSERT_EQ(0, buffer[i]);
  }

  ASSERT_EQ(0xddu, (unsigned char)buffer[10]);
}

UTF8_TEST(utf8ncpy, check_no_n_overflow) {
  char buffer[4] = {1, 2, 3, 4};
  ASSERT_EQ(buffer, utf8ncpy(buffer, "foo", 2));

  ASSERT_EQ('f', buffer[0]);
  ASSERT_EQ('o', buffer[1]);
  ASSERT_EQ(3, buffer[2]);
  ASSERT_EQ(4, buffer[3]);
}

UTF8_TEST(utf8ncpy, empty_src) {
  /* The copy must not look at the byte before dst. */
  char buffer[3] = {1, 2, 3};
  ASSERT_EQ(buffer, utf8ncpy(buffer, "", 3));

  ASSERT_EQ(0, buffer[0]);
  ASSERT_EQ(0, buffer[1]);
  ASSERT_EQ(0, buffer[2]);
}

UTF8_TEST(utf8ncpy, truncated_copy_valid) {
  char cpy1[32] = {'\0'};
  char cpy2[3] = {'\0'};
  char cpy3[1] = {'\0'};

  utf8ncpy(cpy1, data, 32);
  ASSERT_EQ(NULL, utf8valid(cpy1));

  utf8ncpy(cpy2, data, 3);
  ASSERT_EQ(NULL, utf8valid(cpy2));

  utf8ncpy(cpy3, data, 1);
  ASSERT_EQ(NULL, utf8valid(cpy3));
}

UTF8_TEST(utf8ncpy, truncated_copy_null_terminated) {
  char cpy1[32] = {'\0'};
  char cpy2[2] = {'\0'};
  char cpy3[3] = {'\0'};

  utf8ncpy(cpy1, data, 32);
  ASSERT_EQ('\0', cpy1[31]);

  utf8ncpy(cpy2, data, 2);
  ASSERT_EQ('\0', cpy2[0]);

  utf8ncpy(cpy3, data, 3);
  ASSERT_EQ('\0', cpy3[2]);
}

UTF8_TEST(utf8pbrk, pbrk) { ASSERT_EQ(data + 8, utf8pbrk(data, pbrk)); }

UTF8_TEST(utf8pbrk, data) { ASSERT_EQ(data, utf8pbrk(data, data)); }

UTF8_TEST(utf8casecmp, ascii) { ASSERT_EQ(0, utf8casecmp(ascii1, ascii2)); }
UTF8_TEST(utf8casecmp, latin_upvslow) {
  ASSERT_EQ(0, utf8casecmp(lowersStr, uppersStr));
}
UTF8_TEST(utf8casecmp, latin_lowvsup) {
  ASSERT_EQ(0, utf8casecmp(uppersStr, lowersStr));
}

UTF8_TEST(utf8casecmp, allascii) {
  ASSERT_EQ(0, utf8casecmp(allascii1, allascii2));
}

UTF8_TEST(utf8casecmp, data_lt) { ASSERT_LT(0, utf8casecmp(data, lt)); }

UTF8_TEST(utf8casecmp, data_eq) { ASSERT_EQ(0, utf8casecmp(data, data)); }

UTF8_TEST(utf8casecmp, data_gt) { ASSERT_GT(0, utf8casecmp(data, gt)); }

UTF8_TEST(utf8ncasecmp, lt_large) { ASSERT_LT(0, utf8ncasecmp(data, lt, 4000)); }

UTF8_TEST(utf8ncasecmp, lt_small) { ASSERT_EQ(0, utf8ncasecmp(data, lt, 7)); }

UTF8_TEST(utf8ncasecmp, eq_large) { ASSERT_EQ(0, utf8ncasecmp(data, data, 4000)); }

UTF8_TEST(utf8ncasecmp, eq_small) { ASSERT_EQ(0, utf8ncasecmp(data, data, 7)); }

UTF8_TEST(utf8ncasecmp, gt_large) { ASSERT_GT(0, utf8ncasecmp(data, gt, 4000)); }

UTF8_TEST(utf8ncasecmp, gt_small) { ASSERT_EQ(0, utf8ncasecmp(data, gt, 7)); }

UTF8_TEST(utf8ncasecmp, truncated_codepoint) {
  /* n stops inside a codepoint, but the bytes that are compared differ */
  ASSERT_LT(0, utf8ncasecmp("\xce\xa9", "\xc3\xa9", 1));
  ASSERT_GT(0, utf8ncasecmp("\xe3\x81\x82", "\xe4\xb8\xad", 2));
  ASSERT_GT(0, utf8ncasecmp("\xf0\x9f\x98\x80", "\xf0\x9f\x99\x82", 3));
  ASSERT_EQ(0, utf8ncasecmp("\xe4\xb8\xad", "\xe4\xb8\x81", 2));
}

UTF8_TEST(utf8ncasecmp, ascii) { ASSERT_EQ(0, utf8ncasecmp(ascii1, ascii2, 4)); }
UTF8_TEST(utf8ncasecmp, latin_upvslow) {
  ASSERT_EQ(0, utf8ncasecmp(lowersStr, uppersStr, 120));
}
UTF8_TEST(utf8ncasecmp, latin_lowvsup) {
  ASSERT_EQ(0, utf8ncasecmp(uppersStr, lowersStr, 120));
}

UTF8_TEST(utf8ncasecmp, basic_ascii) {
  ASSERT_EQ(-15, utf8ncasecmp(".gdoc", ".GSHeeT", 5));
  ASSERT_EQ(-4, utf8ncasecmp(".gsheet", ".gSLiDe", 7));

#ifndef _MSC_VER
  ASSERT_EQ(strcasecmp(".gdoc", ".GSHeeT"),
            utf8ncasecmp(".gdoc", ".GSHeeT", 5));
  ASSERT_EQ(strcasecmp(".gsheet", ".gSLiDe"),
            utf8ncasecmp(".gsheet", ".gSLiDe", 7));
#endif
}

UTF8_TEST(utf8ncasecmp, latin_extended_a) {
	ASSERT_EQ(96, utf8ncasecmp("Camón Romasan", "camu", 4));
}

UTF8_TEST(utf8codepoint, data) {
  utf8_int32_t codepoint;
  void *v;
  size_t expected_length = utf8len(data) - 1;
  for (v = utf8codepoint(data, &codepoint); codepoint;
       v = utf8codepoint(v, &codepoint)) {
    ASSERT_EQ(expected_length, utf8len(v));
    expected_length -= 1;
  }
}

UTF8_TEST(utf8codepoint, truncated_multibyte_no_overread) {
  utf8_int8_t s[2];
  utf8_int32_t codepoint = 0;
  const utf8_int8_t *next;
  s[0] = '\xe7';
  s[1] = '\0';
  next = utf8codepoint(s, &codepoint);
  ASSERT_TRUE(next == s + 1);
}

UTF8_TEST(utf8ncodepoint, widths_and_next_pointer) {
  static const utf8_int8_t one_byte[] = {'A'};
  static const utf8_int8_t two_byte[] = {0xc3, 0xa9};
  static const utf8_int8_t three_byte[] = {0xe2, 0x82, 0xac};
  static const utf8_int8_t four_byte[] = {0xf0, 0x9f, 0x8c, 0x8d};
  utf8_int32_t codepoint = -1;

  ASSERT_EQ(one_byte + 1,
            utf8ncodepoint(one_byte, &codepoint, sizeof(one_byte)));
  ASSERT_EQ('A', codepoint);
  ASSERT_EQ(two_byte + 2,
            utf8ncodepoint(two_byte, &codepoint, sizeof(two_byte)));
  ASSERT_EQ(0xe9, codepoint);
  ASSERT_EQ(three_byte + 3,
            utf8ncodepoint(three_byte, &codepoint, sizeof(three_byte)));
  ASSERT_EQ(0x20ac, codepoint);
  ASSERT_EQ(four_byte + 4,
            utf8ncodepoint(four_byte, &codepoint, sizeof(four_byte)));
  ASSERT_EQ(0x1f30d, codepoint);
}

UTF8_TEST(utf8ncodepoint, zero_and_truncated_bounds) {
  static const utf8_int8_t two_byte[] = {0xc3, 0xa9};
  static const utf8_int8_t three_byte[] = {0xe2, 0x82, 0xac};
  static const utf8_int8_t four_byte[] = {0xf0, 0x9f, 0x8c, 0x8d};
  utf8_int32_t codepoint = 0x1234;

  ASSERT_EQ((void *)0, utf8ncodepoint(two_byte, &codepoint, 0));
  ASSERT_EQ(0x1234, codepoint);
  ASSERT_EQ((void *)0, utf8ncodepoint(two_byte, &codepoint, 1));
  ASSERT_EQ(0x1234, codepoint);
  ASSERT_EQ((void *)0, utf8ncodepoint(three_byte, &codepoint, 2));
  ASSERT_EQ(0x1234, codepoint);
  ASSERT_EQ((void *)0, utf8ncodepoint(four_byte, &codepoint, 3));
  ASSERT_EQ(0x1234, codepoint);
}

UTF8_TEST(utf8ncodepoint, rejects_invalid_scalars) {
  static const utf8_int8_t invalid_lead[] = {0xc0, 0xaf};
  static const utf8_int8_t invalid_continuation[] = {0xe2, 0x28, 0xac};
  static const utf8_int8_t surrogate[] = {0xed, 0xa0, 0x80};
  static const utf8_int8_t out_of_range[] = {0xf4, 0x90, 0x80, 0x80};
  utf8_int32_t codepoint = 0x1234;

  ASSERT_EQ((void *)0,
            utf8ncodepoint(invalid_lead, &codepoint, sizeof(invalid_lead)));
  ASSERT_EQ(0x1234, codepoint);
  ASSERT_EQ((void *)0, utf8ncodepoint(invalid_continuation, &codepoint,
                                     sizeof(invalid_continuation)));
  ASSERT_EQ(0x1234, codepoint);
  ASSERT_EQ((void *)0,
            utf8ncodepoint(surrogate, &codepoint, sizeof(surrogate)));
  ASSERT_EQ(0x1234, codepoint);
  ASSERT_EQ((void *)0,
            utf8ncodepoint(out_of_range, &codepoint, sizeof(out_of_range)));
  ASSERT_EQ(0x1234, codepoint);
}

UTF8_TEST(utf8ncodepoint, embedded_nul) {
  static const utf8_int8_t embedded_nul[] = {'\0', 'A'};
  utf8_int32_t codepoint = -1;
  const utf8_int8_t *next;

  next = utf8ncodepoint(embedded_nul, &codepoint, sizeof(embedded_nul));
  ASSERT_EQ(embedded_nul + 1, next);
  ASSERT_EQ(0, codepoint);
  next = utf8ncodepoint(next, &codepoint, 1);
  ASSERT_EQ(embedded_nul + 2, next);
  ASSERT_EQ('A', codepoint);
}

UTF8_TEST(utf8lwr, truncated_multibyte_no_overread) {
  utf8_int8_t s[2];
  s[0] = '\xe7';
  s[1] = '\0';
  utf8lwr(s);
  ASSERT_EQ('\0', s[1]);
}

UTF8_TEST(utf8codepointcalcsize, data) {
  const char *v;
  // No -1 here since we start at the beginning
  size_t expected_length = utf8len(data);
  for (v = data; *v; v += utf8codepointcalcsize(v)) {
    ASSERT_EQ(expected_length, utf8len(v));
    expected_length -= 1;
  }
}

UTF8_TEST(utf8codepointsize, size_1) { ASSERT_EQ(1, utf8codepointsize('A')); }

UTF8_TEST(utf8codepointsize, size_4) { ASSERT_EQ(4, utf8codepointsize(0x20C78)); }

UTF8_TEST(utf8codepointvisualwidth, null) {
  ASSERT_EQ(0, utf8codepointvisualwidth(0));
}

UTF8_TEST(utf8codepointvisualwidth, ascii) {
  ASSERT_EQ(1, utf8codepointvisualwidth('A'));
}

UTF8_TEST(utf8codepointvisualwidth, control) {
  ASSERT_EQ(-1, utf8codepointvisualwidth(0x01));
  ASSERT_EQ(-1, utf8codepointvisualwidth(0x7f));
  ASSERT_EQ(-1, utf8codepointvisualwidth(0x9f));
}

UTF8_TEST(utf8codepointvisualwidth, bidi_controls) {
  ASSERT_EQ(0, utf8codepointvisualwidth(0x061c)); /* Arabic letter mark */
  ASSERT_EQ(0, utf8codepointvisualwidth(0x2066)); /* Left-to-right isolate */
  ASSERT_EQ(0, utf8codepointvisualwidth(0x2067)); /* Right-to-left isolate */
  ASSERT_EQ(0, utf8codepointvisualwidth(0x2068)); /* First strong isolate */
  ASSERT_EQ(0, utf8codepointvisualwidth(0x2069)); /* Pop directional isolate */
}

UTF8_TEST(utf8codepointvisualwidth, zero_width) {
  struct ZeroWidthRange {
    utf8_int32_t first;
    utf8_int32_t last;
  };
  static const struct ZeroWidthRange zero_width_ranges[] = {
      {0x0300, 0x036f},
      {0x0483, 0x0486},
      {0x0488, 0x0489},
      {0x0591, 0x05bd},
      {0x05bf, 0x05bf},
      {0x05c1, 0x05c2},
      {0x05c4, 0x05c5},
      {0x05c7, 0x05c7},
      {0x0600, 0x0603},
      {0x0610, 0x0615},
      {0x064b, 0x065e},
      {0x0670, 0x0670},
      {0x06d6, 0x06e4},
      {0x06e7, 0x06e8},
      {0x06ea, 0x06ed},
      {0x070f, 0x070f},
      {0x0711, 0x0711},
      {0x0730, 0x074a},
      {0x07a6, 0x07b0},
      {0x07eb, 0x07f3},
      {0x0901, 0x0902},
      {0x093c, 0x093c},
      {0x0941, 0x0948},
      {0x094d, 0x094d},
      {0x0951, 0x0954},
      {0x0962, 0x0963},
      {0x0981, 0x0981},
      {0x09bc, 0x09bc},
      {0x09c1, 0x09c4},
      {0x09cd, 0x09cd},
      {0x09e2, 0x09e3},
      {0x0a01, 0x0a02},
      {0x0a3c, 0x0a3c},
      {0x0a41, 0x0a42},
      {0x0a47, 0x0a48},
      {0x0a4b, 0x0a4d},
      {0x0a70, 0x0a71},
      {0x0a81, 0x0a82},
      {0x0abc, 0x0abc},
      {0x0ac1, 0x0ac5},
      {0x0ac7, 0x0ac8},
      {0x0acd, 0x0acd},
      {0x0ae2, 0x0ae3},
      {0x0b01, 0x0b01},
      {0x0b3c, 0x0b3c},
      {0x0b3f, 0x0b3f},
      {0x0b41, 0x0b43},
      {0x0b4d, 0x0b4d},
      {0x0b56, 0x0b56},
      {0x0b82, 0x0b82},
      {0x0bc0, 0x0bc0},
      {0x0bcd, 0x0bcd},
      {0x0c3e, 0x0c40},
      {0x0c46, 0x0c48},
      {0x0c4a, 0x0c4d},
      {0x0c55, 0x0c56},
      {0x0cbc, 0x0cbc},
      {0x0cbf, 0x0cbf},
      {0x0cc6, 0x0cc6},
      {0x0ccc, 0x0ccd},
      {0x0ce2, 0x0ce3},
      {0x0d41, 0x0d43},
      {0x0d4d, 0x0d4d},
      {0x0dca, 0x0dca},
      {0x0dd2, 0x0dd4},
      {0x0dd6, 0x0dd6},
      {0x0e31, 0x0e31},
      {0x0e34, 0x0e3a},
      {0x0e47, 0x0e4e},
      {0x0eb1, 0x0eb1},
      {0x0eb4, 0x0eb9},
      {0x0ebb, 0x0ebc},
      {0x0ec8, 0x0ecd},
      {0x0f18, 0x0f19},
      {0x0f35, 0x0f35},
      {0x0f37, 0x0f37},
      {0x0f39, 0x0f39},
      {0x0f71, 0x0f7e},
      {0x0f80, 0x0f84},
      {0x0f86, 0x0f87},
      {0x0f90, 0x0f97},
      {0x0f99, 0x0fbc},
      {0x0fc6, 0x0fc6},
      {0x102d, 0x1030},
      {0x1032, 0x1032},
      {0x1036, 0x1037},
      {0x1039, 0x1039},
      {0x1058, 0x1059},
      {0x1160, 0x11ff},
      {0x135f, 0x135f},
      {0x1712, 0x1714},
      {0x1732, 0x1734},
      {0x1752, 0x1753},
      {0x1772, 0x1773},
      {0x17b4, 0x17b5},
      {0x17b7, 0x17bd},
      {0x17c6, 0x17c6},
      {0x17c9, 0x17d3},
      {0x17dd, 0x17dd},
      {0x180b, 0x180d},
      {0x18a9, 0x18a9},
      {0x1920, 0x1922},
      {0x1927, 0x1928},
      {0x1932, 0x1932},
      {0x1939, 0x193b},
      {0x1a17, 0x1a18},
      {0x1b00, 0x1b03},
      {0x1b34, 0x1b34},
      {0x1b36, 0x1b3a},
      {0x1b3c, 0x1b3c},
      {0x1b42, 0x1b42},
      {0x1b6b, 0x1b73},
      {0x1dc0, 0x1dca},
      {0x1dfe, 0x1dff},
      {0x200b, 0x200f},
      {0x202a, 0x202e},
      {0x2060, 0x2063},
      {0x206a, 0x206f},
      {0x20d0, 0x20ef},
      {0x302a, 0x302f},
      {0x3099, 0x309a},
      {0xa806, 0xa806},
      {0xa80b, 0xa80b},
      {0xa825, 0xa826},
      {0xfb1e, 0xfb1e},
      {0xfe00, 0xfe0f},
      {0xfe20, 0xfe23},
      {0xfeff, 0xfeff},
      {0xfff9, 0xfffb},
      {0x10a01, 0x10a03},
      {0x10a05, 0x10a06},
      {0x10a0c, 0x10a0f},
      {0x10a38, 0x10a3a},
      {0x10a3f, 0x10a3f},
      {0x16fe4, 0x16fe4},
      {0x1d167, 0x1d169},
      {0x1d173, 0x1d182},
      {0x1d185, 0x1d18b},
      {0x1d1aa, 0x1d1ad},
      {0x1d242, 0x1d244},
      {0xe0001, 0xe0001},
      {0xe0020, 0xe007f},
      {0xe0100, 0xe01ef},
  };
  size_t range;
  utf8_int32_t chr;

  for (range = 0;
       range < sizeof(zero_width_ranges) / sizeof(zero_width_ranges[0]);
       range++) {
    for (chr = zero_width_ranges[range].first;
         chr <= zero_width_ranges[range].last; chr++) {
      ASSERT_EQ(0, utf8codepointvisualwidth(chr));
    }
  }
}

UTF8_TEST(utf8codepointvisualwidth, wide) {
  ASSERT_EQ(2, utf8codepointvisualwidth(0x4E00));
  ASSERT_EQ(2, utf8codepointvisualwidth(0xAC00));
  ASSERT_EQ(2, utf8codepointvisualwidth(0xFF01));
  ASSERT_EQ(2, utf8codepointvisualwidth(0x20000));
}

UTF8_TEST(utf8codepointvisualwidth, emoji) {
  ASSERT_EQ(2, utf8codepointvisualwidth(0x231a));  /* Watch */
  ASSERT_EQ(2, utf8codepointvisualwidth(0x2705));  /* Check mark button */
  ASSERT_EQ(2, utf8codepointvisualwidth(0x1f44d)); /* Thumbs up */
  ASSERT_EQ(2, utf8codepointvisualwidth(0x1f600)); /* Grinning face */
  ASSERT_EQ(2, utf8codepointvisualwidth(0x1f680)); /* Rocket */
  ASSERT_EQ(2, utf8codepointvisualwidth(0x1f980)); /* Crab */

  /* These are shown as text by default, and take one column. */
  ASSERT_EQ(1, utf8codepointvisualwidth(0x2713));  /* Check mark */
  ASSERT_EQ(1, utf8codepointvisualwidth(0x2764));  /* Heavy black heart */
  ASSERT_EQ(1, utf8codepointvisualwidth(0x1f1e6)); /* Regional indicator A */
  ASSERT_EQ(1, utf8codepointvisualwidth(0x1f321)); /* Thermometer */
}

UTF8_TEST(utf8codepointvisualwidth, wide_ranges) {
  struct WideRange {
    utf8_int32_t first;
    utf8_int32_t last;
  };
  static const struct WideRange wide_ranges[] = {
      {0x1100, 0x115f},
      {0x231a, 0x231b},
      {0x2329, 0x2329},
      {0x232a, 0x232a},
      {0x23e9, 0x23ec},
      {0x23f0, 0x23f0},
      {0x23f3, 0x23f3},
      {0x25fd, 0x25fe},
      {0x2614, 0x2615},
      {0x2630, 0x2637},
      {0x2648, 0x2653},
      {0x267f, 0x267f},
      {0x268a, 0x268f},
      {0x2693, 0x2693},
      {0x26a1, 0x26a1},
      {0x26aa, 0x26ab},
      {0x26bd, 0x26be},
      {0x26c4, 0x26c5},
      {0x26ce, 0x26ce},
      {0x26d4, 0x26d4},
      {0x26ea, 0x26ea},
      {0x26f2, 0x26f3},
      {0x26f5, 0x26f5},
      {0x26fa, 0x26fa},
      {0x26fd, 0x26fd},
      {0x2705, 0x2705},
      {0x270a, 0x270b},
      {0x2728, 0x2728},
      {0x274c, 0x274c},
      {0x274e, 0x274e},
      {0x2753, 0x2755},
      {0x2757, 0x2757},
      {0x2795, 0x2797},
      {0x27b0, 0x27b0},
      {0x27bf, 0x27bf},
      {0x2b1b, 0x2b1c},
      {0x2b50, 0x2b50},
      {0x2b55, 0x2b55},
      {0x2e80, 0x3029},
      {0x3030, 0x303e},
      {0x3040, 0x3098},
      {0x309b, 0xa4cf},
      {0xa960, 0xa97c},
      {0xac00, 0xd7a3},
      {0xf900, 0xfaff},
      {0xfe10, 0xfe19},
      {0xfe30, 0xfe6f},
      {0xff00, 0xff60},
      {0xffe0, 0xffe6},
      {0x16fe0, 0x16fe3},
      {0x16ff0, 0x16ff6},
      {0x17000, 0x18cda},
      {0x18cff, 0x18d20},
      {0x18d80, 0x18df2},
      {0x18e00, 0x19191},
      {0x191a0, 0x191d2},
      {0x1aff0, 0x1aff3},
      {0x1aff5, 0x1affb},
      {0x1affd, 0x1affe},
      {0x1b000, 0x1b128},
      {0x1b132, 0x1b132},
      {0x1b150, 0x1b152},
      {0x1b155, 0x1b155},
      {0x1b164, 0x1b168},
      {0x1b170, 0x1b2fb},
      {0x1d300, 0x1d356},
      {0x1d360, 0x1d376},
      {0x1f004, 0x1f004},
      {0x1f0cf, 0x1f0cf},
      {0x1f18e, 0x1f18e},
      {0x1f191, 0x1f19a},
      {0x1f1ae, 0x1f1ae},
      {0x1f200, 0x1f202},
      {0x1f210, 0x1f23b},
      {0x1f240, 0x1f248},
      {0x1f250, 0x1f251},
      {0x1f260, 0x1f265},
      {0x1f300, 0x1f320},
      {0x1f32d, 0x1f335},
      {0x1f337, 0x1f37c},
      {0x1f37e, 0x1f393},
      {0x1f3a0, 0x1f3ca},
      {0x1f3cf, 0x1f3d3},
      {0x1f3e0, 0x1f3f0},
      {0x1f3f4, 0x1f3f4},
      {0x1f3f8, 0x1f43e},
      {0x1f440, 0x1f440},
      {0x1f442, 0x1f4fc},
      {0x1f4ff, 0x1f53d},
      {0x1f54b, 0x1f54e},
      {0x1f550, 0x1f567},
      {0x1f57a, 0x1f57a},
      {0x1f595, 0x1f596},
      {0x1f5a4, 0x1f5a4},
      {0x1f5fb, 0x1f64f},
      {0x1f680, 0x1f6c5},
      {0x1f6cc, 0x1f6cc},
      {0x1f6d0, 0x1f6d2},
      {0x1f6d5, 0x1f6d9},
      {0x1f6dc, 0x1f6df},
      {0x1f6eb, 0x1f6ec},
      {0x1f6f4, 0x1f6fc},
      {0x1f7da, 0x1f7da},
      {0x1f7e0, 0x1f7eb},
      {0x1f7f0, 0x1f7f0},
      {0x1f90c, 0x1f93a},
      {0x1f93c, 0x1f945},
      {0x1f947, 0x1f9ff},
      {0x1fa70, 0x1fa7c},
      {0x1fa80, 0x1fac6},
      {0x1fac8, 0x1fac8},
      {0x1facc, 0x1fadd},
      {0x1fadf, 0x1faeb},
      {0x1faef, 0x1fafa},
      {0x20000, 0x2fffd},
      {0x30000, 0x3fffd},
  };
  size_t range;
  utf8_int32_t chr;

  for (range = 0; range < sizeof(wide_ranges) / sizeof(wide_ranges[0]);
       range++) {
    for (chr = wide_ranges[range].first; chr <= wide_ranges[range].last;
         chr++) {
      ASSERT_EQ(2, utf8codepointvisualwidth(chr));
    }
  }
}

UTF8_TEST(utf8catcodepoint, data) {
  char buffer[129];
  char *p = buffer;
  long cp;
  int i;
  memset(buffer, 0, 129);
  for (i = 0; i < 128; i++) {
    cp = (i % 2 == 0 ? 'A' : 0x20C78);
    p = utf8catcodepoint(p, cp, 128 - (p - buffer));
    if (!p) {
      break;
    }
  }
  ASSERT_EQ(51, utf8len(buffer));
}

UTF8_TEST(utf8islower, upper) {
  utf8_int32_t i;

  for (i = 0; 0 != lowupPairs[i].lower; i++) {
    ASSERT_EQ(0, utf8islower(lowupPairs[i].upper));
  }
}

UTF8_TEST(utf8islower, lower) {
  utf8_int32_t i;

  for (i = 0; 0 != lowupPairs[i].lower; i++) {
    ASSERT_EQ(1, utf8islower(lowupPairs[i].lower));
  }
}

UTF8_TEST(utf8isupper, upper) {
  utf8_int32_t i;

  for (i = 0; 0 != lowupPairs[i].lower; i++) {
    ASSERT_EQ(1, utf8isupper(lowupPairs[i].upper));
  }
}

UTF8_TEST(utf8isupper, lower) {
  utf8_int32_t i;

  for (i = 0; 0 != lowupPairs[i].lower; i++) {
    ASSERT_EQ(0, utf8isupper(lowupPairs[i].lower));
  }
}

UTF8_TEST(case_mapping, preserves_encoded_size) {
  utf8_int32_t i;

  for (i = 0; 0 != lowupPairs[i].lower; i++) {
    ASSERT_EQ(utf8codepointsize(lowupPairs[i].lower),
              utf8codepointsize(lowupPairs[i].upper));
  }
}

UTF8_TEST(case_mapping, cyrillic_palochka_block) {
  /* U+04C0 PALOCHKA pairs with U+04CF, and U+04C1..U+04CE use odd codepoints
     for uppercase and even codepoints for lowercase, unlike the surrounding
     Cyrillic blocks. */
  utf8_int32_t cp;
  char str[3];

  ASSERT_EQ(0x04cf, utf8lwrcodepoint(0x04c0));
  ASSERT_EQ(0x04c0, utf8uprcodepoint(0x04cf));

  for (cp = 0x04c1; cp <= 0x04ce; cp += 2) {
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp));
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp + 1));
    ASSERT_EQ(cp, utf8uprcodepoint(cp + 1));
    ASSERT_EQ(cp, utf8uprcodepoint(cp));
  }

  /* Neighbouring even/odd ranges must be unaffected. */
  ASSERT_EQ(0x04bf, utf8lwrcodepoint(0x04be));
  ASSERT_EQ(0x04d1, utf8lwrcodepoint(0x04d0));
  ASSERT_EQ(0x04d0, utf8uprcodepoint(0x04d1));

  /* U+04C2 is already lowercase, so utf8lwr must leave it alone. */
  str[0] = '\xd3';
  str[1] = '\x82';
  str[2] = '\0';
  utf8lwr(str);
  ASSERT_EQ(0, strcmp(str, "\xd3\x82"));

  ASSERT_EQ(0, utf8casecmp("\xd3\x81", "\xd3\x82"));
  ASSERT_EQ(0, utf8casecmp("\xd3\x80", "\xd3\x8f"));
}

UTF8_TEST(utf8lwr, ascii) {
  size_t sz;
  char *str;
  sz = strlen(ascii1);
  str = (char *)malloc(sz + 1);
  memcpy(str, ascii1, sz + 1);
  utf8lwr(str);
  ASSERT_EQ(0, strcmp(str, "i like goats yarhar."));
  free(str);
}

UTF8_TEST(utf8lwr, latin_lower) {
  size_t sz;
  void *str;
  sz = utf8size(lowersStr);
  str = malloc(sz);
  memcpy(str, lowersStr, sz);
  utf8lwr(str);
  ASSERT_EQ(0, utf8cmp(str, lowersStr));
  free(str);
}

UTF8_TEST(utf8lwr, latin_upper) {
  size_t sz;
  void *str;
  sz = utf8size(uppersStr);
  str = malloc(sz);
  memcpy(str, uppersStr, sz);
  utf8lwr(str);
  ASSERT_EQ(0, utf8cmp(str, lowersStr));
  free(str);
}

UTF8_TEST(utf8upr, ascii) {
  size_t sz;
  char *str;
  sz = strlen(ascii1);
  str = (char *)malloc(sz + 1);
  memcpy(str, ascii1, sz + 1);
  utf8upr(str);
  ASSERT_EQ(0, strcmp(str, "I LIKE GOATS YARHAR."));
  free(str);
}

UTF8_TEST(utf8upr, latin_lower) {
  size_t sz;
  void *str;
  sz = utf8size(lowersStr);
  str = malloc(sz);
  memcpy(str, lowersStr, sz);
  utf8upr(str);
  ASSERT_EQ(0, utf8cmp(str, uppersStr));
  free(str);
}

UTF8_TEST(utf8upr, latin_upper) {
  size_t sz;
  void *str;
  sz = utf8size(uppersStr);
  str = malloc(sz);
  memcpy(str, uppersStr, sz);
  utf8upr(str);
  ASSERT_EQ(0, utf8cmp(str, uppersStr));
  free(str);
}

UTF8_TEST(utf8lwr, shrinking_mapping_exact_fit) {
  utf8_int8_t str[4];

  /* U+2C6F lowercases to U+0250 (3 bytes -> 2 bytes); the array is sized
   * to the input exactly, and the trailing NUL must be shifted down rather
   * than left behind. */
  str[0] = 0xe2;
  str[1] = 0xb1;
  str[2] = 0xaf;
  str[3] = '\0';
  utf8lwr(str);
  ASSERT_EQ(0xc9, (unsigned char)str[0]);
  ASSERT_EQ(0x90, (unsigned char)str[1]);
  ASSERT_EQ('\0', str[2]);
}

UTF8_TEST(utf8lwr, shrinking_mapping_shifts_tail) {
  unsigned char str[16];

  /* U+2C6F lowercases to U+0250; "A" must shift down into the space the
   * third byte used to occupy. */
  memset(str, 0, sizeof(str));
  memcpy(str, "\xe2\xb1\xaf" "A", 4);
  utf8lwr((utf8_int8_t *)str);
  ASSERT_EQ(0, strcmp((char *)str, "\xc9\x90" "a"));
}

UTF8_TEST(utf8upr, shrinking_mapping_shifts_tail) {
  unsigned char str[16];

  /* U+1C80 uppercases to U+0412 (3 bytes -> 2 bytes); "a" must shift down
   * into the space the third byte used to occupy. */
  memset(str, 0, sizeof(str));
  memcpy(str, "\xe1\xb2\x80" "a", 4);
  utf8upr((utf8_int8_t *)str);
  ASSERT_EQ(0, strcmp((char *)str, "\xd0\x92" "A"));
}

UTF8_TEST(utf8lwr, shrinking_mappings_adjacent_then_ascii) {
  utf8_int8_t str[16];

  /* Two adjacent shrinking codepoints followed by ASCII: the write cursor
   * must stay behind the read cursor across both mappings and the 'A' fast
   * path must continue from the right position. */
  memset(str, 0, sizeof(str));
  memcpy(str, "\xe2\xb1\xaf" "\xe2\xb1\xaf" "A", 7); /* U+2C6F U+2C6F 'A' */
  utf8lwr(str);
  ASSERT_EQ(0, strcmp((char *)str, "\xc9\x90" "\xc9\x90" "a"));
  ASSERT_EQ('\0', str[5]);
}

UTF8_TEST(utf8upr, growing_mapping_left_unchanged) {
  utf8_int8_t str[3];

  /* U+0250 would uppercase to U+2C6F (2 bytes -> 3 bytes), which cannot be
   * done in place, so the codepoint must be left unchanged. */
  str[0] = 0xc9;
  str[1] = 0x90;
  str[2] = '\0';
  utf8upr(str);
  ASSERT_EQ(0xc9, (unsigned char)str[0]);
  ASSERT_EQ(0x90, (unsigned char)str[1]);
  ASSERT_EQ('\0', str[2]);
}

UTF8_TEST(utf8upr, mappings_apply_correct_policy_and_guard_survives) {
  /* Encode every codepoint, run both case mappings, and require (1) the
   * result matches what the scalar mapping policy predicts, terminated by
   * a NUL, and (2) the guard bytes at and after the end of the original
   * string are untouched. The guard is followed by a spare zero byte so a
   * lost terminator does not run the comparison off the end of the array. */
  utf8_int8_t buf[4 + 1 + 16 + 1];
  utf8_int32_t cp;
  size_t i;

  for (cp = 1; cp <= 0x10ffff; cp++) {
    utf8_int8_t expected[4];
    utf8_int8_t *end;
    utf8_int32_t mapped;
    size_t original_size;
    size_t expected_size;

    /* Uppercase direction. */
    memset(buf, 0xaa, sizeof(buf));
    memset(expected, 0, sizeof(expected));
    end = utf8catcodepoint(buf, cp, 4);
    *end = '\0';
    buf[sizeof(buf) - 1] = '\0';
    original_size = (size_t)(end - buf) + 1; /* length incl. terminator */

    mapped = utf8uprcodepoint(cp);
    if (mapped != cp &&
        utf8codepointsize(mapped) <= utf8codepointsize(cp)) {
      utf8catcodepoint(expected, mapped, 4);
      expected_size = utf8codepointsize(mapped);
    } else {
      utf8catcodepoint(expected, cp, 4);
      expected_size = utf8codepointsize(cp);
    }

    utf8upr(buf);
    for (i = 0; i < expected_size; i++) {
      ASSERT_EQ((unsigned char)expected[i], (unsigned char)buf[i]);
    }
    ASSERT_EQ('\0', buf[expected_size]);
    for (i = original_size; i < sizeof(buf) - 1; i++) {
      ASSERT_EQ(0xaa, (unsigned char)buf[i]);
    }
    ASSERT_EQ('\0', buf[sizeof(buf) - 1]);

    /* Lowercase direction. */
    memset(buf, 0xaa, sizeof(buf));
    memset(expected, 0, sizeof(expected));
    end = utf8catcodepoint(buf, cp, 4);
    *end = '\0';
    buf[sizeof(buf) - 1] = '\0';
    original_size = (size_t)(end - buf) + 1;

    mapped = utf8lwrcodepoint(cp);
    if (mapped != cp &&
        utf8codepointsize(mapped) <= utf8codepointsize(cp)) {
      utf8catcodepoint(expected, mapped, 4);
      expected_size = utf8codepointsize(mapped);
    } else {
      utf8catcodepoint(expected, cp, 4);
      expected_size = utf8codepointsize(cp);
    }

    utf8lwr(buf);
    for (i = 0; i < expected_size; i++) {
      ASSERT_EQ((unsigned char)expected[i], (unsigned char)buf[i]);
    }
    ASSERT_EQ('\0', buf[expected_size]);
    for (i = original_size; i < sizeof(buf) - 1; i++) {
      ASSERT_EQ(0xaa, (unsigned char)buf[i]);
    }
    ASSERT_EQ('\0', buf[sizeof(buf) - 1]);
  }
}

UTF8_TEST(utf8casecmp, basic_ascii) {
  ASSERT_EQ(-15, utf8casecmp(".gdoc", ".GSHeeT"));
  ASSERT_EQ(-4, utf8casecmp(".gsheet", ".gSLiDe"));

#ifndef _MSC_VER
  ASSERT_EQ(strcasecmp(".gdoc", ".GSHeeT"), utf8casecmp(".gdoc", ".GSHeeT"));
  ASSERT_EQ(strcasecmp(".gsheet", ".gSLiDe"),
            utf8casecmp(".gsheet", ".gSLiDe"));
#endif
}

UTF8_TEST(utf8lwrcodepoint, armenian_cherokee) {
  utf8_int32_t cp;

  for (cp = 0x0531; cp <= 0x0556; cp++) {
    ASSERT_EQ(cp + 0x30, utf8lwrcodepoint(cp));
  }
  for (cp = 0x13a0; cp <= 0x13ef; cp++) {
    ASSERT_EQ(cp + 0x97d0, utf8lwrcodepoint(cp));
  }
  for (cp = 0x13f0; cp <= 0x13f5; cp++) {
    ASSERT_EQ(cp + 8, utf8lwrcodepoint(cp));
  }

  /* Neighbours outside the mapped ranges are left alone. */
  ASSERT_EQ(0x0530, utf8lwrcodepoint(0x0530));
  ASSERT_EQ(0x0557, utf8lwrcodepoint(0x0557));
  ASSERT_EQ(0x139f, utf8lwrcodepoint(0x139f));
  ASSERT_EQ(0x13f6, utf8lwrcodepoint(0x13f6));
}

UTF8_TEST(utf8uprcodepoint, greek_final_sigma) {
  /* U+03C2 (final sigma) uppercases to U+03A3, the same as U+03C3. */
  ASSERT_EQ(0x03a3, utf8uprcodepoint(0x03c2));
  ASSERT_EQ(0x03a3, utf8uprcodepoint(0x03c3));
  ASSERT_TRUE(utf8islower(0x03c2));
  ASSERT_FALSE(utf8isupper(0x03c2));
}

UTF8_TEST(utf8upr, greek_final_sigma) {
  /* "ος" ends in final sigma; uppercasing must not leave it lowercase. */
  utf8_int8_t str[] = {'\xce', '\xbf', '\xcf', '\x82', '\0'};
  const utf8_int8_t expected[] = {'\xce', '\x9f', '\xce', '\xa3', '\0'};
  utf8upr(str);
  ASSERT_EQ(0, utf8cmp(str, expected));
}

UTF8_TEST(utf8uprcodepoint, armenian_cherokee) {
  utf8_int32_t cp;

  for (cp = 0x0561; cp <= 0x0586; cp++) {
    ASSERT_EQ(cp - 0x30, utf8uprcodepoint(cp));
  }
  for (cp = 0xab70; cp <= 0xabbf; cp++) {
    ASSERT_EQ(cp - 0x97d0, utf8uprcodepoint(cp));
  }
  for (cp = 0x13f8; cp <= 0x13fd; cp++) {
    ASSERT_EQ(cp - 8, utf8uprcodepoint(cp));
  }

  /* Neighbours outside the mapped ranges are left alone. */
  ASSERT_EQ(0x0560, utf8uprcodepoint(0x0560));
  ASSERT_EQ(0x0587, utf8uprcodepoint(0x0587));
  ASSERT_EQ(0xab6f, utf8uprcodepoint(0xab6f));
  ASSERT_EQ(0xabc0, utf8uprcodepoint(0xabc0));
  ASSERT_EQ(0x13f7, utf8uprcodepoint(0x13f7));
  ASSERT_EQ(0x13fe, utf8uprcodepoint(0x13fe));
}

UTF8_TEST(utf8lwr, armenian_cherokee) {
  /* U+0531 U+0556 U+13A0 U+13EF U+13F0 U+13F5 */
  char str[] = "\xd4\xb1\xd5\x96\xe1\x8e\xa0\xe1\x8f\xaf\xe1\x8f\xb0"
               "\xe1\x8f\xb5";
  /* U+0561 U+0586 U+AB70 U+ABBF U+13F8 U+13FD */
  const char ref[] = "\xd5\xa1\xd6\x86\xea\xad\xb0\xea\xae\xbf\xe1\x8f\xb8"
                     "\xe1\x8f\xbd";

  utf8lwr(str);

  ASSERT_EQ(0, strcmp(str, ref));
}

UTF8_TEST(utf8upr, armenian_cherokee) {
  char str[] = "\xd5\xa1\xd6\x86\xea\xad\xb0\xea\xae\xbf\xe1\x8f\xb8"
               "\xe1\x8f\xbd";
  const char ref[] =
      "\xd4\xb1\xd5\x96\xe1\x8e\xa0\xe1\x8f\xaf\xe1\x8f\xb0\xe1\x8f\xb5";

  utf8upr(str);

  ASSERT_EQ(0, strcmp(str, ref));
}

UTF8_TEST(utf8casecmp, armenian_cherokee) {
  ASSERT_EQ(0, utf8casecmp("\xd4\xb1\xd5\x96", "\xd5\xa1\xd6\x86"));
  ASSERT_EQ(0, utf8casecmp("\xe1\x8e\xa0\xe1\x8f\xb0", "\xea\xad\xb0\xe1\x8f\xb8"));
}

UTF8_TEST(utf8lwr, greek_capital_theta) {
  const char ref[] = {'\xce', '\xb8', '\xce', '\xb8', '\xce',
                      '\xb8', '\xcf', '\x91', '\0'};
  char str[] = {'\xcf', '\xb4', '\xce', '\xb8', '\xce',
                '\x98', '\xcf', '\x91', '\0'};

  utf8lwr(str);

  ASSERT_EQ(0, utf8cmp(str, ref));
}

UTF8_TEST(utf8upr, greek_capital_theta) {
  const char ref[] = {'\xcf', '\xb4', '\xce', '\x98', '\xce',
                      '\x98', '\xce', '\x98', '\0'};
  char str[] = {'\xcf', '\xb4', '\xce', '\xb8', '\xce',
                '\x98', '\xcf', '\x91', '\0'};

  utf8upr(str);

  ASSERT_EQ(0, utf8cmp(str, ref));
}

UTF8_TEST(utf8casecmp, greek_capital_theta) {
  const char ref[] = {'\xcf', '\xb4', '\xce', '\x98', '\xce',
                      '\x98', '\xce', '\x98', '\0'};
  char str[] = {'\xcf', '\xb4', '\xce', '\xb8', '\xce',
                '\x98', '\xcf', '\x91', '\0'};

  ASSERT_EQ(0, utf8casecmp(ref, str));
}

UTF8_TEST(utf8ncasecmp, greek_capital_theta) {
  const char ref[] = {'\xcf', '\xb4', '\xce', '\x98', '\xce',
                      '\x98', '\xce', '\x98', '\0'};
  char str[] = {'\xcf', '\xb4', '\xce', '\xb8', '\xce',
                '\x98', '\xcf', '\x91', '\0'};

  ASSERT_EQ(0, utf8ncasecmp(ref, str, 8));
}

UTF8_TEST(utf8rcodepoint, ascii) {
  utf8_int32_t codepoint;

  ASSERT_EQ(ascii1, utf8rcodepoint(ascii1 + 1, &codepoint));

  ASSERT_EQ(ascii1[1], codepoint);
}

UTF8_TEST(utf8rcodepoint, latin) {
  utf8_int32_t codepoint;

  ASSERT_EQ(data, utf8rcodepoint(data + 2, &codepoint));

  ASSERT_EQ(0x3B1, codepoint);
}

UTF8_TEST(utf8rcodepoint, truncated_multibyte_stops_at_nul) {
  /* Each lead byte is cut short by the NUL; the bytes after the NUL are not
   * part of the string and must not be decoded. */
  static const utf8_int8_t two[] = {'a', '\xc3', '\0', '\xa9'};
  static const utf8_int8_t three[] = {'a', '\xe2', '\x82', '\0', '\xac'};
  static const utf8_int8_t four[] = {'a', '\xf0', '\x9f', '\0', '\x98', '\x80'};
  static const utf8_int8_t *const strs[] = {two, three, four};
  size_t i;

  for (i = 0; i < sizeof(strs) / sizeof(strs[0]); i++) {
    utf8_int32_t expected = -1, codepoint = -1;

    utf8codepoint(strs[i] + 1, &expected);

    ASSERT_EQ(strs[i], utf8rcodepoint(strs[i] + 1, &codepoint));
    ASSERT_EQ(expected, codepoint);
  }
}

UTF8_TEST(utf8rcodepoint, truncated_multibyte_no_overread) {
  utf8_int8_t s[3];
  utf8_int32_t codepoint = -1;
  s[0] = 'a';
  s[1] = '\xf0';
  s[2] = '\0';
  ASSERT_EQ(s, utf8rcodepoint(s + 1, &codepoint));
}

UTF8_TEST(utf8makevalid, a) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xf0';
  invalid[1] = '\x8f';
  invalid[2] = '\xbf';
  invalid[3] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '\xef');
}

UTF8_TEST(utf8makevalid, b) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xf1';
  invalid[1] = '\x3f';
  invalid[2] = '\xbf';
  invalid[3] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '?');
  ASSERT_EQ(invalid[1], '?');
  ASSERT_EQ(invalid[2], '?');
  ASSERT_EQ(invalid[3], '?');
  ASSERT_EQ(invalid[4], '\0');
}

UTF8_TEST(utf8makevalid, c) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xf1';
  invalid[1] = '\xbf';
  invalid[2] = '\x3f';
  invalid[3] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '?');
  ASSERT_EQ(invalid[1], '?');
  ASSERT_EQ(invalid[2], '?');
  ASSERT_EQ(invalid[3], '?');
  ASSERT_EQ(invalid[4], '\0');
}

UTF8_TEST(utf8makevalid, d) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xf1';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';
  invalid[3] = '\x3f';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '?');
  ASSERT_EQ(invalid[1], '?');
  ASSERT_EQ(invalid[2], '?');
  ASSERT_EQ(invalid[3], '?');
  ASSERT_EQ(invalid[4], '\0');
}

UTF8_TEST(utf8makevalid, e) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xe0';
  invalid[1] = '\x9f';
  invalid[2] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '\xdf');
  ASSERT_EQ(invalid[1], '\xbf');
  ASSERT_EQ(invalid[2], '\0');
}

UTF8_TEST(utf8makevalid, f) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xef';
  invalid[1] = '\x3f';
  invalid[2] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '?');
  ASSERT_EQ(invalid[1], '?');
  ASSERT_EQ(invalid[2], '?');
  ASSERT_EQ(invalid[3], '\0');
}

UTF8_TEST(utf8makevalid, g) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xef';
  invalid[1] = '\xbf';
  invalid[2] = '\x3f';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '?');
  ASSERT_EQ(invalid[1], '?');
  ASSERT_EQ(invalid[2], '?');
  ASSERT_EQ(invalid[3], '\0');
}

UTF8_TEST(utf8makevalid, h) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xc1';
  invalid[1] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '\x7f');
  ASSERT_EQ(invalid[1], '\0');
}

UTF8_TEST(utf8makevalid, i) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xdf';
  invalid[1] = '\x3f';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '?');
  ASSERT_EQ(invalid[1], '?');
  ASSERT_EQ(invalid[2], '\0');
}

UTF8_TEST(utf8makevalid, j) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\x80';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '?');
  ASSERT_EQ(invalid[1], '\0');
}

UTF8_TEST(utf8makevalid, k) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xf8';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '?');
  ASSERT_EQ(invalid[1], '\0');
}

UTF8_TEST(utf8makevalid, l) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xf1';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';
  invalid[3] = '\xbf';
  invalid[4] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '\xf1');
  ASSERT_EQ(invalid[1], '\xbf');
  ASSERT_EQ(invalid[2], '\xbf');
  ASSERT_EQ(invalid[3], '\xbf');
  ASSERT_EQ(invalid[4], '?');
  ASSERT_EQ(invalid[5], '\0');
}

UTF8_TEST(utf8makevalid, m) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xef';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';
  invalid[3] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '\xef');
  ASSERT_EQ(invalid[1], '\xbf');
  ASSERT_EQ(invalid[2], '\xbf');
  ASSERT_EQ(invalid[3], '?');
  ASSERT_EQ(invalid[4], '\0');
}

UTF8_TEST(utf8makevalid, n) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xdf';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';

  ASSERT_EQ(0, utf8makevalid(invalid, '?'));

  ASSERT_EQ(invalid[0], '\xdf');
  ASSERT_EQ(invalid[1], '\xbf');
  ASSERT_EQ(invalid[2], '?');
  ASSERT_EQ(invalid[3], '\0');
}

UTF8_TEST(utf8makevalid, invalid_replacement) {
  char invalid[6];
  memset(invalid, 0, 6);

  invalid[0] = '\xdf';
  invalid[1] = '\xbf';
  invalid[2] = '\xbf';

  ASSERT_NE(0, utf8makevalid(invalid, 0x80));
}

UTF8_TEST(utf8makevalid, non_positive_replacement) {
  /* A negative replacement would be written as an invalid byte, and a
   * zero replacement would terminate the string at the first invalid
   * sequence. Both must be rejected without modifying the string. */
  const utf8_int32_t replacements[] = {-1, 0};
  size_t i;

  for (i = 0; i < sizeof(replacements) / sizeof(replacements[0]); i++) {
    char invalid[] = {'\xff', 'a', '\0'};

    ASSERT_NE(0, utf8makevalid(invalid, replacements[i]));
    ASSERT_EQ('\xff', invalid[0]);
    ASSERT_EQ('a', invalid[1]);
    ASSERT_EQ('\0', invalid[2]);
  }
}

UTF8_TEST(utf8makevalid, replaces_non_scalar_values) {
  const char *const inputs[] = {
      "A\xed\xa0\x80" "B", "A\xed\xbf\xbf" "B",
      "A\xf0\x8d\xa0\x80" "B", "A\xf0\x8d\xbf\xbf" "B",
      "A\xf4\x90\x80\x80" "B", "A\xf4\xbf\xbf\xbf" "B",
      "A\xf5\x80\x80\x80" "B", "A\xf7\xbf\xbf\xbf" "B"};
  const char *const expected[] = {"A???B", "A???B", "A????B", "A????B",
                                 "A????B", "A????B", "A????B", "A????B"};
  size_t i;

  for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
    char repaired[7];
    memcpy(repaired, inputs[i], strlen(inputs[i]) + 1);

    ASSERT_EQ(0, utf8makevalid(repaired, '?'));
    EXPECT_STREQ(expected[i], repaired);
  }
}

UTF8_TEST(utf8makevalid, preserves_scalar_boundaries) {
  const char valid[] = "A\x7f\xc2\x80\xdf\xbf\xe0\xa0\x80"
                       "\xed\x9f\xbf\xee\x80\x80\xef\xbf\xbf"
                       "\xf0\x90\x80\x80\xf4\x8f\xbf\xbf" "B";
  char repaired[sizeof(valid)];
  memcpy(repaired, valid, sizeof(valid));

  ASSERT_EQ(0, utf8makevalid(repaired, '?'));
  ASSERT_EQ(0, memcmp(valid, repaired, sizeof(valid)));
}

UTF8_TEST(utf8makevalid, non_scalar_followed_by_truncated_sequence) {
  char invalid[] = "\xed\xa0\x80\xf0\x9f";

  ASSERT_EQ(0, utf8makevalid(invalid, '!'));
  ASSERT_STREQ("!!!!!", invalid);
}

UTF8_TEST(utf8makevalid, valid_sequences_preserved) {
  /* Test valid ASCII, 2-byte, 3-byte, and 4-byte sequences, including
   * boundary values (U+007F, U+0080, U+07FF, U+0800, U+FFFF, U+10000, U+10FFFF).
   * Valid sequences must not be altered and utf8makevalid must return 0. */
  const char valid[] = "ASCII: Hello! "
                       "2-byte: \xc2\xa2\xdf\xbf "
                       "3-byte: \xe0\xa0\x80\xef\xbf\xbf "
                       "4-byte: \xf0\x90\x80\x80\xf0\x9f\x98\x80\xf4\x8f\xbf\xbf";
  char str[sizeof(valid)];
  memcpy(str, valid, sizeof(valid));

  ASSERT_EQ(0, utf8makevalid(str, '?'));
  ASSERT_EQ(0, memcmp(valid, str, sizeof(valid)));
}

UTF8_TEST(utf8makevalid, invalid_four_byte_lead_bytes) {
  /* Under RFC 3629, 4-byte sequences are strictly restricted to lead bytes 0xF0..0xF4.
   * Bytes 0xF5..0xFF can never start any valid UTF-8 sequence and must be rejected
   * immediately without attempting to consume continuation bytes. */
  const char *const inputs[] = {
      "\xf5", "\xf6", "\xf7", "\xf8", "\xf9", "\xfa", "\xfb", "\xfc", "\xfd", "\xfe", "\xff",
      "\xf5\x80\x80\x80", "\xf6\x80\x80\x80", "\xf7\x80\x80\x80",
      "prefix_\xf5_suffix", "prefix_\xf6\x80\x80\x80_suffix",
      "\xf5hello", "\xf6\x80world"};
  const char *const expected[] = {
      "?", "?", "?", "?", "?", "?", "?", "?", "?", "?", "?",
      "????", "????", "????",
      "prefix_?_suffix", "prefix_????_suffix",
      "?hello", "??world"};
  size_t i;

  for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
    char repaired[64];
    size_t len = strlen(inputs[i]);
    memcpy(repaired, inputs[i], len + 1);

    ASSERT_EQ(0, utf8makevalid(repaired, '?'));
    EXPECT_STREQ(expected[i], repaired);
  }
}

UTF8_TEST(utf8makevalid, invalid_four_byte_second_byte_range) {
  /* For lead byte 0xF4, the second byte is restricted to 0x80..0x8F (U+100000..U+10FFFF).
   * Second bytes 0x90..0xBF exceed the maximum Unicode code point U+10FFFF and must
   * be rejected for both complete and truncated sequences. */
  const char *const inputs[] = {
      "\xf4\x90\x80\x80", "\xf4\x90\x80", "\xf4\x90", "\xf4\x90 ",
      "\xf4\xbf\xbf\xbf", "\xf4\xbf\x80", "\xf4\xbf",
      "A\xf4\x90\x80\x80" "B", "A\xf4\xbf\xbf\xbf" "B"};
  const char *const expected[] = {
      "????", "???", "??", "?? ",
      "????", "???", "??",
      "A????B", "A????B"};
  size_t i;

  for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
    char repaired[32];
    size_t len = strlen(inputs[i]);
    memcpy(repaired, inputs[i], len + 1);

    ASSERT_EQ(0, utf8makevalid(repaired, '?'));
    EXPECT_STREQ(expected[i], repaired);
  }
}

UTF8_TEST(utf8makevalid, invalid_four_byte_continuation_bytes) {
  /* Continuation bytes in a 4-byte sequence must all have bits 10xxxxxx (0x80..0xBF).
   * ASCII or non-continuation bytes in any position must trigger replacement. */
  const char *const inputs[] = {
      "\xf1\x20\x80\x80", "\xf1\x80\x20\x80", "\xf1\x80\x80\x20",
      "\xf2?\x80\x80", "\xf2\x80?\x80", "\xf2\x80\x80?",
      "\xf3Z\x80\x80", "\xf3\x80Z\x80", "\xf3\x80\x80Z"};
  const char *const expected[] = {
      "? ??", "?? ?", "??? ",
      "????", "????", "????",
      "?Z??", "??Z?", "???Z"};
  size_t i;

  for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
    char repaired[32];
    size_t len = strlen(inputs[i]);
    memcpy(repaired, inputs[i], len + 1);

    ASSERT_EQ(0, utf8makevalid(repaired, '?'));
    EXPECT_STREQ(expected[i], repaired);
  }
}

UTF8_TEST(utf8makevalid, truncated_four_byte_sequences) {
  /* Incomplete 4-byte sequences truncated before reading all continuation bytes
   * must be replaced without buffer overread. */
  const char *const inputs[] = {
      "\xf0", "\xf0\x90", "\xf0\x90\x80",
      "\xf1", "\xf1\x80", "\xf1\x80\x80",
      "\xf2", "\xf2\x80", "\xf2\x80\x80",
      "\xf3", "\xf3\x80", "\xf3\x80\x80",
      "\xf4", "\xf4\x80", "\xf4\x80\x80",
      "test\xf0\x90", "test\xf4\x8f\xbf"};
  const char *const expected[] = {
      "?", "??", "???",
      "?", "??", "???",
      "?", "??", "???",
      "?", "??", "???",
      "?", "??", "???",
      "test??", "test???"};
  size_t i;

  for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
    char repaired[32];
    size_t len = strlen(inputs[i]);
    memcpy(repaired, inputs[i], len + 1);

    ASSERT_EQ(0, utf8makevalid(repaired, '?'));
    EXPECT_STREQ(expected[i], repaired);
  }
}

UTF8_TEST(utf8makevalid, overlong_four_byte_nul_rejected) {
  /* An overlong 4-byte encoding of U+0000 (\xf0\x80\x80\x80) must be rejected
   * rather than written as an embedded NUL byte which would prematurely terminate strings. */
  char str1[] = "A\xf0\x80\x80\x80" "B";
  char str2[] = "\xf0\x80\x80\x80";

  ASSERT_EQ(0, utf8makevalid(str1, '?'));
  EXPECT_STREQ("A????B", str1);

  ASSERT_EQ(0, utf8makevalid(str2, '#'));
  EXPECT_STREQ("####", str2);
}

UTF8_TEST(utf8makevalid, overlong_two_and_three_byte_nul_rejected) {
  /* Overlong 2-byte (\xc0\x80) and 3-byte (\xe0\x80\x80) encodings of U+0000
   * must be rejected rather than written as an embedded NUL byte which would
   * prematurely terminate the string and drop the data after it. */
  char str1[] = "A\xc0\x80" "B";
  char str2[] = "A\xe0\x80\x80" "B";

  ASSERT_EQ(0, utf8makevalid(str1, '?'));
  EXPECT_STREQ("A??B", str1);

  ASSERT_EQ(0, utf8makevalid(str2, '?'));
  EXPECT_STREQ("A???B", str2);
}

UTF8_TEST(utf8makevalid, mixed_inputs) {
  /* Complex mixed inputs containing ASCII, valid multibyte UTF-8, truncated sequences,
   * invalid leading bytes, and out-of-range sequences together. */
  char mixed1[] = "\xf5" "Start \xc2\xa2 middle \xf0\x9f\x98\x80 \xf4\x90\x80\x80 end \xff";
  char mixed2[] = "\xf5\xf6\xf7\xf8\xff";
  char mixed3[] = "";

  ASSERT_EQ(0, utf8makevalid(mixed1, '_'));
  EXPECT_STREQ("_Start \xc2\xa2 middle \xf0\x9f\x98\x80 ____ end _", mixed1);

  ASSERT_EQ(0, utf8makevalid(mixed2, '?'));
  EXPECT_STREQ("?????", mixed2);

  ASSERT_EQ(0, utf8makevalid(mixed3, '?'));
  EXPECT_STREQ("", mixed3);
}

UTF8_TEST(utf8valid, rejects_non_scalar_values) {
  const char *const inputs[] = {
      "A\xed\xa0\x80" "B", "A\xed\xbf\xbf" "B",
      "A\xf4\x90\x80\x80" "B", "A\xf4\xbf\xbf\xbf" "B",
      "A\xf5\x80\x80\x80" "B", "A\xf7\xbf\xbf\xbf" "B"};
  size_t i;

  for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
    EXPECT_EQ(inputs[i] + 1, utf8valid(inputs[i]));
    EXPECT_EQ(inputs[i] + 1, utf8nvalid(inputs[i], strlen(inputs[i])));
  }
}

UTF8_TEST(utf8valid, accepts_scalar_boundaries) {
  const char valid[] = "A\x7f\xc2\x80\xdf\xbf\xe0\xa0\x80"
                       "\xed\x9f\xbf\xee\x80\x80\xef\xbf\xbf"
                       "\xf0\x90\x80\x80\xf4\x8f\xbf\xbf" "B";

  ASSERT_EQ(NULL, utf8valid(valid));
  ASSERT_EQ(NULL, utf8nvalid(valid, sizeof(valid) - 1));
}

UTF8_TEST(utf8nvalid, exactly_2_bytes) {
  const char terminated[] = "\xc2\xa3";
  ASSERT_EQ(utf8nvalid(terminated, 2), NULL);
}

UTF8_TEST(utf8nvalid, exactly_3_bytes) {
  const char terminated[] = "\xe1\xbd\xb6";
  ASSERT_EQ(utf8nvalid(terminated, 3), NULL);
}

UTF8_TEST(utf8nvalid, exactly_4_bytes) {
  const char terminated[] = "\xf0\x90\x8d\x88";
  ASSERT_EQ(utf8nvalid(terminated, 4), NULL);
}

/* ------------------------------------------------------------------ */
/* String-level regression tests for missing Unicode case-mapping      */
/* blocks. C-only: string literals use char*, not char8_t              */
/* ------------------------------------------------------------------ */

/* utf8lwr on Cyrillic Supplement uppercase characters */
UTF8_TEST(utf8lwr, cyrillic_supplement_string) {
  /* U+0500 U+0502 U+0526 -> U+0501 U+0503 U+0527 */
  char str[] = "\xd4\x80\xd4\x82\xd4\xa6";
  const char ref[] = "\xd4\x81\xd4\x83\xd4\xa7";
  utf8lwr(str);
  ASSERT_EQ(0, strcmp(str, ref));
}

/* utf8upr on Cyrillic Supplement lowercase characters */
UTF8_TEST(utf8upr, cyrillic_supplement_string) {
  char str[] = "\xd4\x81\xd4\x83\xd4\xa7";
  const char ref[] = "\xd4\x80\xd4\x82\xd4\xa6";
  utf8upr(str);
  ASSERT_EQ(0, strcmp(str, ref));
}

/* utf8casecmp on Cyrillic Supplement pairs */
UTF8_TEST(utf8casecmp, cyrillic_supplement) {
  /* U+0500 Ԁ vs U+0501 ԁ */
  ASSERT_EQ(0, utf8casecmp("\xd4\x80", "\xd4\x81"));
  /* U+0526 Ԧ vs U+0527 ԧ */
  ASSERT_EQ(0, utf8casecmp("\xd4\xa6", "\xd4\xa7"));
}

/* utf8casecmp on Latin Extended-D pairs */
UTF8_TEST(utf8casecmp, latin_extended_d) {
  /* U+A722 Ꜣ vs U+A723 ꜣ */
  ASSERT_EQ(0, utf8casecmp("\xea\x9c\xa2", "\xea\x9c\xa3"));
  /* U+A732 Ꜳ vs U+A733 ꜳ */
  ASSERT_EQ(0, utf8casecmp("\xea\x9c\xb2", "\xea\x9c\xb3"));
}

/* ------------------------------------------------------------------ */

#endif

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4310)
#endif

UTF8_TEST(utf8ncpy, complete_multibyte_copy) {
  const utf8_int8_t source[] = {
      (utf8_int8_t)0xc2, (utf8_int8_t)0xb0, (utf8_int8_t)0xc2,
      (utf8_int8_t)0xaf, '\\', '_', '(', (utf8_int8_t)0xe3,
      (utf8_int8_t)0x83, (utf8_int8_t)0x84, ')', '_', '/',
      (utf8_int8_t)0xc2, (utf8_int8_t)0xaf, (utf8_int8_t)0xc2,
      (utf8_int8_t)0xb0, 0};
  utf8_int8_t copy[sizeof(source) + 3];
  size_t i, n;

  for (n = sizeof(source); n < sizeof(copy); n++) {
    for (i = 0; i < sizeof(copy); i++) {
      copy[i] = 0x55;
    }
    ASSERT_EQ(copy, utf8ncpy(copy, source, n));
    for (i = 0; i < sizeof(source); i++) {
      ASSERT_EQ((int)source[i], (int)copy[i]);
    }
    for (; i < n; i++) {
      ASSERT_EQ(0, copy[i]);
    }
    ASSERT_EQ(0x55, copy[n]);
  }
}

UTF8_TEST(utf8ncat, unterminated_source) {
  const utf8_int8_t src[] = {'a', 'b', 'c'};
  const utf8_int8_t expected[] = {'x', 'a', 'b', 'c', 0, 'z'};
  utf8_int8_t dst[] = {'x', 0, 'z', 'z', 'z', 'z'};
  ASSERT_EQ(dst, utf8ncat(dst, src, sizeof(src)));
  ASSERT_EQ(0, memcmp(dst, expected, sizeof(expected)));
}

UTF8_TEST(utf8ncat, zero_limit_no_read) {
  const utf8_int8_t src[] = {'a'};
  const utf8_int8_t expected[] = {'x', 0, 'z'};
  utf8_int8_t dst[] = {'x', 0, 'z'};
  /* A one-past pointer is valid to pass, but must not be dereferenced. */
  ASSERT_EQ(dst, utf8ncat(dst, src + sizeof(src), 0));
  ASSERT_EQ(0, memcmp(dst, expected, sizeof(expected)));
}

static utf8_int8_t *utf8ndup_test_allocate(utf8_int8_t *user_data, size_t n) {
  (void)n;
  return user_data;
}

UTF8_TEST(utf8ndup, unterminated_source) {
  const utf8_int8_t src[] = {'a', 'b', 'c'};
  const utf8_int8_t expected[] = {'a', 'b', 'c', 0};
  utf8_int8_t *const dup = utf8ndup(src, sizeof(src));
  ASSERT_TRUE(dup);
  ASSERT_EQ(0, memcmp(dup, expected, sizeof(expected)));
  free(dup);
}

UTF8_TEST(utf8ndup, zero_limit_no_read) {
  const utf8_int8_t src[] = {'x'};
  /* A one-past pointer is valid to pass, but must not be dereferenced. */
  utf8_int8_t *const dup = utf8ndup(src + sizeof(src), 0);
  ASSERT_TRUE(dup);
  ASSERT_EQ(0, dup[0]);
  free(dup);
}

UTF8_TEST(utf8ndup_ex, unterminated_source) {
  const utf8_int8_t src[] = {'a', 'b', 'c'};
  const utf8_int8_t expected[] = {'a', 'b', 'c', 0};
  utf8_int8_t buffer[5] = {'x', 'x', 'x', 'x', 'x'};
  utf8_int8_t *const dup =
      utf8ndup_ex(src, sizeof(src), utf8ndup_test_allocate, buffer);
  ASSERT_EQ(buffer, dup);
  ASSERT_EQ(0, memcmp(dup, expected, sizeof(expected)));
  ASSERT_EQ('x', buffer[4]);
}

UTF8_TEST(utf8ndup_ex, zero_limit_no_read) {
  const utf8_int8_t src[] = {'x'};
  utf8_int8_t buffer[2] = {'x', 'x'};
  utf8_int8_t *const dup = utf8ndup_ex(src + sizeof(src), 0,
                                     utf8ndup_test_allocate, buffer);
  ASSERT_EQ(buffer, dup);
  ASSERT_EQ(0, buffer[0]);
  ASSERT_EQ('x', buffer[1]);
}

UTF8_TEST(utf8cmp, unsigned_ordering) {
  /* Ordered by codepoint, including empty strings and a shared prefix. */
  const utf8_int8_t strings[][5] = {
      {0},
      {'a', 0},
      {'a', (utf8_int8_t)0xc3, (utf8_int8_t)0xa9, 0},
      {0x7f, 0},
      {(utf8_int8_t)0xc2, (utf8_int8_t)0x80, 0},
      {(utf8_int8_t)0xdf, (utf8_int8_t)0xbf, 0},
      {(utf8_int8_t)0xe0, (utf8_int8_t)0xa0, (utf8_int8_t)0x80, 0},
      {(utf8_int8_t)0xf0, (utf8_int8_t)0x90, (utf8_int8_t)0x80,
       (utf8_int8_t)0x80, 0}};
  size_t i, j;

  for (i = 0; i < sizeof(strings) / sizeof(strings[0]); i++) {
    for (j = 0; j < sizeof(strings) / sizeof(strings[0]); j++) {
      if (i < j) {
        ASSERT_LT(utf8cmp(strings[i], strings[j]), 0);
        ASSERT_LT(utf8ncmp(strings[i], strings[j], sizeof(strings[0])), 0);
      } else if (i > j) {
        ASSERT_GT(utf8cmp(strings[i], strings[j]), 0);
        ASSERT_GT(utf8ncmp(strings[i], strings[j], sizeof(strings[0])), 0);
      } else {
        ASSERT_EQ(utf8cmp(strings[i], strings[j]), 0);
        ASSERT_EQ(utf8ncmp(strings[i], strings[j], sizeof(strings[0])), 0);
      }
    }
  }
}

UTF8_TEST(utf8ncmp, unsigned_byte_limit) {
  const utf8_int8_t prefix[] = {'a', 0};
  const utf8_int8_t lower[] = {'a', (utf8_int8_t)0xc2, (utf8_int8_t)0x80, 0};
  const utf8_int8_t higher[] = {'a', (utf8_int8_t)0xc3, (utf8_int8_t)0xa9, 0};

  ASSERT_EQ(utf8ncmp(prefix, lower, 0), 0);
  ASSERT_EQ(utf8ncmp(prefix, lower, 1), 0);
  ASSERT_LT(utf8ncmp(prefix, lower, 2), 0);
  ASSERT_GT(utf8ncmp(lower, prefix, 2), 0);
  ASSERT_EQ(utf8ncmp(lower, higher, 1), 0);
  ASSERT_LT(utf8ncmp(lower, higher, 2), 0);
  ASSERT_GT(utf8ncmp(higher, lower, 2), 0);
}

/* ascii runs on either side of multi-byte codepoints exercise the ascii fast
 * paths and the switch back to the general path */
static const utf8_int8_t ascii_runs[] = {
    'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', (utf8_int8_t)0xc3, (utf8_int8_t)0xa9,
    'x', 'y', 'z', (utf8_int8_t)0xc3, (utf8_int8_t)0xa9, 'a', 'b', 'c', 0};
static const utf8_int8_t ascii_runs_xyz[] = {'x', 'y', 'z', 0};
static const utf8_int8_t ascii_runs_e_abc[] = {(utf8_int8_t)0xc3,
                                               (utf8_int8_t)0xa9, 'a', 'b', 'c',
                                               0};
static const utf8_int8_t ascii_runs_abd[] = {'a', 'b', 'd', 0};
static const utf8_int8_t ascii_runs_XYZ_E[] = {
    'X', 'Y', 'Z', (utf8_int8_t)0xc3, (utf8_int8_t)0x89, 0};
static const utf8_int8_t ascii_runs_E_ABC[] = {(utf8_int8_t)0xc3,
                                               (utf8_int8_t)0x89, 'A', 'B', 'C',
                                               0};
static const utf8_int8_t ascii_runs_ABD[] = {'A', 'B', 'D', 0};

UTF8_TEST(utf8str, ascii_runs) {
  ASSERT_EQ(ascii_runs + 10, utf8str(ascii_runs, ascii_runs_xyz));
  ASSERT_EQ(ascii_runs + 13, utf8str(ascii_runs, ascii_runs_e_abc));
  ASSERT_TRUE(NULL == utf8str(ascii_runs, ascii_runs_abd));
}

UTF8_TEST(utf8casestr, ascii_runs) {
  ASSERT_EQ(ascii_runs + 10, utf8casestr(ascii_runs, ascii_runs_XYZ_E));
  ASSERT_EQ(ascii_runs + 13, utf8casestr(ascii_runs, ascii_runs_E_ABC));
  ASSERT_TRUE(NULL == utf8casestr(ascii_runs, ascii_runs_ABD));
}

UTF8_TEST(utf8casecmp, ascii_runs) {
  const utf8_int8_t mixed1[] = {'H', 'e', 'l', 'l', 'o', ' ', (utf8_int8_t)0xc3,
                                (utf8_int8_t)0x89, 't', (utf8_int8_t)0xc3,
                                (utf8_int8_t)0xa9, 0};
  const utf8_int8_t mixed2[] = {'h', 'E', 'L', 'L', 'O', ' ', (utf8_int8_t)0xc3,
                                (utf8_int8_t)0xa9, 'T', (utf8_int8_t)0xc3,
                                (utf8_int8_t)0x89, 0};
  const utf8_int8_t abc[] = {'a', 'b', 'c', 0};
  const utf8_int8_t ABC[] = {'A', 'B', 'C', 0};
  const utf8_int8_t abc_e[] = {'a', 'b', 'c', (utf8_int8_t)0xc3,
                               (utf8_int8_t)0xa9, 0};

  ASSERT_EQ(0, utf8casecmp(mixed1, mixed2));
  ASSERT_GT(0, utf8casecmp(abc, ascii_runs_ABD));
  ASSERT_LT(0, utf8casecmp(abc_e, ABC));
}

UTF8_TEST(utf8len, ascii_runs) {
  ASSERT_EQ(16u, utf8len(ascii_runs));
  ASSERT_EQ(9u, utf8nlen(ascii_runs, 10));
  ASSERT_EQ(8u, utf8nlen(ascii_runs, 9));
}

UTF8_TEST(utf8valid, ascii_runs) {
  const utf8_int8_t bad[] = {'a', 'b', 'c', (utf8_int8_t)0x80, 'd', 'e', 'f', 0};

  ASSERT_TRUE(NULL == utf8valid(ascii_runs));
  ASSERT_EQ(bad + 3, utf8valid(bad));
}

/* the ascii fast paths rely on the case mappings only changing A-Z and a-z
 * among ascii codepoints */
UTF8_TEST(utf8lwrcodepoint, ascii_only_letters) {
  utf8_int32_t c = 0;
  for (c = 0; c < 128; c++) {
    ASSERT_EQ(('A' <= c && 'Z' >= c) ? c + 32 : c, utf8lwrcodepoint(c));
    ASSERT_EQ(('a' <= c && 'z' >= c) ? c - 32 : c, utf8uprcodepoint(c));
  }
}

UTF8_TEST(utf8lwr, ascii_runs) {
  utf8_int8_t s[] = {'A', 'B', 'C', (utf8_int8_t)0xc3, (utf8_int8_t)0x89,
                     'D', 'E', 'F', 0};
  const utf8_int8_t expected[] = {'a', 'b', 'c', (utf8_int8_t)0xc3,
                                  (utf8_int8_t)0xa9, 'd', 'e', 'f', 0};

  utf8lwr(s);
  ASSERT_EQ(0, utf8cmp(s, expected));
}

UTF8_TEST(utf8upr, ascii_runs) {
  utf8_int8_t s[] = {'a', 'b', 'c', (utf8_int8_t)0xc3, (utf8_int8_t)0xa9,
                     'd', 'e', 'f', 0};
  const utf8_int8_t expected[] = {'A', 'B', 'C', (utf8_int8_t)0xc3,
                                  (utf8_int8_t)0x89, 'D', 'E', 'F', 0};

  utf8upr(s);
  ASSERT_EQ(0, utf8cmp(s, expected));
}

UTF8_TEST(utf8sep, main) { 
  utf8_int8_t s[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0x9c,
                     (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, 
                     (utf8_int8_t)0xd0, (utf8_int8_t)0xbc, 
                     (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, ' ', 
                     (utf8_int8_t)0xd0, (utf8_int8_t)0xbc, 
                     (utf8_int8_t)0xd1, (utf8_int8_t)0x8b,
                     (utf8_int8_t)0xd0, (utf8_int8_t)0xbb,
                     (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\t', 
                     (utf8_int8_t)0xd1, (utf8_int8_t)0x80,
                     (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                     (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                     (utf8_int8_t)0xd1, (utf8_int8_t)0x83, '\0'};
  const utf8_int8_t expected1[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0x9c,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t expected2[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd1, (utf8_int8_t)0x8b, 
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xbb,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t expected3[] = {(utf8_int8_t)0xd1, (utf8_int8_t)0x80,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd1, (utf8_int8_t)0x83, '\0'};
  const utf8_int8_t delim[] = {' ', '\t', '\0'};
  utf8_int8_t *p, *p1 = s;

  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected1));
  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected2));
  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected3));
  p = utf8sep(&p1, delim);
  ASSERT_TRUE(NULL == p);
}

UTF8_TEST(utf8sep, stringp_null) { 
#if defined(__cplusplus) && __cplusplus >= 201103L
  utf8_int8_t *p = nullptr;
#elif defined(__cplusplus)
  utf8_int8_t *p = static_cast<utf8_int8_t *>(0);
#else
  utf8_int8_t *p = NULL;
#endif	

  ASSERT_TRUE(NULL == utf8sep(&p, (const utf8_int8_t*)" "));
}

UTF8_TEST(utf8sep, stringp_empty) { 
  utf8_int8_t str[] = { '\0' };
  const utf8_int8_t delim[] = {' ', '\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
}

UTF8_TEST(utf8sep, delim_empty) { 
  utf8_int8_t str[]            = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc, 
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, 
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t expected[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc, 
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t delim[] = {'\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  ASSERT_TRUE(NULL == p1);
}

UTF8_TEST(utf8sep, delim_begin) { 
  utf8_int8_t str[]            = {',', (utf8_int8_t)0xd0, (utf8_int8_t)0xbc, 
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t expected[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t delim[] = {',', '\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  p = utf8sep(&p1, delim);
  ASSERT_TRUE(NULL == p);
}

UTF8_TEST(utf8sep, delim_end) { 
  utf8_int8_t str[]            = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, ',', '\0'};
  const utf8_int8_t expected[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t delim[] = {',', '\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
  p = utf8sep(&p1, delim);
  ASSERT_TRUE(NULL == p);
}

UTF8_TEST(utf8sep, delims_middle) { 
  utf8_int8_t str[]            = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, ',', ',', 
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t expected[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t delim[] = {',', '\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  p = utf8sep(&p1, delim);
  ASSERT_TRUE(NULL == p);
}

UTF8_TEST(utf8sep, delims_only) { 
  utf8_int8_t str[] = {',', ',', ',', '\0'};
  const utf8_int8_t delim[] = {',', '\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
  p = utf8sep(&p1, delim);
  ASSERT_TRUE(NULL == p);
}

UTF8_TEST(utf8sep, delims_many) { 
  utf8_int8_t str[]            = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, ',', 
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, ';', 
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '!', '\0'};
  const utf8_int8_t expected[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t delim[] = {',', ';', '!', '\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  p = utf8sep(&p1, delim);
  ASSERT_TRUE('\0' == *p);
  p = utf8sep(&p1, delim);
  ASSERT_TRUE(NULL == p);
}

UTF8_TEST(utf8sep, no_delims_founs) { 
  utf8_int8_t str[]            = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t expected[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                  (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t delim[] = {',', '\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected));
  p = utf8sep(&p1, delim);
  ASSERT_TRUE(NULL == p);
}

UTF8_TEST(utf8sep, consecutive_multibyte_delimiters) {
  utf8_int8_t str[] = {'a', (utf8_int8_t)0xc2, (utf8_int8_t)0xa1,
                       (utf8_int8_t)0xc2, (utf8_int8_t)0xa2, ',', '\0'};
  const utf8_int8_t delim[] = {',', (utf8_int8_t)0xc2, (utf8_int8_t)0xa2, '\0'};
  utf8_int8_t *next = str;

  ASSERT_TRUE(utf8sep(&next, delim) == str);
  ASSERT_TRUE(next == str + 5);
  ASSERT_EQ(0, str[3]);
  ASSERT_TRUE(utf8sep(&next, delim) == str + 5);
  ASSERT_EQ(0, str[5]);
  ASSERT_TRUE(utf8sep(&next, delim) == str + 6);
  ASSERT_TRUE(next == NULL);
}

UTF8_TEST(utf8sep, delim_uft8) { 
  utf8_int8_t str[]             = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, 
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0x9c, 
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t expected1[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t expected2[] = {(utf8_int8_t)0xd0, (utf8_int8_t)0xb0,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xbc,
                                   (utf8_int8_t)0xd0, (utf8_int8_t)0xb0, '\0'};
  const utf8_int8_t delim[]     = {(utf8_int8_t)0xd0, (utf8_int8_t)0x9c, '\0'};
  utf8_int8_t *p, *p1 = str;

  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected1));
  p = utf8sep(&p1, delim);
  ASSERT_EQ(0, utf8cmp(p, expected2));
  p = utf8sep(&p1, delim);
  ASSERT_TRUE(NULL == p);
}

#if defined(__cplusplus)

#if defined(__clang__)
#pragma clang diagnostic push
#if __has_warning("-Wunsafe-buffer-usage")
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
#endif
#endif

#if defined(utf8_cplusplus) && utf8_cplusplus >= 201402L && (!defined(_MSC_VER) || (defined(_MSC_VER) && _MSC_VER >= 1910))
static constexpr void utf8_test_constexpr(void) {
  constexpr utf8_int8_t in_str[20]{};
  constexpr utf8_int32_t in_chr{};
  constexpr utf8_int8_t ascii[] = {'a', 0};
  constexpr utf8_int8_t nonascii[] = {(utf8_int8_t)0xc3, (utf8_int8_t)0xa9, 0};
  utf8_int32_t out_chr{};

  utf8codepoint(in_str, &out_chr);
  utf8rcodepoint(in_str + 1, &out_chr);
  static_assert(utf8chr(in_str, utf8_int32_t{}), "utf8 constexpr fail");
  static_assert(utf8cmp(in_str, in_str) == 0, "utf8 constexpr fail");
  static_assert(utf8cmp(ascii, nonascii) < 0, "utf8cmp unsigned ordering");
  static_assert(utf8cmp(in_str, nonascii) < 0, "utf8cmp empty string ordering");
  static_assert(utf8cspn(in_str, in_str) == 0, "utf8 constexpr fail");
  static_assert(utf8len(in_str) == 0, "utf8 constexpr fail");
  static_assert(utf8nlen(in_str, 1) == 0, "utf8 constexpr fail");
  static_assert(utf8ncmp(in_str, in_str, 1) == 0, "utf8 constexpr fail");
  static_assert(utf8ncmp(ascii, nonascii, 1) < 0, "utf8ncmp unsigned ordering");
  static_assert(utf8pbrk(in_str, in_str) == nullptr, "utf8 constexpr fail");
  static_assert(utf8rchr(in_str, 1) == nullptr, "utf8 constexpr fail");
  static_assert(utf8spn(in_str, in_str) == 0, "utf8 constexpr fail");
  static_assert(utf8str(in_str, in_str), "utf8 constexpr fail");
  static_assert(utf8casecmp(in_str, in_str) == 0, "utf8 constexpr fail");
  static_assert(utf8ncasecmp(in_str, in_str, 1) == 0, "utf8 constexpr fail");
  static_assert(utf8casestr(in_str, in_str), "utf8 constexpr fail");
  static_assert(utf8size(in_str), "utf8 constexpr fail");
  static_assert(utf8size_lazy(in_str) == 0, "utf8 constexpr faillazy;");
  static_assert(utf8nsize_lazy(in_str, 1) == 0, "utf8 constexpr faillazy;");
  static_assert(utf8valid(in_str) == nullptr, "utf8 constexpr fail");
  static_assert(utf8nvalid(in_str, 1) == nullptr, "utf8 constexpr fail");
  static_assert(utf8codepointsize(in_chr), "utf8 constexpr fail");
  static_assert(utf8isupper(in_chr) == false, "utf8 constexpr fail");
  static_assert(utf8islower(in_chr) == false, "utf8 constexpr fail");
  static_assert(utf8lwrcodepoint(in_chr) == in_chr, "utf8 constexpr fail");
  static_assert(utf8uprcodepoint(in_chr) == in_chr, "utf8 constexpr fail");
}
#else
static void utf8_test_constexpr(void) {}
#endif

/* ------------------------------------------------------------------ */
/* Regression tests: codepoint-level case mapping for missing blocks  */
/* These tests run in both C and C++.                                 */
/* ------------------------------------------------------------------ */

/* Cyrillic Supplement U+0500..U+052E: even=upper, odd=lower */
UTF8_TEST(utf8lwrcodepoint, cyrillic_supplement) {
  utf8_int32_t cp;
  for (cp = 0x0500; cp <= 0x052e; cp += 2) {
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp));
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp + 1));
  }
  /* Boundaries just outside the range must not be remapped */
  ASSERT_EQ(0x04ff, utf8lwrcodepoint(0x04ff));
  ASSERT_EQ(0x0530, utf8lwrcodepoint(0x0530));
}

UTF8_TEST(utf8uprcodepoint, cyrillic_supplement) {
  utf8_int32_t cp;
  for (cp = 0x0501; cp <= 0x052f; cp += 2) {
    ASSERT_EQ(cp - 1, utf8uprcodepoint(cp));
    ASSERT_EQ(cp - 1, utf8uprcodepoint(cp - 1));
  }
}

/* Latin Extended-C U+2C60..U+2C76 */
UTF8_TEST(utf8lwrcodepoint, latin_extended_c) {
  /* U+2C60 Ⱡ -> U+2C61 ⱡ */
  ASSERT_EQ(0x2c61, utf8lwrcodepoint(0x2c60));
  ASSERT_EQ(0x2c61, utf8lwrcodepoint(0x2c61));
  ASSERT_EQ(0x026b, utf8lwrcodepoint(0x2c62)); /* Ɫ -> ɫ */
  ASSERT_EQ(0x1d7d, utf8lwrcodepoint(0x2c63)); /* Ᵽ -> ᵽ */
  ASSERT_EQ(0x027d, utf8lwrcodepoint(0x2c64)); /* Ɽ -> ɽ */
  /* U+2C67..U+2C6C alternating pairs */
  ASSERT_EQ(0x2c68, utf8lwrcodepoint(0x2c67));
  ASSERT_EQ(0x2c6a, utf8lwrcodepoint(0x2c69));
  ASSERT_EQ(0x2c6c, utf8lwrcodepoint(0x2c6b));
  ASSERT_EQ(0x0251, utf8lwrcodepoint(0x2c6d)); /* Ɑ -> ɑ */
  ASSERT_EQ(0x0271, utf8lwrcodepoint(0x2c6e)); /* Ɱ -> ɱ */
  ASSERT_EQ(0x0250, utf8lwrcodepoint(0x2c6f)); /* Ɐ -> ɐ */
  ASSERT_EQ(0x0252, utf8lwrcodepoint(0x2c70)); /* Ɒ -> ɒ */
  ASSERT_EQ(0x2c73, utf8lwrcodepoint(0x2c72));
  ASSERT_EQ(0x2c76, utf8lwrcodepoint(0x2c75));
}

UTF8_TEST(utf8uprcodepoint, latin_extended_c) {
  ASSERT_EQ(0x2c60, utf8uprcodepoint(0x2c61));
  ASSERT_EQ(0x2c62, utf8uprcodepoint(0x026b));
  ASSERT_EQ(0x2c63, utf8uprcodepoint(0x1d7d));
  ASSERT_EQ(0x2c64, utf8uprcodepoint(0x027d));
  ASSERT_EQ(0x2c67, utf8uprcodepoint(0x2c68));
  ASSERT_EQ(0x2c6d, utf8uprcodepoint(0x0251));
  ASSERT_EQ(0x2c6e, utf8uprcodepoint(0x0271));
  ASSERT_EQ(0x2c6f, utf8uprcodepoint(0x0250));
  ASSERT_EQ(0x2c70, utf8uprcodepoint(0x0252));
  ASSERT_EQ(0x2c72, utf8uprcodepoint(0x2c73));
  ASSERT_EQ(0x2c75, utf8uprcodepoint(0x2c76));
}

/* Latin Extended-D */
UTF8_TEST(utf8lwrcodepoint, latin_extended_d) {
  utf8_int32_t cp;
  for (cp = 0xa722; cp <= 0xa72e; cp += 2) {
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp));
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp + 1));
  }
  for (cp = 0xa732; cp <= 0xa76e; cp += 2) {
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp));
  }
  ASSERT_EQ(0xa77a, utf8lwrcodepoint(0xa779));
  ASSERT_EQ(0xa77c, utf8lwrcodepoint(0xa77b));
  ASSERT_EQ(0x1d79, utf8lwrcodepoint(0xa77d)); /* Ᵹ -> ᵹ */
  for (cp = 0xa77e; cp <= 0xa786; cp += 2) {
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp));
  }
  ASSERT_EQ(0xa78c, utf8lwrcodepoint(0xa78b));
  ASSERT_EQ(0x0265, utf8lwrcodepoint(0xa78d)); /* Ɥ -> ɥ */
  ASSERT_EQ(0xa791, utf8lwrcodepoint(0xa790));
  ASSERT_EQ(0xa793, utf8lwrcodepoint(0xa792));
  for (cp = 0xa796; cp <= 0xa7a8; cp += 2) {
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp));
  }
  ASSERT_EQ(0x0266, utf8lwrcodepoint(0xa7aa));
  ASSERT_EQ(0x025c, utf8lwrcodepoint(0xa7ab));
  ASSERT_EQ(0x0261, utf8lwrcodepoint(0xa7ac));
  ASSERT_EQ(0x026c, utf8lwrcodepoint(0xa7ad));
  ASSERT_EQ(0x026a, utf8lwrcodepoint(0xa7ae));
  ASSERT_EQ(0x029e, utf8lwrcodepoint(0xa7b0));
  ASSERT_EQ(0x0287, utf8lwrcodepoint(0xa7b1));
  ASSERT_EQ(0x029d, utf8lwrcodepoint(0xa7b2));
  ASSERT_EQ(0xab53, utf8lwrcodepoint(0xa7b3));
  for (cp = 0xa7b4; cp <= 0xa7c2; cp += 2) {
    ASSERT_EQ(cp + 1, utf8lwrcodepoint(cp));
  }
}

UTF8_TEST(utf8uprcodepoint, latin_extended_d) {
  ASSERT_EQ(0xa722, utf8uprcodepoint(0xa723));
  ASSERT_EQ(0xa732, utf8uprcodepoint(0xa733));
  ASSERT_EQ(0xa779, utf8uprcodepoint(0xa77a));
  ASSERT_EQ(0xa77d, utf8uprcodepoint(0x1d79));
  ASSERT_EQ(0xa78b, utf8uprcodepoint(0xa78c));
  ASSERT_EQ(0xa78d, utf8uprcodepoint(0x0265));
  ASSERT_EQ(0xa790, utf8uprcodepoint(0xa791));
  ASSERT_EQ(0xa796, utf8uprcodepoint(0xa797));
  ASSERT_EQ(0xa7aa, utf8uprcodepoint(0x0266));
  ASSERT_EQ(0xa7ab, utf8uprcodepoint(0x025c));
  ASSERT_EQ(0xa7b0, utf8uprcodepoint(0x029e));
  ASSERT_EQ(0xa7b3, utf8uprcodepoint(0xab53));
  ASSERT_EQ(0xa7b4, utf8uprcodepoint(0xa7b5));
}

/* Cyrillic Extended-C U+1C80..U+1C88 */
UTF8_TEST(utf8uprcodepoint, cyrillic_extended_c) {
  ASSERT_EQ(0x0412, utf8uprcodepoint(0x1c80)); /* ᲀ -> В */
  ASSERT_EQ(0x0414, utf8uprcodepoint(0x1c81)); /* ᲁ -> Д */
  ASSERT_EQ(0x041e, utf8uprcodepoint(0x1c82)); /* ᲂ -> О */
  ASSERT_EQ(0x0421, utf8uprcodepoint(0x1c83)); /* ᲃ -> С */
  ASSERT_EQ(0x0422, utf8uprcodepoint(0x1c84)); /* ᲄ -> Т */
  ASSERT_EQ(0x0422, utf8uprcodepoint(0x1c85)); /* ᲅ -> Т */
  ASSERT_EQ(0x042a, utf8uprcodepoint(0x1c86)); /* ᲆ -> Ъ */
  ASSERT_EQ(0x0462, utf8uprcodepoint(0x1c87));
  ASSERT_EQ(0xa64a, utf8uprcodepoint(0x1c88));
}

UTF8_TEST(utf8lwrcodepoint, cyrillic_extended_c) {
  /* Historic lowercase Cyrillic forms are already lowercase; unchanged */
  ASSERT_EQ(0x1c80, utf8lwrcodepoint(0x1c80));
  ASSERT_EQ(0x1c81, utf8lwrcodepoint(0x1c81));
  ASSERT_EQ(0x1c82, utf8lwrcodepoint(0x1c82));
  ASSERT_EQ(0x1c83, utf8lwrcodepoint(0x1c83));
  ASSERT_EQ(0x1c84, utf8lwrcodepoint(0x1c84));
  ASSERT_EQ(0x1c85, utf8lwrcodepoint(0x1c85));
  ASSERT_EQ(0x1c86, utf8lwrcodepoint(0x1c86));
}

/* ------------------------------------------------------------------ */

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

UTF8_TEST(compile, cplusplus) {
  (void)utest_result;
  utf8_test_constexpr();
}

#endif

#if defined(_MSC_VER)
#pragma warning(pop)
#endif
