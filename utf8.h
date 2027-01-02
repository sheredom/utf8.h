/* The latest version of this library is available on GitHub;
 * https://github.com/sheredom/utf8.h */

/* This is free and unencumbered software released into the public domain.
 *
 * Anyone is free to copy, modify, publish, use, compile, sell, or
 * distribute this software, either in source code form or as a compiled
 * binary, for any purpose, commercial or non-commercial, and by any
 * means.
 *
 * In jurisdictions that recognize copyright laws, the author or authors
 * of this software dedicate any and all copyright interest in the
 * software to the public domain. We make this dedication for the benefit
 * of the public at large and to the detriment of our heirs and
 * successors. We intend this dedication to be an overt act of
 * relinquishment in perpetuity of all present and future rights to this
 * software under copyright law.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR
 * OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
 * ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
 * OTHER DEALINGS IN THE SOFTWARE.
 *
 * For more information, please refer to <http://unlicense.org/> */

#ifndef SHEREDOM_UTF8_H_INCLUDED
#define SHEREDOM_UTF8_H_INCLUDED

#if defined(_MSC_VER)
#pragma warning(push)

/* disable warning: no function prototype given: converting '()' to '(void)' */
#pragma warning(disable : 4255)

/* disable warning: '__cplusplus' is not defined as a preprocessor macro,
 * replacing with '0' for '#if/#elif' */
#pragma warning(disable : 4668)

/* disable warning: bytes padding added after construct */
#pragma warning(disable : 4820)
#endif

#if defined(__cplusplus)
#if defined(_MSC_VER)
#define utf8_cplusplus _MSVC_LANG
#else
#define utf8_cplusplus __cplusplus
#endif
#endif

#include <stddef.h>
#include <stdlib.h>

#if defined(_MSC_VER)
#pragma warning(pop)
#endif

#if defined(_MSC_VER) && (_MSC_VER < 1920)
typedef __int32 utf8_int32_t;
#if (_MSC_VER < 1600)
#ifdef _WIN64
#define SIZE_MAX 0xffffffffffffffffULL
#else
#define SIZE_MAX 0xffffffffUL
#endif
#endif
#else
#include <stdint.h>
typedef int32_t utf8_int32_t;
#endif

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wold-style-cast"
#pragma clang diagnostic ignored "-Wcast-qual"

#if __has_warning("-Wunsafe-buffer-usage")
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
#endif
#endif

#ifdef utf8_cplusplus
extern "C" {
#endif

#if defined(__TINYC__)
#define UTF8_ATTRIBUTE(a) __attribute((a))
#else
#define UTF8_ATTRIBUTE(a) __attribute__((a))
#endif

#if defined(_MSC_VER)
#define utf8_nonnull
#define utf8_pure
#if (_MSC_VER < 1600)
/*avoiding compiler fatal error C1600: unsupported data type */
#define utf8_restrict
#else
#define utf8_restrict __restrict
#endif
#define utf8_weak __inline
#elif defined(__clang__) || defined(__GNUC__)
#define utf8_nonnull UTF8_ATTRIBUTE(nonnull)
#define utf8_pure UTF8_ATTRIBUTE(pure)
#define utf8_restrict __restrict__
#define utf8_weak UTF8_ATTRIBUTE(weak)
#elif defined(__TINYC__)
#define utf8_nonnull UTF8_ATTRIBUTE(nonnull)
#define utf8_pure UTF8_ATTRIBUTE(pure)
#define utf8_restrict
#define utf8_weak UTF8_ATTRIBUTE(weak)
#elif defined(__IAR_SYSTEMS_ICC__)
#define utf8_nonnull
#define utf8_pure UTF8_ATTRIBUTE(pure)
#define utf8_restrict __restrict
#define utf8_weak UTF8_ATTRIBUTE(weak)
#else
#error Non clang, non gcc, non MSVC, non tcc, non iar compiler found!
#endif

#ifdef utf8_cplusplus
#define utf8_null NULL
#else
#define utf8_null 0
#endif

#if defined(utf8_cplusplus) && utf8_cplusplus >= 201402L && (!defined(_MSC_VER) || (defined(_MSC_VER) && _MSC_VER >= 1910))
#define utf8_constexpr14 constexpr
#define utf8_constexpr14_impl constexpr
#else
/* constexpr and weak are incompatible. so only enable one of them */
#define utf8_constexpr14 utf8_weak
#define utf8_constexpr14_impl
#endif

#if defined(utf8_cplusplus) && utf8_cplusplus >= 202002L && defined(__cpp_char8_t)
using utf8_int8_t = char8_t; /* Introduced in C++20 */
#else
typedef char utf8_int8_t;
#endif

/* Return less than 0, 0, greater than 0 if src1 < src2, src1 == src2, src1 >
 * src2 respectively, case insensitive. */
utf8_constexpr14 utf8_nonnull utf8_pure int
utf8casecmp(const utf8_int8_t *src1, const utf8_int8_t *src2);

/* Append the utf8 string src onto the utf8 string dst. */
utf8_nonnull utf8_weak utf8_int8_t *
utf8cat(utf8_int8_t *utf8_restrict dst, const utf8_int8_t *utf8_restrict src);

/* Find the first match of the utf8 codepoint chr in the utf8 string src. */
utf8_constexpr14 utf8_nonnull utf8_pure utf8_int8_t *
utf8chr(const utf8_int8_t *src, utf8_int32_t chr);

/* Return less than 0, 0, greater than 0 if src1 < src2,
 * src1 == src2, src1 > src2 respectively. */
utf8_constexpr14 utf8_nonnull utf8_pure int utf8cmp(const utf8_int8_t *src1,
                                                    const utf8_int8_t *src2);

/* Copy the utf8 string src onto the memory allocated in dst. */
utf8_nonnull utf8_weak utf8_int8_t *
utf8cpy(utf8_int8_t *utf8_restrict dst, const utf8_int8_t *utf8_restrict src);

/* Number of utf8 codepoints in the utf8 string src that consists entirely
 * of utf8 codepoints not from the utf8 string reject. */
utf8_constexpr14 utf8_nonnull utf8_pure size_t
utf8cspn(const utf8_int8_t *src, const utf8_int8_t *reject);

/* Duplicate the utf8 string src by getting its size, malloc'ing a new buffer
 * copying over the data, and returning that. Or 0 if malloc failed. */
utf8_weak utf8_int8_t *utf8dup(const utf8_int8_t *src);

/* Number of utf8 codepoints in the utf8 string str,
 * excluding the null terminating byte. */
utf8_constexpr14 utf8_nonnull utf8_pure size_t utf8len(const utf8_int8_t *str);

/* Similar to utf8len, except that only at most n bytes of src are looked. */
utf8_constexpr14 utf8_nonnull utf8_pure size_t utf8nlen(const utf8_int8_t *str,
                                                        size_t n);

/* Return less than 0, 0, greater than 0 if src1 < src2, src1 == src2, src1 >
 * src2 respectively, case insensitive. Checking at most n bytes of each utf8
 * string. */
utf8_constexpr14 utf8_nonnull utf8_pure int
utf8ncasecmp(const utf8_int8_t *src1, const utf8_int8_t *src2, size_t n);

/* Append the utf8 string src onto the utf8 string dst,
 * writing at most n+1 bytes. Can produce an invalid utf8
 * string if n falls partway through a utf8 codepoint. */
utf8_nonnull utf8_weak utf8_int8_t *
utf8ncat(utf8_int8_t *utf8_restrict dst, const utf8_int8_t *utf8_restrict src,
         size_t n);

/* Return less than 0, 0, greater than 0 if src1 < src2,
 * src1 == src2, src1 > src2 respectively. Checking at most n
 * bytes of each utf8 string. */
utf8_constexpr14 utf8_nonnull utf8_pure int
utf8ncmp(const utf8_int8_t *src1, const utf8_int8_t *src2, size_t n);

/* Copy the utf8 string src onto the memory allocated in dst.
 * Copies at most n bytes. If n falls partway through a utf8
 * codepoint, or if dst doesn't have enough room for a null
 * terminator, the final string will be cut short to preserve
 * utf8 validity. */

utf8_nonnull utf8_weak utf8_int8_t *
utf8ncpy(utf8_int8_t *utf8_restrict dst, const utf8_int8_t *utf8_restrict src,
         size_t n);

/* Similar to utf8dup, except that at most n bytes of src are copied. If src is
 * longer than n, only n bytes are copied and a null byte is added.
 *
 * Returns a new string if successful, 0 otherwise */
utf8_weak utf8_int8_t *utf8ndup(const utf8_int8_t *src, size_t n);

/* Locates the first occurrence in the utf8 string str of any byte in the
 * utf8 string accept, or 0 if no match was found. */
utf8_constexpr14 utf8_nonnull utf8_pure utf8_int8_t *
utf8pbrk(const utf8_int8_t *str, const utf8_int8_t *accept);

/* Find the last match of the utf8 codepoint chr in the utf8 string src. */
utf8_constexpr14 utf8_nonnull utf8_pure utf8_int8_t *
utf8rchr(const utf8_int8_t *src, utf8_int32_t chr);

/* Number of bytes in the utf8 string str,
 * including the null terminating byte. */
utf8_constexpr14 utf8_nonnull utf8_pure size_t utf8size(const utf8_int8_t *str);

/* Similar to utf8size, except that the null terminating byte is excluded. */
utf8_constexpr14 utf8_nonnull utf8_pure size_t
utf8size_lazy(const utf8_int8_t *str);

/* Similar to utf8size, except that only at most n bytes of src are looked and
 * the null terminating byte is excluded. */
utf8_constexpr14 utf8_nonnull utf8_pure size_t
utf8nsize_lazy(const utf8_int8_t *str, size_t n);

/* Number of utf8 codepoints in the utf8 string src that consists entirely
 * of utf8 codepoints from the utf8 string accept. */
utf8_constexpr14 utf8_nonnull utf8_pure size_t
utf8spn(const utf8_int8_t *src, const utf8_int8_t *accept);

/* The position of the utf8 string needle in the utf8 string haystack. */
utf8_constexpr14 utf8_nonnull utf8_pure utf8_int8_t *
utf8str(const utf8_int8_t *haystack, const utf8_int8_t *needle);

/* The position of the utf8 string needle in the utf8 string haystack, case
 * insensitive. */
utf8_constexpr14 utf8_nonnull utf8_pure utf8_int8_t *
utf8casestr(const utf8_int8_t *haystack, const utf8_int8_t *needle);

/* The position of needle in haystack, case insensitive. */
utf8_constexpr14 utf8_nonnull utf8_pure utf8_int8_t *
utf8ncasestr(const utf8_int8_t *haystack, size_t haystack_len,
             const utf8_int8_t *needle, size_t needle_len);

/* Return 0 on success, or the position of the invalid
 * utf8 codepoint on failure. */
utf8_constexpr14 utf8_nonnull utf8_pure utf8_int8_t *
utf8valid(const utf8_int8_t *str);

/* Similar to utf8valid, except that only at most n bytes of src are looked. */
utf8_constexpr14 utf8_nonnull utf8_pure utf8_int8_t *
utf8nvalid(const utf8_int8_t *str, size_t n);

/* Given a null-terminated string, makes the string valid by replacing invalid
 * codepoints with a 1-byte replacement. The replacement must be in the range
 * 1 to 0x7f. Returns 0 on success, or -1 without modifying the string if the
 * replacement is out of range. */
utf8_nonnull utf8_weak int utf8makevalid(utf8_int8_t *str,
                                         const utf8_int32_t replacement);

/* Sets out_codepoint to the current utf8 codepoint in str, and returns the
 * address of the next utf8 codepoint after the current one in str. */
utf8_constexpr14 utf8_nonnull utf8_int8_t *
utf8codepoint(const utf8_int8_t *utf8_restrict str,
              utf8_int32_t *utf8_restrict out_codepoint);

/* Decode one valid utf8 codepoint from at most n bytes. Returns the address
 * after the codepoint, or null if n is zero or the input is incomplete or
 * invalid. Leaves out_codepoint unchanged on failure. */
utf8_constexpr14 utf8_nonnull utf8_int8_t *
utf8ncodepoint(const utf8_int8_t *str, utf8_int32_t *out_codepoint, size_t n);

/* Calculates the size of the next utf8 codepoint in str. */
utf8_constexpr14 utf8_nonnull utf8_pure size_t
utf8codepointcalcsize(const utf8_int8_t *str);

/* Returns the size of the given codepoint in bytes. */
utf8_constexpr14 utf8_pure size_t utf8codepointsize(utf8_int32_t chr);

/* Returns the number of terminal columns the given codepoint occupies when
 * printed with a fixed-width font: 0 for zero-width codepoints (the null
 * codepoint and combining marks), 2 for wide (double-width) codepoints, 1 for
 * ordinary codepoints, and -1 for non-printable control codepoints. */
utf8_constexpr14 utf8_pure int utf8codepointvisualwidth(utf8_int32_t chr);

/* Write a codepoint to the given string, and return the address to the next
 * place after the written codepoint. Pass how many bytes left in the buffer to
 * n. If there is not enough space for the codepoint, this function returns
 * null. */
utf8_nonnull utf8_weak utf8_int8_t *
utf8catcodepoint(utf8_int8_t *str, utf8_int32_t chr, size_t n);

/* Returns 1 if the given character is lowercase, or 0 if it is not. */
utf8_constexpr14 utf8_pure int utf8islower(utf8_int32_t chr);

/* Returns 1 if the given character is uppercase, or 0 if it is not. */
utf8_constexpr14 utf8_pure int utf8isupper(utf8_int32_t chr);

/* Transform the given string into all lowercase codepoints in place. This
 * function does not allocate memory. Case mappings that shrink the encoded
 * codepoint are applied and the remainder of the string (including the null
 * terminator) is shifted down; mappings that would grow it are left
 * unchanged, because an in-place operation cannot make the string longer. */
utf8_nonnull utf8_weak void utf8lwr(utf8_int8_t *utf8_restrict str);

/* Transform the given string into all uppercase codepoints in place. This
 * function does not allocate memory. Case mappings that shrink the encoded
 * codepoint are applied and the remainder of the string (including the null
 * terminator) is shifted down; mappings that would grow it are left
 * unchanged, because an in-place operation cannot make the string longer. */
utf8_nonnull utf8_weak void utf8upr(utf8_int8_t *utf8_restrict str);

/* Make a codepoint lower case if possible. */
utf8_constexpr14 utf8_pure utf8_int32_t utf8lwrcodepoint(utf8_int32_t cp);

/* Make a codepoint upper case if possible. */
utf8_constexpr14 utf8_pure utf8_int32_t utf8uprcodepoint(utf8_int32_t cp);

/* Sets out_codepoint to the current utf8 codepoint in str, and returns the
 * address of the previous utf8 codepoint before the current one in str. */
utf8_constexpr14 utf8_nonnull utf8_int8_t *
utf8rcodepoint(const utf8_int8_t *utf8_restrict str,
               utf8_int32_t *utf8_restrict out_codepoint);

/* Duplicate the utf8 string src by getting its size, calling alloc_func_ptr to
 * copy over data to a new buffer, and returning that. Or 0 if alloc_func_ptr
 * returned null. */
utf8_weak utf8_int8_t *utf8dup_ex(const utf8_int8_t *src,
                                  utf8_int8_t *(*alloc_func_ptr)(utf8_int8_t *,
                                                                 size_t),
                                  utf8_int8_t *user_data);

/* Similar to utf8dup_ex, except that at most n bytes of src are copied. If src
 * is longer than n, only n bytes are copied and a null byte is added.
 *
 * Returns a new string if successful, 0 otherwise. */
utf8_weak utf8_int8_t *utf8ndup_ex(const utf8_int8_t *src, size_t n,
                                   utf8_int8_t *(*alloc_func_ptr)(utf8_int8_t *,
                                                                  size_t),
                                   utf8_int8_t *user_data);

/* The utf8sep() function locates, in the utf8 string referenced by *stringp,
 * the first occurrence of any character in the utf8 string delim (or the
 * terminating `\0' character) and replaces it with a `\0'. The location of the
 * next character after the delimiter character (or NULL, if the end of the
 * string was reached) is stored in *stringp. The original value of *stringp is
 * returned.
 * If *stringp is initially NULL, utf8sep() returns NULL.*/
utf8_weak utf8_int8_t *utf8sep(utf8_int8_t ** stringp, const utf8_int8_t *delim);

#undef utf8_weak
#undef utf8_pure
#undef utf8_nonnull

utf8_constexpr14_impl int utf8casecmp(const utf8_int8_t *src1,
                                      const utf8_int8_t *src2) {
  utf8_int32_t src1_lwr_cp = 0, src2_lwr_cp = 0, src1_upr_cp = 0,
               src2_upr_cp = 0, src1_orig_cp = 0, src2_orig_cp = 0;

  for (;;) {
    /* Fast path: both bytes are ASCII, so each is a whole codepoint whose
     * case mapping only touches A-Z and a-z. */
    if ((0 == (0x80 & *src1)) && (0 == (0x80 & *src2))) {
      src1_orig_cp = *src1;
      src2_orig_cp = *src2;
      src1++;
      src2++;

      if ((0 == src1_orig_cp) && (0 == src2_orig_cp)) {
        return 0;
      }

      src1_lwr_cp = ('A' <= src1_orig_cp && 'Z' >= src1_orig_cp)
                        ? src1_orig_cp + 32
                        : src1_orig_cp;
      src2_lwr_cp = ('A' <= src2_orig_cp && 'Z' >= src2_orig_cp)
                        ? src2_orig_cp + 32
                        : src2_orig_cp;
      src1_upr_cp = ('a' <= src1_orig_cp && 'z' >= src1_orig_cp)
                        ? src1_orig_cp - 32
                        : src1_orig_cp;
      src2_upr_cp = ('a' <= src2_orig_cp && 'z' >= src2_orig_cp)
                        ? src2_orig_cp - 32
                        : src2_orig_cp;

      if ((src1_lwr_cp == src2_lwr_cp) || (src1_upr_cp == src2_upr_cp)) {
        continue;
      }
      return src1_lwr_cp - src2_lwr_cp;
    }

    src1 = utf8codepoint(src1, &src1_orig_cp);
    src2 = utf8codepoint(src2, &src2_orig_cp);

    /* lower the srcs if required */
    src1_lwr_cp = utf8lwrcodepoint(src1_orig_cp);
    src2_lwr_cp = utf8lwrcodepoint(src2_orig_cp);

    /* lower the srcs if required */
    src1_upr_cp = utf8uprcodepoint(src1_orig_cp);
    src2_upr_cp = utf8uprcodepoint(src2_orig_cp);

    /* check if the lowered codepoints match */
    if ((0 == src1_orig_cp) && (0 == src2_orig_cp)) {
      return 0;
    } else if ((src1_lwr_cp == src2_lwr_cp) || (src1_upr_cp == src2_upr_cp)) {
      continue;
    }

    /* if they don't match, then we return the difference between the characters
     */
    return src1_lwr_cp - src2_lwr_cp;
  }
}

utf8_int8_t *utf8cat(utf8_int8_t *utf8_restrict dst,
                     const utf8_int8_t *utf8_restrict src) {
  utf8_int8_t *d = dst;
  /* find the null terminating byte in dst */
  while ('\0' != *d) {
    d++;
  }

  /* overwriting the null terminating byte in dst, append src byte-by-byte */
  while ('\0' != *src) {
    *d++ = *src++;
  }

  /* write out a new null terminating byte into dst */
  *d = '\0';

  return dst;
}

utf8_constexpr14_impl utf8_int8_t *utf8chr(const utf8_int8_t *src,
                                           utf8_int32_t chr) {
  utf8_int8_t c[5] = {'\0', '\0', '\0', '\0', '\0'};

  if (0 == chr) {
    /* being asked to return position of null terminating byte, so
     * just run s to the end, and return! */
    while ('\0' != *src) {
      src++;
    }
    return (utf8_int8_t *)src;
  } else if (0 == ((utf8_int32_t)0xffffff80 & chr)) {
    /* 1-byte/7-bit ascii
     * (0b0xxxxxxx) */
    c[0] = (utf8_int8_t)chr;
  } else if (0 == ((utf8_int32_t)0xfffff800 & chr)) {
    /* 2-byte/11-bit utf8 code point
     * (0b110xxxxx 0b10xxxxxx) */
    c[0] = (utf8_int8_t)(0xc0 | (utf8_int8_t)(chr >> 6));
    c[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
  } else if (0 == ((utf8_int32_t)0xffff0000 & chr)) {
    /* 3-byte/16-bit utf8 code point
     * (0b1110xxxx 0b10xxxxxx 0b10xxxxxx) */
    c[0] = (utf8_int8_t)(0xe0 | (utf8_int8_t)(chr >> 12));
    c[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 6) & 0x3f));
    c[2] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
  } else { /* if (0 == ((int)0xffe00000 & chr)) { */
    /* 4-byte/21-bit utf8 code point
     * (0b11110xxx 0b10xxxxxx 0b10xxxxxx 0b10xxxxxx) */
    c[0] = (utf8_int8_t)(0xf0 | (utf8_int8_t)(chr >> 18));
    c[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 12) & 0x3f));
    c[2] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 6) & 0x3f));
    c[3] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
  }

  /* we've made c into a 2 utf8 codepoint string, one for the chr we are
   * seeking, another for the null terminating byte. Now use utf8str to
   * search */
  return utf8str(src, c);
}

utf8_constexpr14_impl int utf8cmp(const utf8_int8_t *src1,
                                  const utf8_int8_t *src2) {
  while (('\0' != *src1) || ('\0' != *src2)) {
    if ((unsigned char)*src1 < (unsigned char)*src2) {
      return -1;
    } else if ((unsigned char)*src1 > (unsigned char)*src2) {
      return 1;
    }

    src1++;
    src2++;
  }

  /* both utf8 strings matched */
  return 0;
}

utf8_constexpr14_impl int utf8coll(const utf8_int8_t *src1,
                                   const utf8_int8_t *src2);

utf8_int8_t *utf8cpy(utf8_int8_t *utf8_restrict dst,
                     const utf8_int8_t *utf8_restrict src) {
  utf8_int8_t *d = dst;

  /* overwriting anything previously in dst, write byte-by-byte
   * from src */
  while ('\0' != *src) {
    *d++ = *src++;
  }

  /* append null terminating byte */
  *d = '\0';

  return dst;
}

utf8_constexpr14_impl size_t utf8cspn(const utf8_int8_t *src,
                                      const utf8_int8_t *reject) {
  size_t chars = 0;

  while ('\0' != *src) {
    const utf8_int8_t *r = reject;
    size_t offset = 0;

    while ('\0' != *r) {
      /* checking that if *r is the start of a utf8 codepoint
       * (it is not 0b10xxxxxx) and we have successfully matched
       * a previous character (0 < offset) - we found a match */
      if ((0x80 != (0xc0 & *r)) && (0 < offset)) {
        return chars;
      } else {
        if (*r == src[offset]) {
          /* part of a utf8 codepoint matched, so move our checking
           * onwards to the next byte */
          offset++;
          r++;
        } else {
          /* r could be in the middle of an unmatching utf8 code point,
           * so we need to march it on to the next character beginning, */

          do {
            r++;
          } while (0x80 == (0xc0 & *r));

          /* reset offset too as we found a mismatch */
          offset = 0;
        }
      }
    }

    /* found a match at the end of *r, so didn't get a chance to test it */
    if (0 < offset) {
      return chars;
    }

    /* the current utf8 codepoint in src did not match reject, but src
     * could have been partway through a utf8 codepoint, so we need to
     * march it onto the next utf8 codepoint starting byte */
    do {
      src++;
    } while ((0x80 == (0xc0 & *src)));
    chars++;
  }

  return chars;
}

utf8_int8_t *utf8dup(const utf8_int8_t *src) {
  return utf8dup_ex(src, utf8_null, utf8_null);
}

utf8_int8_t *utf8dup_ex(const utf8_int8_t *src,
                        utf8_int8_t *(*alloc_func_ptr)(utf8_int8_t *, size_t),
                        utf8_int8_t *user_data) {
  utf8_int8_t *n = utf8_null;

  /* figure out how many bytes (including the terminator) we need to copy first
   */
  size_t bytes = utf8size(src);

  if (alloc_func_ptr) {
    n = alloc_func_ptr(user_data, bytes);
  } else {
#if !defined(UTF8_NO_STD_MALLOC)
    n = (utf8_int8_t *)malloc(bytes);
#else
    return utf8_null;
#endif
  }

  if (utf8_null == n) {
    /* out of memory so we bail */
    return utf8_null;
  } else {
    bytes = 0;

    /* copy src byte-by-byte into our new utf8 string */
    while ('\0' != src[bytes]) {
      n[bytes] = src[bytes];
      bytes++;
    }

    /* append null terminating byte */
    n[bytes] = '\0';
    return n;
  }
}

utf8_constexpr14_impl utf8_int8_t *utf8fry(const utf8_int8_t *str);

utf8_constexpr14_impl size_t utf8len(const utf8_int8_t *str) {
  return utf8nlen(str, SIZE_MAX);
}

utf8_constexpr14_impl size_t utf8nlen(const utf8_int8_t *str, size_t n) {
  const utf8_int8_t *t = str;
  size_t length = 0;

  while ((size_t)(str - t) < n && '\0' != *str) {
    size_t cp_len = 1;

    /* Fast path: an ASCII byte is a whole codepoint. */
    if (0 == (0x80 & *str)) {
      str++;
      length++;
      continue;
    }

    if (0xf0 == (0xf8 & *str)) {
      /* 4-byte utf8 code point (began with 0b11110xxx) */
      cp_len = 4;
    } else if (0xe0 == (0xf0 & *str)) {
      /* 3-byte utf8 code point (began with 0b1110xxxx) */
      cp_len = 3;
    } else if (0xc0 == (0xe0 & *str)) {
      /* 2-byte utf8 code point (began with 0b110xxxxx) */
      cp_len = 2;
    } else { /* if (0x00 == (0x80 & *s)) { */
      /* 1-byte ascii (began with 0b0xxxxxxx) */
      cp_len = 1;
    }

    /* Do not advance past the NUL or the n-byte limit. */
    do {
      str += 1;
    } while (--cp_len && (size_t)(str - t) < n && '\0' != *str);

    if (cp_len && (size_t)(str - t) == n) {
      break;
    }

    /* no matter the bytes we marched s forward by, it was
     * only 1 utf8 codepoint */
    length++;
  }

  return length;
}

utf8_constexpr14_impl int utf8ncasecmp(const utf8_int8_t *src1,
                                       const utf8_int8_t *src2, size_t n) {
  utf8_int32_t src1_lwr_cp = 0, src2_lwr_cp = 0, src1_upr_cp = 0,
               src2_upr_cp = 0, src1_orig_cp = 0, src2_orig_cp = 0;

  do {
    const utf8_int8_t *const s1 = src1;
    const utf8_int8_t *const s2 = src2;

    /* first check that we have enough bytes left in n to contain an entire
     * codepoint */
    if (0 == n) {
      return 0;
    }

    if ((1 == n) && ((0xc0 == (0xe0 & *s1)) || (0xc0 == (0xe0 & *s2)))) {
      const utf8_int32_t c1 = (0xe0 & *s1);
      const utf8_int32_t c2 = (0xe0 & *s2);

      if (c1 != c2) {
        return c1 - c2;
      } else {
        return utf8ncmp(s1, s2, n);
      }
    }

    if ((2 >= n) && ((0xe0 == (0xf0 & *s1)) || (0xe0 == (0xf0 & *s2)))) {
      const utf8_int32_t c1 = (0xf0 & *s1);
      const utf8_int32_t c2 = (0xf0 & *s2);

      if (c1 != c2) {
        return c1 - c2;
      } else {
        return utf8ncmp(s1, s2, n);
      }
    }

    if ((3 >= n) && ((0xf0 == (0xf8 & *s1)) || (0xf0 == (0xf8 & *s2)))) {
      const utf8_int32_t c1 = (0xf8 & *s1);
      const utf8_int32_t c2 = (0xf8 & *s2);

      if (c1 != c2) {
        return c1 - c2;
      } else {
        return utf8ncmp(s1, s2, n);
      }
    }

    src1 = utf8codepoint(src1, &src1_orig_cp);
    src2 = utf8codepoint(src2, &src2_orig_cp);
    n -= utf8codepointsize(src1_orig_cp);

    src1_lwr_cp = utf8lwrcodepoint(src1_orig_cp);
    src2_lwr_cp = utf8lwrcodepoint(src2_orig_cp);

    src1_upr_cp = utf8uprcodepoint(src1_orig_cp);
    src2_upr_cp = utf8uprcodepoint(src2_orig_cp);

    /* check if the lowered codepoints match */
    if ((0 == src1_orig_cp) && (0 == src2_orig_cp)) {
      return 0;
    } else if ((src1_lwr_cp == src2_lwr_cp) || (src1_upr_cp == src2_upr_cp)) {
      continue;
    }

    /* if they don't match, then we return the difference between the characters
     */
    return src1_lwr_cp - src2_lwr_cp;
  } while (0 < n);

  /* both utf8 strings matched */
  return 0;
}

utf8_int8_t *utf8ncat(utf8_int8_t *utf8_restrict dst,
                      const utf8_int8_t *utf8_restrict src, size_t n) {
  utf8_int8_t *d = dst;

  /* find the null terminating byte in dst */
  while ('\0' != *d) {
    d++;
  }

  /* overwriting the null terminating byte in dst, append src byte-by-byte
   * stopping if we run out of space */
  while ((0 != n--) && ('\0' != *src)) {
    *d++ = *src++;
  }

  /* write out a new null terminating byte into dst */
  *d = '\0';

  return dst;
}

utf8_constexpr14_impl int utf8ncmp(const utf8_int8_t *src1,
                                   const utf8_int8_t *src2, size_t n) {
  while ((0 != n--) && (('\0' != *src1) || ('\0' != *src2))) {
    if ((unsigned char)*src1 < (unsigned char)*src2) {
      return -1;
    } else if ((unsigned char)*src1 > (unsigned char)*src2) {
      return 1;
    }

    src1++;
    src2++;
  }

  /* both utf8 strings matched */
  return 0;
}

utf8_int8_t *utf8ncpy(utf8_int8_t *utf8_restrict dst,
                      const utf8_int8_t *utf8_restrict src, size_t n) {
  utf8_int8_t *d = dst;
  size_t index = 0, check_index = 0;

  if (n == 0) {
    return dst;
  }

  /* overwriting anything previously in dst, write byte-by-byte
   * from src */
  for (index = 0; index < n; index++) {
    d[index] = src[index];
    if ('\0' == src[index]) {
      break;
    }
  }

  /* An empty src leaves index at 0, and index - 1 would wrap around. */
  for (check_index = index > 0 ? index - 1 : 0;
       check_index > 0 && 0x80 == (0xc0 & d[check_index]); check_index--) {
    /* just moving the index */
  }

  if (check_index < index &&
      ((index - check_index) < utf8codepointcalcsize(&d[check_index]) ||
       (index - check_index) == n)) {
    index = check_index;
  }

  /* append null terminating byte */
  for (; index < n; index++) {
    d[index] = 0;
  }

  return dst;
}

utf8_int8_t *utf8ndup(const utf8_int8_t *src, size_t n) {
  return utf8ndup_ex(src, n, utf8_null, utf8_null);
}

utf8_int8_t *utf8ndup_ex(const utf8_int8_t *src, size_t n,
                         utf8_int8_t *(*alloc_func_ptr)(utf8_int8_t *, size_t),
                         utf8_int8_t *user_data) {
  utf8_int8_t *c = utf8_null;
  size_t bytes = 0;

  /* Find the end of the string or stop when n is reached */
  while (bytes < n && '\0' != src[bytes]) {
    bytes++;
  }

  /* In case bytes is actually less than n, we need to set it
   * to be used later in the copy byte by byte. */
  n = bytes;

  if (alloc_func_ptr) {
    c = alloc_func_ptr(user_data, bytes + 1);
  } else {
#if !defined(UTF8_NO_STD_MALLOC)
    c = (utf8_int8_t *)malloc(bytes + 1);
#else
    c = utf8_null;
#endif
  }

  if (utf8_null == c) {
    /* out of memory so we bail */
    return utf8_null;
  }

  bytes = 0;

  /* copy src byte-by-byte into our new utf8 string */
  while (bytes < n && '\0' != src[bytes]) {
    c[bytes] = src[bytes];
    bytes++;
  }

  /* append null terminating byte */
  c[bytes] = '\0';
  return c;
}

utf8_constexpr14_impl utf8_int8_t *utf8rchr(const utf8_int8_t *src, utf8_int32_t chr) {

  utf8_int8_t *match = utf8_null;
  utf8_int8_t c[5] = {'\0', '\0', '\0', '\0', '\0'};

  if (0 == chr) {
    /* being asked to return position of null terminating byte, so
     * just run s to the end, and return! */
    while ('\0' != *src) {
      src++;
    }
    return (utf8_int8_t *)src;
  } else if (0 == ((utf8_int32_t)0xffffff80 & chr)) {
    /* 1-byte/7-bit ascii
     * (0b0xxxxxxx) */
    c[0] = (utf8_int8_t)chr;
  } else if (0 == ((utf8_int32_t)0xfffff800 & chr)) {
    /* 2-byte/11-bit utf8 code point
     * (0b110xxxxx 0b10xxxxxx) */
    c[0] = (utf8_int8_t)(0xc0 | (utf8_int8_t)(chr >> 6));
    c[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
  } else if (0 == ((utf8_int32_t)0xffff0000 & chr)) {
    /* 3-byte/16-bit utf8 code point
     * (0b1110xxxx 0b10xxxxxx 0b10xxxxxx) */
    c[0] = (utf8_int8_t)(0xe0 | (utf8_int8_t)(chr >> 12));
    c[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 6) & 0x3f));
    c[2] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
  } else { /* if (0 == ((utf8_int32_t)0xffe00000 & chr)) { */
    /* 4-byte/21-bit utf8 code point
     * (0b11110xxx 0b10xxxxxx 0b10xxxxxx 0b10xxxxxx) */
    c[0] = (utf8_int8_t)(0xf0 | (utf8_int8_t)(chr >> 18));
    c[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 12) & 0x3f));
    c[2] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 6) & 0x3f));
    c[3] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
  }

  /* we've created a 2 utf8 codepoint string in c that is
   * the utf8 character asked for by chr, and a null
   * terminating byte */

  while ('\0' != *src) {
    size_t offset = 0;

    while ((src[offset] == c[offset]) && ('\0' != src[offset])) {
      offset++;
    }

    if ('\0' == c[offset]) {
      /* we found a matching utf8 code point */
      match = (utf8_int8_t *)src;
      src += offset;

      if ('\0' == *src) {
        break;
      }
    } else {
      src += offset;

      /* need to march s along to next utf8 codepoint start
       * (the next byte that doesn't match 0b10xxxxxx) */
      if ('\0' != *src) {
        do {
          src++;
        } while (0x80 == (0xc0 & *src));
      }
    }
  }

  /* return the last match we found (or 0 if no match was found) */
  return match;
}

utf8_constexpr14_impl utf8_int8_t *utf8pbrk(const utf8_int8_t *str,
                                            const utf8_int8_t *accept) {
  while ('\0' != *str) {
    const utf8_int8_t *a = accept;
    size_t offset = 0;

    while ('\0' != *a) {
      /* checking that if *a is the start of a utf8 codepoint
       * (it is not 0b10xxxxxx) and we have successfully matched
       * a previous character (0 < offset) - we found a match */
      if ((0x80 != (0xc0 & *a)) && (0 < offset)) {
        return (utf8_int8_t *)str;
      } else {
        if (*a == str[offset]) {
          /* part of a utf8 codepoint matched, so move our checking
           * onwards to the next byte */
          offset++;
          a++;
        } else {
          /* r could be in the middle of an unmatching utf8 code point,
           * so we need to march it on to the next character beginning, */

          do {
            a++;
          } while (0x80 == (0xc0 & *a));

          /* reset offset too as we found a mismatch */
          offset = 0;
        }
      }
    }

    /* we found a match on the last utf8 codepoint */
    if (0 < offset) {
      return (utf8_int8_t *)str;
    }

    /* the current utf8 codepoint in src did not match accept, but src
     * could have been partway through a utf8 codepoint, so we need to
     * march it onto the next utf8 codepoint starting byte */
    do {
      str++;
    } while ((0x80 == (0xc0 & *str)));
  }

  return utf8_null;
}

utf8_constexpr14_impl size_t utf8size(const utf8_int8_t *str) {
  return utf8size_lazy(str) + 1;
}

utf8_constexpr14_impl size_t utf8size_lazy(const utf8_int8_t *str) {
  return utf8nsize_lazy(str, SIZE_MAX);
}

utf8_constexpr14_impl size_t utf8nsize_lazy(const utf8_int8_t *str, size_t n) {
  size_t size = 0;
  while (size < n && '\0' != str[size]) {
    size++;
  }
  return size;
}

utf8_constexpr14_impl size_t utf8spn(const utf8_int8_t *src,
                                     const utf8_int8_t *accept) {
  size_t chars = 0;

  while ('\0' != *src) {
    const utf8_int8_t *a = accept;
    size_t offset = 0;

    while ('\0' != *a) {
      /* checking that if *r is the start of a utf8 codepoint
       * (it is not 0b10xxxxxx) and we have successfully matched
       * a previous character (0 < offset) - we found a match */
      if ((0x80 != (0xc0 & *a)) && (0 < offset)) {
        /* found a match, so increment the number of utf8 codepoints
         * that have matched and stop checking whether any other utf8
         * codepoints in a match */
        chars++;
        src += offset;
        offset = 0;
        break;
      } else {
        if (*a == src[offset]) {
          offset++;
          a++;
        } else {
          /* a could be in the middle of an unmatching utf8 codepoint,
           * so we need to march it on to the next character beginning, */
          do {
            a++;
          } while (0x80 == (0xc0 & *a));

          /* reset offset too as we found a mismatch */
          offset = 0;
        }
      }
    }

    /* found a match at the end of *a, so didn't get a chance to test it */
    if (0 < offset) {
      chars++;
      src += offset;
      continue;
    }

    /* if a got to its terminating null byte, then we didn't find a match.
     * Return the current number of matched utf8 codepoints */
    if ('\0' == *a) {
      return chars;
    }
  }

  return chars;
}

utf8_constexpr14_impl utf8_int8_t *utf8str(const utf8_int8_t *haystack,
                                           const utf8_int8_t *needle) {
  utf8_int32_t throwaway_codepoint = 0;

  /* if needle has no utf8 codepoints before the null terminating
   * byte then return haystack */
  if ('\0' == *needle) {
    return (utf8_int8_t *)haystack;
  }

  while ('\0' != *haystack) {
    const utf8_int8_t *maybeMatch = haystack;
    const utf8_int8_t *n = needle;

    /* Skip ASCII bytes that cannot begin a match; each is its own codepoint. */
    while ((0 == (0x80 & *haystack)) && ('\0' != *haystack) &&
           (*haystack != *needle)) {
      haystack++;
    }
    if ('\0' == *haystack) {
      break;
    }
    maybeMatch = haystack;

    while (*haystack == *n && (*haystack != '\0' && *n != '\0')) {
      n++;
      haystack++;
    }

    if ('\0' == *n) {
      /* we found the whole utf8 string for needle in haystack at
       * maybeMatch, so return it */
      return (utf8_int8_t *)maybeMatch;
    } else {
      /* h could be in the middle of an unmatching utf8 codepoint,
       * so we need to march it on to the next character beginning
       * starting from the current character */
      haystack = utf8codepoint(maybeMatch, &throwaway_codepoint);
    }
  }

  /* no match */
  return utf8_null;
}

utf8_constexpr14_impl utf8_int8_t *utf8casestr(const utf8_int8_t *haystack,
                                               const utf8_int8_t *needle) {
  /* the needle's first byte lowered if it is ascii, otherwise 0 */
  const utf8_int32_t first = (0 != (0x80 & *needle))            ? 0
                             : ('A' <= *needle && 'Z' >= *needle) ? *needle + 32
                                                                  : *needle;

  /* if needle has no utf8 codepoints before the null terminating
   * byte then return haystack */
  if ('\0' == *needle) {
    return (utf8_int8_t *)haystack;
  }

  for (;;) {
    const utf8_int8_t *maybeMatch = haystack;
    const utf8_int8_t *nextH = haystack;
    const utf8_int8_t *n = needle;
    utf8_int32_t h_cp = 0, n_cp = 0, h_upr_cp = 0, n_upr_cp = 0;

    /* skip ascii bytes that cannot start a match, each is a whole codepoint */
    if (0 != first) {
      for (;;) {
        const utf8_int32_t c = *haystack;
        const int is_ascii = (0 == (0x80 & c)) && (0 != c);
        const utf8_int32_t lowered = ('A' <= c && 'Z' >= c) ? c + 32 : c;

        if (!is_ascii || first == lowered) {
          break;
        }
        haystack++;
      }
      maybeMatch = haystack;
    }

    /* Get the next code point and track it */
    haystack = utf8codepoint(haystack, &h_cp);
    nextH = haystack;
    n = utf8codepoint(n, &n_cp);

    while ((0 != h_cp) && (0 != n_cp)) {
      h_upr_cp = utf8uprcodepoint(h_cp);
      n_upr_cp = utf8uprcodepoint(n_cp);
      h_cp = utf8lwrcodepoint(h_cp);
      n_cp = utf8lwrcodepoint(n_cp);

      /* if we find a mismatch, bail out! Like utf8casecmp, either the lowered
       * or the uppered codepoints matching is enough. */
      if ((h_cp != n_cp) && (h_upr_cp != n_upr_cp)) {
        break;
      }

      haystack = utf8codepoint(haystack, &h_cp);
      n = utf8codepoint(n, &n_cp);
    }

    if (0 == n_cp) {
      /* we found the whole utf8 string for needle in haystack at
       * maybeMatch, so return it */
      return (utf8_int8_t *)maybeMatch;
    }

    if (0 == h_cp) {
      /* no match */
      return utf8_null;
    }

    /* Roll back to the next code point in the haystack to test */
    haystack = nextH;
  }
}

utf8_constexpr14_impl utf8_int8_t *
utf8ncodepoint(const utf8_int8_t *str, utf8_int32_t *out_codepoint,
               size_t n) {
  unsigned char lead = 0, continuation = 0;
  size_t width = 0, index = 0;
  utf8_int32_t codepoint = 0;

  if (0 == n) {
    return utf8_null;
  }

  lead = (unsigned char)str[0];
  if (lead <= 0x7f) {
    width = 1;
    codepoint = (utf8_int32_t)lead;
  } else if ((0xc2 <= lead) && (0xdf >= lead)) {
    width = 2;
    codepoint = (utf8_int32_t)(lead & 0x1f);
  } else if ((0xe0 <= lead) && (0xef >= lead)) {
    width = 3;
    codepoint = (utf8_int32_t)(lead & 0x0f);
  } else if ((0xf0 <= lead) && (0xf4 >= lead)) {
    width = 4;
    codepoint = (utf8_int32_t)(lead & 0x07);
  } else {
    return utf8_null;
  }

  if (n < width) {
    return utf8_null;
  }

  for (index = 1; index < width; index++) {
    continuation = (unsigned char)str[index];
    if (0x80 != (continuation & 0xc0)) {
      return utf8_null;
    }

    if ((1 == index) &&
        (((0xe0 == lead) && (0xa0 > continuation)) ||
         ((0xed == lead) && (0x9f < continuation)) ||
         ((0xf0 == lead) && (0x90 > continuation)) ||
         ((0xf4 == lead) && (0x8f < continuation)))) {
      return utf8_null;
    }

    codepoint = (codepoint << 6) | (utf8_int32_t)(continuation & 0x3f);
  }

  *out_codepoint = codepoint;
  return (utf8_int8_t *)(str + width);
}

utf8_constexpr14_impl utf8_int8_t *
utf8ncasestr(const utf8_int8_t *haystack, size_t haystack_len,
             const utf8_int8_t *needle, size_t needle_len) {
  size_t needle_offset = 0, haystack_offset = 0, haystack_start = 0;
  size_t first_needle_size = 0, match_haystack_offset = 0;
  utf8_int32_t first_lower = 0, first_upper = 0;
  size_t haystack_codepoint_size = 0, needle_codepoint_size = 0;
  utf8_int32_t needle_codepoint = 0, haystack_codepoint = 0;
  const utf8_int8_t *next_codepoint = utf8_null;
  int matches = 0;

  if (0 == needle_len) {
    return (utf8_int8_t *)haystack;
  }

  /* Reject needles that end within, or contain invalid, codepoints. */
  while (needle_offset < needle_len) {
    next_codepoint =
        utf8ncodepoint(needle + needle_offset, &needle_codepoint,
                       needle_len - needle_offset);
    if (utf8_null == next_codepoint) {
      return utf8_null;
    }
    if (0 == needle_offset) {
      first_needle_size = (size_t)(next_codepoint - needle);
      first_lower = utf8lwrcodepoint(needle_codepoint);
      first_upper = utf8uprcodepoint(needle_codepoint);
    }
    needle_offset = (size_t)(next_codepoint - needle);
  }

  haystack_offset = 0;
  while (haystack_offset < haystack_len) {
    haystack_start = haystack_offset;
    next_codepoint =
        utf8ncodepoint(haystack + haystack_offset, &haystack_codepoint,
                       haystack_len - haystack_offset);
    if (utf8_null == next_codepoint) {
      /* Invalid bytes cannot start a match; continue looking after the byte. */
      haystack_offset++;
      continue;
    }

    /* Reuse the decoded candidate and the first codepoint of the needle. */
    haystack_offset = (size_t)(next_codepoint - haystack);
    if ((utf8lwrcodepoint(haystack_codepoint) != first_lower) &&
        (utf8uprcodepoint(haystack_codepoint) != first_upper)) {
      continue;
    }
    match_haystack_offset = haystack_offset;
    needle_offset = first_needle_size;
    matches = 1;

    while (needle_offset < needle_len) {
      next_codepoint =
          utf8ncodepoint(haystack + match_haystack_offset,
                         &haystack_codepoint,
                         haystack_len - match_haystack_offset);
      if (utf8_null == next_codepoint) {
        matches = 0;
        break;
      }
      haystack_codepoint_size =
          (size_t)(next_codepoint - (haystack + match_haystack_offset));

      next_codepoint =
          utf8ncodepoint(needle + needle_offset, &needle_codepoint,
                         needle_len - needle_offset);
      if (utf8_null == next_codepoint) {
        matches = 0;
        break;
      }
      needle_codepoint_size =
          (size_t)(next_codepoint - (needle + needle_offset));

      if ((utf8lwrcodepoint(haystack_codepoint) !=
           utf8lwrcodepoint(needle_codepoint)) &&
          (utf8uprcodepoint(haystack_codepoint) !=
           utf8uprcodepoint(needle_codepoint))) {
        matches = 0;
        break;
      }

      match_haystack_offset += haystack_codepoint_size;
      needle_offset += needle_codepoint_size;
    }

    if (matches) {
      return (utf8_int8_t *)(haystack + haystack_start);
    }
  }

  return utf8_null;
}

utf8_constexpr14_impl utf8_int8_t *utf8valid(const utf8_int8_t *str) {
  return utf8nvalid(str, SIZE_MAX);
}

utf8_constexpr14_impl utf8_int8_t *utf8nvalid(const utf8_int8_t *str,
                                              size_t n) {
  const utf8_int8_t *t = str;
  size_t consumed = 0;

  while ((void)(consumed = (size_t)(str - t)), consumed < n && '\0' != *str) {
    const size_t remaining = n - consumed;

    if (0x00 == (0x80 & *str)) {
      /* 1-byte ascii (began with 0b0xxxxxxx) */
      str += 1;
    } else if (0xf0 == (0xf8 & *str)) {
      /* ensure that there's 4 bytes or more remaining */
      if (remaining < 4) {
        return (utf8_int8_t *)str;
      }

      /* ensure each of the 3 following bytes in this 4-byte
       * utf8 codepoint began with 0b10xxxxxx */
      if ((0x80 != (0xc0 & str[1])) || (0x80 != (0xc0 & str[2])) ||
          (0x80 != (0xc0 & str[3]))) {
        return (utf8_int8_t *)str;
      }

      /* ensure that our utf8 codepoint ended after 4 bytes */
      if ((remaining != 4) && (0x80 == (0xc0 & str[4]))) {
        return (utf8_int8_t *)str;
      }

      /* ensure that the top 5 bits of this 4-byte utf8
       * codepoint were not 0, as then we could have used
       * one of the smaller encodings */
      if ((0 == (0x07 & str[0])) && (0 == (0x30 & str[1]))) {
        return (utf8_int8_t *)str;
      }

      /* ensure that the codepoint is not above U+10FFFF */
      if (((0x07 & str[0]) > 4) ||
          ((4 == (0x07 & str[0])) && (0 != (0x30 & str[1])))) {
        return (utf8_int8_t *)str;
      }

      /* 4-byte utf8 code point (began with 0b11110xxx) */
      str += 4;
    } else if (0xe0 == (0xf0 & *str)) {
      /* ensure that there's 3 bytes or more remaining */
      if (remaining < 3) {
        return (utf8_int8_t *)str;
      }

      /* ensure each of the 2 following bytes in this 3-byte
       * utf8 codepoint began with 0b10xxxxxx */
      if ((0x80 != (0xc0 & str[1])) || (0x80 != (0xc0 & str[2]))) {
        return (utf8_int8_t *)str;
      }

      /* ensure that our utf8 codepoint ended after 3 bytes */
      if ((remaining != 3) && (0x80 == (0xc0 & str[3]))) {
        return (utf8_int8_t *)str;
      }

      /* ensure that the top 5 bits of this 3-byte utf8
       * codepoint were not 0, as then we could have used
       * one of the smaller encodings */
      if ((0 == (0x0f & str[0])) && (0 == (0x20 & str[1]))) {
        return (utf8_int8_t *)str;
      }

      /* ensure that the codepoint is not a surrogate (U+D800..U+DFFF) */
      if ((0x0d == (0x0f & str[0])) && (0 != (0x20 & str[1]))) {
        return (utf8_int8_t *)str;
      }

      /* 3-byte utf8 code point (began with 0b1110xxxx) */
      str += 3;
    } else if (0xc0 == (0xe0 & *str)) {
      /* ensure that there's 2 bytes or more remaining */
      if (remaining < 2) {
        return (utf8_int8_t *)str;
      }

      /* ensure the 1 following byte in this 2-byte
       * utf8 codepoint began with 0b10xxxxxx */
      if (0x80 != (0xc0 & str[1])) {
        return (utf8_int8_t *)str;
      }

      /* ensure that our utf8 codepoint ended after 2 bytes */
      if ((remaining != 2) && (0x80 == (0xc0 & str[2]))) {
        return (utf8_int8_t *)str;
      }

      /* ensure that the top 4 bits of this 2-byte utf8
       * codepoint were not 0, as then we could have used
       * one of the smaller encodings */
      if (0 == (0x1e & str[0])) {
        return (utf8_int8_t *)str;
      }

      /* 2-byte utf8 code point (began with 0b110xxxxx) */
      str += 2;
    } else {
      /* we have an invalid 0b1xxxxxxx utf8 code point entry */
      return (utf8_int8_t *)str;
    }
  }

  return utf8_null;
}

int utf8makevalid(utf8_int8_t *str, const utf8_int32_t replacement) {
  utf8_int8_t *read = str;
  utf8_int8_t *write = read;
  const utf8_int8_t r = (utf8_int8_t)replacement;
  utf8_int32_t codepoint = 0;

  if ((replacement < 1) || (replacement > 0x7f)) {
    /* A negative replacement would be written as an invalid byte, and a
     * zero replacement would terminate the string early. */
    return -1;
  }

  while ('\0' != *read) {
    if ((0xf0 == (0xf8 & *read)) && (0x04 >= (0x07 & *read))) {
      /* ensure each of the 3 following bytes in this 4-byte
       * utf8 codepoint began with 0b10xxxxxx, and that for a
       * leading byte of 0xf4 the second byte does not exceed 0x8f */
      if ((0x80 != (0xc0 & read[1])) || (0x80 != (0xc0 & read[2])) ||
          (0x80 != (0xc0 & read[3])) ||
          ((4 == (0x07 & read[0])) && (0 != (0x30 & read[1])))) {
        *write++ = r;
        read++;
        continue;
      }

      /* 4-byte utf8 code point (began with 0b11110000..0b11110100) */
      (void)utf8codepoint(read, &codepoint);
      if ((0 == codepoint) || (codepoint > 0x10ffff) ||
          ((codepoint >= 0xd800) && (codepoint <= 0xdfff))) {
        /* Invalid scalar values cannot be repaired by re-encoding them. */
        *write++ = r;
        read++;
        continue;
      }
      read += 4;
      write = utf8catcodepoint(write, codepoint, 4);
    } else if (0xe0 == (0xf0 & *read)) {
      /* ensure each of the 2 following bytes in this 3-byte
       * utf8 codepoint began with 0b10xxxxxx */
      if ((0x80 != (0xc0 & read[1])) || (0x80 != (0xc0 & read[2]))) {
        *write++ = r;
        read++;
        continue;
      }

      /* 3-byte utf8 code point (began with 0b1110xxxx) */
      (void)utf8codepoint(read, &codepoint);
      if ((0 == codepoint) ||
          ((codepoint >= 0xd800) && (codepoint <= 0xdfff))) {
        /* An overlong encoding of NUL would terminate the string early, and
         * UTF-16 surrogate code points are not valid Unicode scalars. */
        *write++ = r;
        read++;
        continue;
      }
      read += 3;
      write = utf8catcodepoint(write, codepoint, 3);
    } else if (0xc0 == (0xe0 & *read)) {
      /* ensure the 1 following byte in this 2-byte
       * utf8 codepoint began with 0b10xxxxxx */
      if (0x80 != (0xc0 & read[1])) {
        *write++ = r;
        read++;
        continue;
      }

      /* 2-byte utf8 code point (began with 0b110xxxxx) */
      (void)utf8codepoint(read, &codepoint);
      if (0 == codepoint) {
        /* An overlong encoding of NUL would terminate the string early. */
        *write++ = r;
        read++;
        continue;
      }
      read += 2;
      write = utf8catcodepoint(write, codepoint, 2);
    } else if (0x00 == (0x80 & *read)) {
      /* 1-byte ascii (began with 0b0xxxxxxx) */
      read = utf8codepoint(read, &codepoint);
      write = utf8catcodepoint(write, codepoint, 1);
    } else {
      /* if we got here then we've got a dangling continuation (0b10xxxxxx) */
      *write++ = r;
      read++;
      continue;
    }
  }

  *write = '\0';

  return 0;
}

utf8_constexpr14_impl utf8_int8_t *
utf8codepoint(const utf8_int8_t *utf8_restrict str,
              utf8_int32_t *utf8_restrict out_codepoint) {
  size_t n = 1, i = 1;
  utf8_int32_t cp = (utf8_int32_t)str[0];

  if (0xf0 == (0xf8 & str[0])) {
    /* 4 byte utf8 codepoint */
    n = 4;
    cp = 0x07 & str[0];
  } else if (0xe0 == (0xf0 & str[0])) {
    /* 3 byte utf8 codepoint */
    n = 3;
    cp = 0x0f & str[0];
  } else if (0xc0 == (0xe0 & str[0])) {
    /* 2 byte utf8 codepoint */
    n = 2;
    cp = 0x1f & str[0];
  }

  /* Stop at the NUL if the sequence is truncated. */
  for (i = 1; i < n && '\0' != str[i]; i++) {
    cp = (cp << 6) | (0x3f & str[i]);
  }

  *out_codepoint = cp;
  return (utf8_int8_t *)(str + i);
}

utf8_constexpr14_impl size_t utf8codepointcalcsize(const utf8_int8_t *str) {
  if (0xf0 == (0xf8 & str[0])) {
    /* 4 byte utf8 codepoint */
    return 4;
  } else if (0xe0 == (0xf0 & str[0])) {
    /* 3 byte utf8 codepoint */
    return 3;
  } else if (0xc0 == (0xe0 & str[0])) {
    /* 2 byte utf8 codepoint */
    return 2;
  }

  /* 1 byte utf8 codepoint otherwise */
  return 1;
}

utf8_constexpr14_impl size_t utf8codepointsize(utf8_int32_t chr) {
  if (0 == ((utf8_int32_t)0xffffff80 & chr)) {
    return 1;
  } else if (0 == ((utf8_int32_t)0xfffff800 & chr)) {
    return 2;
  } else if (0 == ((utf8_int32_t)0xffff0000 & chr)) {
    return 3;
  } else { /* if (0 == ((int)0xffe00000 & chr)) { */
    return 4;
  }
}

utf8_constexpr14_impl int utf8codepointvisualwidth(utf8_int32_t chr) {
  /* The null codepoint takes up no visual space. */
  if (0 == chr) {
    return 0;
  }

  /* C0 and C1 control codepoints have no printable representation. */
  if ((chr < 0x20) || ((0x7f <= chr) && (chr < 0xa0))) {
    return -1;
  }

  /* Zero-width combining marks and format codepoints. The ranges follow the
   * widely used wcwidth() tables and cover Unicode general categories Mn, Me
   * and Cf that do not advance the cursor. */
  if (((0x0300 <= chr) && (0x036f >= chr)) ||
      ((0x0483 <= chr) && (0x0486 >= chr)) ||
      ((0x0488 <= chr) && (0x0489 >= chr)) ||
      ((0x0591 <= chr) && (0x05bd >= chr)) || (0x05bf == chr) ||
      ((0x05c1 <= chr) && (0x05c2 >= chr)) ||
      ((0x05c4 <= chr) && (0x05c5 >= chr)) || (0x05c7 == chr) ||
      ((0x0600 <= chr) && (0x0603 >= chr)) ||
      ((0x0610 <= chr) && (0x0615 >= chr)) || (0x061c == chr) ||
      ((0x064b <= chr) && (0x065e >= chr)) || (0x0670 == chr) ||
      ((0x06d6 <= chr) && (0x06e4 >= chr)) ||
      ((0x06e7 <= chr) && (0x06e8 >= chr)) ||
      ((0x06ea <= chr) && (0x06ed >= chr)) || (0x070f == chr) ||
      (0x0711 == chr) || ((0x0730 <= chr) && (0x074a >= chr)) ||
      ((0x07a6 <= chr) && (0x07b0 >= chr)) ||
      ((0x07eb <= chr) && (0x07f3 >= chr)) ||
      ((0x0901 <= chr) && (0x0902 >= chr)) || (0x093c == chr) ||
      ((0x0941 <= chr) && (0x0948 >= chr)) || (0x094d == chr) ||
      ((0x0951 <= chr) && (0x0954 >= chr)) ||
      ((0x0962 <= chr) && (0x0963 >= chr)) || (0x0981 == chr) ||
      (0x09bc == chr) || ((0x09c1 <= chr) && (0x09c4 >= chr)) ||
      (0x09cd == chr) || ((0x09e2 <= chr) && (0x09e3 >= chr)) ||
      ((0x0a01 <= chr) && (0x0a02 >= chr)) || (0x0a3c == chr) ||
      ((0x0a41 <= chr) && (0x0a42 >= chr)) ||
      ((0x0a47 <= chr) && (0x0a48 >= chr)) ||
      ((0x0a4b <= chr) && (0x0a4d >= chr)) ||
      ((0x0a70 <= chr) && (0x0a71 >= chr)) ||
      ((0x0a81 <= chr) && (0x0a82 >= chr)) || (0x0abc == chr) ||
      ((0x0ac1 <= chr) && (0x0ac5 >= chr)) ||
      ((0x0ac7 <= chr) && (0x0ac8 >= chr)) || (0x0acd == chr) ||
      ((0x0ae2 <= chr) && (0x0ae3 >= chr)) || (0x0b01 == chr) ||
      (0x0b3c == chr) || (0x0b3f == chr) ||
      ((0x0b41 <= chr) && (0x0b43 >= chr)) || (0x0b4d == chr) ||
      (0x0b56 == chr) || (0x0b82 == chr) || (0x0bc0 == chr) ||
      (0x0bcd == chr) || ((0x0c3e <= chr) && (0x0c40 >= chr)) ||
      ((0x0c46 <= chr) && (0x0c48 >= chr)) ||
      ((0x0c4a <= chr) && (0x0c4d >= chr)) ||
      ((0x0c55 <= chr) && (0x0c56 >= chr)) || (0x0cbc == chr) ||
      (0x0cbf == chr) || (0x0cc6 == chr) ||
      ((0x0ccc <= chr) && (0x0ccd >= chr)) ||
      ((0x0ce2 <= chr) && (0x0ce3 >= chr)) ||
      ((0x0d41 <= chr) && (0x0d43 >= chr)) || (0x0d4d == chr) ||
      (0x0dca == chr) || ((0x0dd2 <= chr) && (0x0dd4 >= chr)) ||
      (0x0dd6 == chr) || (0x0e31 == chr) ||
      ((0x0e34 <= chr) && (0x0e3a >= chr)) ||
      ((0x0e47 <= chr) && (0x0e4e >= chr)) || (0x0eb1 == chr) ||
      ((0x0eb4 <= chr) && (0x0eb9 >= chr)) ||
      ((0x0ebb <= chr) && (0x0ebc >= chr)) ||
      ((0x0ec8 <= chr) && (0x0ecd >= chr)) ||
      ((0x0f18 <= chr) && (0x0f19 >= chr)) || (0x0f35 == chr) ||
      (0x0f37 == chr) || (0x0f39 == chr) ||
      ((0x0f71 <= chr) && (0x0f7e >= chr)) ||
      ((0x0f80 <= chr) && (0x0f84 >= chr)) ||
      ((0x0f86 <= chr) && (0x0f87 >= chr)) ||
      ((0x0f90 <= chr) && (0x0f97 >= chr)) ||
      ((0x0f99 <= chr) && (0x0fbc >= chr)) || (0x0fc6 == chr) ||
      ((0x102d <= chr) && (0x1030 >= chr)) || (0x1032 == chr) ||
      ((0x1036 <= chr) && (0x1037 >= chr)) || (0x1039 == chr) ||
      ((0x1058 <= chr) && (0x1059 >= chr)) ||
      ((0x1160 <= chr) && (0x11ff >= chr)) || (0x135f == chr) ||
      ((0x1712 <= chr) && (0x1714 >= chr)) ||
      ((0x1732 <= chr) && (0x1734 >= chr)) ||
      ((0x1752 <= chr) && (0x1753 >= chr)) ||
      ((0x1772 <= chr) && (0x1773 >= chr)) ||
      ((0x17b4 <= chr) && (0x17b5 >= chr)) ||
      ((0x17b7 <= chr) && (0x17bd >= chr)) || (0x17c6 == chr) ||
      ((0x17c9 <= chr) && (0x17d3 >= chr)) || (0x17dd == chr) ||
      ((0x180b <= chr) && (0x180d >= chr)) || (0x18a9 == chr) ||
      ((0x1920 <= chr) && (0x1922 >= chr)) ||
      ((0x1927 <= chr) && (0x1928 >= chr)) || (0x1932 == chr) ||
      ((0x1939 <= chr) && (0x193b >= chr)) ||
      ((0x1a17 <= chr) && (0x1a18 >= chr)) ||
      ((0x1b00 <= chr) && (0x1b03 >= chr)) || (0x1b34 == chr) ||
      ((0x1b36 <= chr) && (0x1b3a >= chr)) || (0x1b3c == chr) ||
      (0x1b42 == chr) || ((0x1b6b <= chr) && (0x1b73 >= chr)) ||
      ((0x1dc0 <= chr) && (0x1dca >= chr)) ||
      ((0x1dfe <= chr) && (0x1dff >= chr)) ||
      ((0x200b <= chr) && (0x200f >= chr)) ||
      ((0x202a <= chr) && (0x202e >= chr)) ||
      ((0x2060 <= chr) && (0x2063 >= chr)) ||
      ((0x2066 <= chr) && (0x2069 >= chr)) ||
      ((0x206a <= chr) && (0x206f >= chr)) ||
      ((0x20d0 <= chr) && (0x20ef >= chr)) ||
      ((0x302a <= chr) && (0x302f >= chr)) ||
      ((0x3099 <= chr) && (0x309a >= chr)) || (0xa806 == chr) ||
      (0xa80b == chr) || ((0xa825 <= chr) && (0xa826 >= chr)) ||
      (0xfb1e == chr) || ((0xfe00 <= chr) && (0xfe0f >= chr)) ||
      ((0xfe20 <= chr) && (0xfe23 >= chr)) || (0xfeff == chr) ||
      ((0xfff9 <= chr) && (0xfffb >= chr)) ||
      ((0x10a01 <= chr) && (0x10a03 >= chr)) ||
      ((0x10a05 <= chr) && (0x10a06 >= chr)) ||
      ((0x10a0c <= chr) && (0x10a0f >= chr)) ||
      ((0x10a38 <= chr) && (0x10a3a >= chr)) || (0x10a3f == chr) ||
      (0x16fe4 == chr) ||
      ((0x1d167 <= chr) && (0x1d169 >= chr)) ||
      ((0x1d173 <= chr) && (0x1d182 >= chr)) ||
      ((0x1d185 <= chr) && (0x1d18b >= chr)) ||
      ((0x1d1aa <= chr) && (0x1d1ad >= chr)) ||
      ((0x1d242 <= chr) && (0x1d244 >= chr)) || (0xe0001 == chr) ||
      ((0xe0020 <= chr) && (0xe007f >= chr)) ||
      ((0xe0100 <= chr) && (0xe01ef >= chr))) {
    return 0;
  }

  /* Wide (double-width) codepoints: East Asian scripts and emoji. The ranges
   * cover the W and F classes of EastAsianWidth.txt in Unicode 18. */
  if ((0x1100 <= chr) &&
      (((0x1100 <= chr) && (0x115f >= chr)) ||
       ((0x231a <= chr) && (0x231b >= chr)) || (0x2329 == chr) ||
       (0x232a == chr) || ((0x23e9 <= chr) && (0x23ec >= chr)) ||
       (0x23f0 == chr) || (0x23f3 == chr) ||
       ((0x25fd <= chr) && (0x25fe >= chr)) ||
       ((0x2614 <= chr) && (0x2615 >= chr)) ||
       ((0x2630 <= chr) && (0x2637 >= chr)) ||
       ((0x2648 <= chr) && (0x2653 >= chr)) || (0x267f == chr) ||
       ((0x268a <= chr) && (0x268f >= chr)) || (0x2693 == chr) ||
       (0x26a1 == chr) || ((0x26aa <= chr) && (0x26ab >= chr)) ||
       ((0x26bd <= chr) && (0x26be >= chr)) ||
       ((0x26c4 <= chr) && (0x26c5 >= chr)) || (0x26ce == chr) ||
       (0x26d4 == chr) || (0x26ea == chr) ||
       ((0x26f2 <= chr) && (0x26f3 >= chr)) || (0x26f5 == chr) ||
       (0x26fa == chr) || (0x26fd == chr) || (0x2705 == chr) ||
       ((0x270a <= chr) && (0x270b >= chr)) || (0x2728 == chr) ||
       (0x274c == chr) || (0x274e == chr) ||
       ((0x2753 <= chr) && (0x2755 >= chr)) || (0x2757 == chr) ||
       ((0x2795 <= chr) && (0x2797 >= chr)) || (0x27b0 == chr) ||
       (0x27bf == chr) || ((0x2b1b <= chr) && (0x2b1c >= chr)) ||
       (0x2b50 == chr) || (0x2b55 == chr) ||
       (((0x2e80 <= chr) && (0xa4cf >= chr)) && (0x303f != chr)) ||
       ((0xa960 <= chr) && (0xa97c >= chr)) ||
       ((0xac00 <= chr) && (0xd7a3 >= chr)) ||
       ((0xf900 <= chr) && (0xfaff >= chr)) ||
       ((0xfe10 <= chr) && (0xfe19 >= chr)) ||
       ((0xfe30 <= chr) && (0xfe6f >= chr)) ||
       ((0xff00 <= chr) && (0xff60 >= chr)) ||
       ((0xffe0 <= chr) && (0xffe6 >= chr)) ||
       ((0x16fe0 <= chr) && (0x16fe3 >= chr)) ||
       ((0x16ff0 <= chr) && (0x16ff6 >= chr)) ||
       ((0x17000 <= chr) && (0x18cda >= chr)) ||
       ((0x18cff <= chr) && (0x18d20 >= chr)) ||
       ((0x18d80 <= chr) && (0x18df2 >= chr)) ||
       ((0x18e00 <= chr) && (0x19191 >= chr)) ||
       ((0x191a0 <= chr) && (0x191d2 >= chr)) ||
       ((0x1aff0 <= chr) && (0x1aff3 >= chr)) ||
       ((0x1aff5 <= chr) && (0x1affb >= chr)) ||
       ((0x1affd <= chr) && (0x1affe >= chr)) ||
       ((0x1b000 <= chr) && (0x1b128 >= chr)) || (0x1b132 == chr) ||
       ((0x1b150 <= chr) && (0x1b152 >= chr)) || (0x1b155 == chr) ||
       ((0x1b164 <= chr) && (0x1b168 >= chr)) ||
       ((0x1b170 <= chr) && (0x1b2fb >= chr)) ||
       ((0x1d300 <= chr) && (0x1d356 >= chr)) ||
       ((0x1d360 <= chr) && (0x1d376 >= chr)) || (0x1f004 == chr) ||
       (0x1f0cf == chr) || (0x1f18e == chr) ||
       ((0x1f191 <= chr) && (0x1f19a >= chr)) || (0x1f1ae == chr) ||
       ((0x1f200 <= chr) && (0x1f202 >= chr)) ||
       ((0x1f210 <= chr) && (0x1f23b >= chr)) ||
       ((0x1f240 <= chr) && (0x1f248 >= chr)) ||
       ((0x1f250 <= chr) && (0x1f251 >= chr)) ||
       ((0x1f260 <= chr) && (0x1f265 >= chr)) ||
       ((0x1f300 <= chr) && (0x1f320 >= chr)) ||
       ((0x1f32d <= chr) && (0x1f335 >= chr)) ||
       ((0x1f337 <= chr) && (0x1f37c >= chr)) ||
       ((0x1f37e <= chr) && (0x1f393 >= chr)) ||
       ((0x1f3a0 <= chr) && (0x1f3ca >= chr)) ||
       ((0x1f3cf <= chr) && (0x1f3d3 >= chr)) ||
       ((0x1f3e0 <= chr) && (0x1f3f0 >= chr)) || (0x1f3f4 == chr) ||
       ((0x1f3f8 <= chr) && (0x1f43e >= chr)) || (0x1f440 == chr) ||
       ((0x1f442 <= chr) && (0x1f4fc >= chr)) ||
       ((0x1f4ff <= chr) && (0x1f53d >= chr)) ||
       ((0x1f54b <= chr) && (0x1f54e >= chr)) ||
       ((0x1f550 <= chr) && (0x1f567 >= chr)) || (0x1f57a == chr) ||
       ((0x1f595 <= chr) && (0x1f596 >= chr)) || (0x1f5a4 == chr) ||
       ((0x1f5fb <= chr) && (0x1f64f >= chr)) ||
       ((0x1f680 <= chr) && (0x1f6c5 >= chr)) || (0x1f6cc == chr) ||
       ((0x1f6d0 <= chr) && (0x1f6d2 >= chr)) ||
       ((0x1f6d5 <= chr) && (0x1f6d9 >= chr)) ||
       ((0x1f6dc <= chr) && (0x1f6df >= chr)) ||
       ((0x1f6eb <= chr) && (0x1f6ec >= chr)) ||
       ((0x1f6f4 <= chr) && (0x1f6fc >= chr)) || (0x1f7da == chr) ||
       ((0x1f7e0 <= chr) && (0x1f7eb >= chr)) || (0x1f7f0 == chr) ||
       ((0x1f90c <= chr) && (0x1f93a >= chr)) ||
       ((0x1f93c <= chr) && (0x1f945 >= chr)) ||
       ((0x1f947 <= chr) && (0x1f9ff >= chr)) ||
       ((0x1fa70 <= chr) && (0x1fa7c >= chr)) ||
       ((0x1fa80 <= chr) && (0x1fac6 >= chr)) || (0x1fac8 == chr) ||
       ((0x1facc <= chr) && (0x1fadd >= chr)) ||
       ((0x1fadf <= chr) && (0x1faeb >= chr)) ||
       ((0x1faef <= chr) && (0x1fafa >= chr)) ||
       ((0x20000 <= chr) && (0x2fffd >= chr)) ||
       ((0x30000 <= chr) && (0x3fffd >= chr)))) {
    return 2;
  }

  return 1;
}

utf8_int8_t *utf8catcodepoint(utf8_int8_t *str, utf8_int32_t chr, size_t n) {
  if (0 == ((utf8_int32_t)0xffffff80 & chr)) {
    /* 1-byte/7-bit ascii
     * (0b0xxxxxxx) */
    if (n < 1) {
      return utf8_null;
    }
    str[0] = (utf8_int8_t)chr;
    str += 1;
  } else if (0 == ((utf8_int32_t)0xfffff800 & chr)) {
    /* 2-byte/11-bit utf8 code point
     * (0b110xxxxx 0b10xxxxxx) */
    if (n < 2) {
      return utf8_null;
    }
    str[0] = (utf8_int8_t)(0xc0 | (utf8_int8_t)((chr >> 6) & 0x1f));
    str[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
    str += 2;
  } else if (0 == ((utf8_int32_t)0xffff0000 & chr)) {
    /* 3-byte/16-bit utf8 code point
     * (0b1110xxxx 0b10xxxxxx 0b10xxxxxx) */
    if (n < 3) {
      return utf8_null;
    }
    str[0] = (utf8_int8_t)(0xe0 | (utf8_int8_t)((chr >> 12) & 0x0f));
    str[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 6) & 0x3f));
    str[2] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
    str += 3;
  } else { /* if (0 == ((int)0xffe00000 & chr)) { */
    /* 4-byte/21-bit utf8 code point
     * (0b11110xxx 0b10xxxxxx 0b10xxxxxx 0b10xxxxxx) */
    if (n < 4) {
      return utf8_null;
    }
    str[0] = (utf8_int8_t)(0xf0 | (utf8_int8_t)((chr >> 18) & 0x07));
    str[1] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 12) & 0x3f));
    str[2] = (utf8_int8_t)(0x80 | (utf8_int8_t)((chr >> 6) & 0x3f));
    str[3] = (utf8_int8_t)(0x80 | (utf8_int8_t)(chr & 0x3f));
    str += 4;
  }

  return str;
}

utf8_constexpr14_impl int utf8islower(utf8_int32_t chr) {
  return chr != utf8uprcodepoint(chr);
}

utf8_constexpr14_impl int utf8isupper(utf8_int32_t chr) {
  return chr != utf8lwrcodepoint(chr);
}

void utf8lwr(utf8_int8_t *utf8_restrict str) {
  utf8_int8_t *read = str;
  utf8_int8_t *write = str;

  for (;;) {
    utf8_int32_t cp = 0;
    utf8_int8_t *pn = read;
    utf8_int32_t mapped_cp = 0;
    size_t old_size = 0;
    size_t i = 0;

    /* Fast path: ASCII bytes are whole codepoints, only A-Z change. */
    while ((0 == (0x80 & *read)) && ('\0' != *read)) {
      if ('A' <= *read && 'Z' >= *read) {
        *write = (utf8_int8_t)(*read + 32);
      } else {
        *write = *read;
      }
      read++;
      write++;
    }

    pn = utf8codepoint(read, &cp);
    if (0 == cp) {
      *write = '\0';
      return;
    }

    old_size = (size_t)(pn - read);
    mapped_cp = utf8lwrcodepoint(cp);
    if (mapped_cp != cp &&
        utf8codepointsize(mapped_cp) <= old_size) {
      /* The mapped codepoint encodes to the same or fewer bytes, so it can
       * be written in place. The write cursor never passes the read
       * cursor. */
      write = utf8catcodepoint(write, mapped_cp,
                               utf8codepointsize(mapped_cp));
    } else {
      /* Either there is no mapping, or the mapping would need more bytes
       * than the original codepoint - which an in-place conversion cannot
       * provide - so the original bytes are kept. */
      for (i = 0; i < old_size; i++) {
        write[i] = read[i];
      }
      write += old_size;
    }
    read = pn;
  }
}

void utf8upr(utf8_int8_t *utf8_restrict str) {
  utf8_int8_t *read = str;
  utf8_int8_t *write = str;

  for (;;) {
    utf8_int32_t cp = 0;
    utf8_int8_t *pn = read;
    utf8_int32_t mapped_cp = 0;
    size_t old_size = 0;
    size_t i = 0;

    /* Fast path: ASCII bytes are whole codepoints, only a-z change. */
    while ((0 == (0x80 & *read)) && ('\0' != *read)) {
      if ('a' <= *read && 'z' >= *read) {
        *write = (utf8_int8_t)(*read - 32);
      } else {
        *write = *read;
      }
      read++;
      write++;
    }

    pn = utf8codepoint(read, &cp);
    if (0 == cp) {
      *write = '\0';
      return;
    }

    old_size = (size_t)(pn - read);
    mapped_cp = utf8uprcodepoint(cp);
    if (mapped_cp != cp &&
        utf8codepointsize(mapped_cp) <= old_size) {
      /* The mapped codepoint encodes to the same or fewer bytes, so it can
       * be written in place. The write cursor never passes the read
       * cursor. */
      write = utf8catcodepoint(write, mapped_cp,
                               utf8codepointsize(mapped_cp));
    } else {
      /* Either there is no mapping, or the mapping would need more bytes
       * than the original codepoint - which an in-place conversion cannot
       * provide - so the original bytes are kept. */
      for (i = 0; i < old_size; i++) {
        write[i] = read[i];
      }
      write += old_size;
    }
    read = pn;
  }
}

utf8_constexpr14_impl utf8_int32_t utf8lwrcodepoint(utf8_int32_t cp) {
  if (((0x0041 <= cp) && (0x005a >= cp)) ||
      ((0x00c0 <= cp) && (0x00d6 >= cp)) ||
      ((0x00d8 <= cp) && (0x00de >= cp)) ||
      ((0x0391 <= cp) && (0x03a1 >= cp)) ||
      ((0x03a3 <= cp) && (0x03ab >= cp)) ||
      ((0x0410 <= cp) && (0x042f >= cp))) {
    cp += 32;
  } else if ((0x0400 <= cp) && (0x040f >= cp)) {
    cp += 80;
  } else if ((0x0531 <= cp) && (0x0556 >= cp)) {
    /* Armenian */
    cp += 48;
  } else if ((0x13a0 <= cp) && (0x13ef >= cp)) {
    /* Cherokee to Cherokee Supplement */
    cp += 0x97d0;
  } else if ((0x13f0 <= cp) && (0x13f5 >= cp)) {
    cp += 8;
  } else if (((0x0100 <= cp) && (0x012f >= cp)) ||
             ((0x0132 <= cp) && (0x0137 >= cp)) ||
             ((0x014a <= cp) && (0x0177 >= cp)) ||
             ((0x0182 <= cp) && (0x0185 >= cp)) ||
             ((0x01a0 <= cp) && (0x01a5 >= cp)) ||
             ((0x01de <= cp) && (0x01ef >= cp)) ||
             ((0x01f8 <= cp) && (0x021f >= cp)) ||
             ((0x0222 <= cp) && (0x0233 >= cp)) ||
             ((0x0246 <= cp) && (0x024f >= cp)) ||
             ((0x03d8 <= cp) && (0x03ef >= cp)) ||
             ((0x0460 <= cp) && (0x0481 >= cp)) ||
             ((0x048a <= cp) && (0x04bf >= cp)) ||
             ((0x04d0 <= cp) && (0x04ff >= cp)) ||
             /* Cyrillic Supplement: even codepoints are uppercase */
             ((0x0500 <= cp) && (0x052e >= cp)) ||
             /* Latin Extended-C: even=upper ranges */
             ((0x2c60 <= cp) && (0x2c61 >= cp)) ||
             ((0x2c72 <= cp) && (0x2c73 >= cp)) ||
             /* Latin Extended-D: even=upper ranges */
             ((0xa722 <= cp) && (0xa72f >= cp)) ||
             ((0xa732 <= cp) && (0xa76f >= cp)) ||
             ((0xa77e <= cp) && (0xa787 >= cp)) ||
             ((0xa790 <= cp) && (0xa793 >= cp)) ||
             ((0xa796 <= cp) && (0xa7a9 >= cp)) ||
             ((0xa7b4 <= cp) && (0xa7c3 >= cp))) {
    cp |= 0x1;
  } else if (((0x0139 <= cp) && (0x0148 >= cp)) ||
             ((0x0179 <= cp) && (0x017e >= cp)) ||
             ((0x01af <= cp) && (0x01b0 >= cp)) ||
             ((0x01b3 <= cp) && (0x01b6 >= cp)) ||
             ((0x01cd <= cp) && (0x01dc >= cp)) ||
             ((0x04c1 <= cp) && (0x04ce >= cp))) {
    cp += 1;
    cp &= ~0x1;
  } else {
    switch (cp) {
    default:
      break;
    case 0x0178:
      cp = 0x00ff;
      break;
    case 0x04c0:
      cp = 0x04cf;
      break;
    case 0x0243:
      cp = 0x0180;
      break;
    case 0x018e:
      cp = 0x01dd;
      break;
    case 0x023d:
      cp = 0x019a;
      break;
    case 0x0220:
      cp = 0x019e;
      break;
    case 0x01b7:
      cp = 0x0292;
      break;
    case 0x01c4:
      cp = 0x01c6;
      break;
    case 0x01c7:
      cp = 0x01c9;
      break;
    case 0x01ca:
      cp = 0x01cc;
      break;
    case 0x01f1:
      cp = 0x01f3;
      break;
    case 0x01f7:
      cp = 0x01bf;
      break;
    case 0x0187:
      cp = 0x0188;
      break;
    case 0x018b:
      cp = 0x018c;
      break;
    case 0x0191:
      cp = 0x0192;
      break;
    case 0x0198:
      cp = 0x0199;
      break;
    case 0x01a7:
      cp = 0x01a8;
      break;
    case 0x01ac:
      cp = 0x01ad;
      break;
    case 0x01b8:
      cp = 0x01b9;
      break;
    case 0x01bc:
      cp = 0x01bd;
      break;
    case 0x01f4:
      cp = 0x01f5;
      break;
    case 0x023b:
      cp = 0x023c;
      break;
    case 0x0241:
      cp = 0x0242;
      break;
    case 0x03fd:
      cp = 0x037b;
      break;
    case 0x03fe:
      cp = 0x037c;
      break;
    case 0x03ff:
      cp = 0x037d;
      break;
    case 0x037f:
      cp = 0x03f3;
      break;
    case 0x0386:
      cp = 0x03ac;
      break;
    case 0x0388:
      cp = 0x03ad;
      break;
    case 0x0389:
      cp = 0x03ae;
      break;
    case 0x038a:
      cp = 0x03af;
      break;
    case 0x038c:
      cp = 0x03cc;
      break;
    case 0x038e:
      cp = 0x03cd;
      break;
    case 0x038f:
      cp = 0x03ce;
      break;
    case 0x0370:
      cp = 0x0371;
      break;
    case 0x0372:
      cp = 0x0373;
      break;
    case 0x0376:
      cp = 0x0377;
      break;
    case 0x03f4:
      cp = 0x03b8;
      break;
    case 0x03cf:
      cp = 0x03d7;
      break;
    case 0x03f9:
      cp = 0x03f2;
      break;
    case 0x03f7:
      cp = 0x03f8;
      break;
    case 0x03fa:
      cp = 0x03fb;
      break;
    /* Latin Extended-C individual mappings */
    case 0x2c60:
      cp = 0x2c61;
      break;
    case 0x2c62:
      cp = 0x026b;
      break;
    case 0x2c63:
      cp = 0x1d7d;
      break;
    case 0x2c64:
      cp = 0x027d;
      break;
    /* Latin Extended-C odd=upper pairs (upper odd -> lower even = upper+1) */
    case 0x2c67:
      cp = 0x2c68;
      break;
    case 0x2c69:
      cp = 0x2c6a;
      break;
    case 0x2c6b:
      cp = 0x2c6c;
      break;
    case 0x2c75:
      cp = 0x2c76;
      break;
    case 0x2c6d:
      cp = 0x0251;
      break;
    case 0x2c6e:
      cp = 0x0271;
      break;
    case 0x2c6f:
      cp = 0x0250;
      break;
    case 0x2c70:
      cp = 0x0252;
      break;
    /* Latin Extended-D individual mappings */
    /* Odd=upper pairs: A779->A77A, A77B->A77C, A78B->A78C */
    case 0xa779:
      cp = 0xa77a;
      break;
    case 0xa77b:
      cp = 0xa77c;
      break;
    case 0xa78b:
      cp = 0xa78c;
      break;
    case 0xa77d:
      cp = 0x1d79;
      break;
    case 0xa78d:
      cp = 0x0265;
      break;
    case 0xa7aa:
      cp = 0x0266;
      break;
    case 0xa7ab:
      cp = 0x025c;
      break;
    case 0xa7ac:
      cp = 0x0261;
      break;
    case 0xa7ad:
      cp = 0x026c;
      break;
    case 0xa7ae:
      cp = 0x026a;
      break;
    case 0xa7b0:
      cp = 0x029e;
      break;
    case 0xa7b1:
      cp = 0x0287;
      break;
    case 0xa7b2:
      cp = 0x029d;
      break;
    case 0xa7b3:
      cp = 0xab53;
      break;
    /* U+1C80..U+1C88 are historic lowercase Cyrillic forms; already lowercase */
    }
  }

  return cp;
}

utf8_constexpr14_impl utf8_int32_t utf8uprcodepoint(utf8_int32_t cp) {
  if (((0x0061 <= cp) && (0x007a >= cp)) ||
      ((0x00e0 <= cp) && (0x00f6 >= cp)) ||
      ((0x00f8 <= cp) && (0x00fe >= cp)) ||
      ((0x03b1 <= cp) && (0x03c1 >= cp)) ||
      ((0x03c3 <= cp) && (0x03cb >= cp)) ||
      ((0x0430 <= cp) && (0x044f >= cp))) {
    cp -= 32;
  } else if ((0x0450 <= cp) && (0x045f >= cp)) {
    cp -= 80;
  } else if ((0x0561 <= cp) && (0x0586 >= cp)) {
    /* Armenian */
    cp -= 48;
  } else if ((0xab70 <= cp) && (0xabbf >= cp)) {
    /* Cherokee Supplement to Cherokee */
    cp -= 0x97d0;
  } else if ((0x13f8 <= cp) && (0x13fd >= cp)) {
    cp -= 8;
  } else if (((0x0100 <= cp) && (0x012f >= cp)) ||
             ((0x0132 <= cp) && (0x0137 >= cp)) ||
             ((0x014a <= cp) && (0x0177 >= cp)) ||
             ((0x0182 <= cp) && (0x0185 >= cp)) ||
             ((0x01a0 <= cp) && (0x01a5 >= cp)) ||
             ((0x01de <= cp) && (0x01ef >= cp)) ||
             ((0x01f8 <= cp) && (0x021f >= cp)) ||
             ((0x0222 <= cp) && (0x0233 >= cp)) ||
             ((0x0246 <= cp) && (0x024f >= cp)) ||
             ((0x03d8 <= cp) && (0x03ef >= cp)) ||
             ((0x0460 <= cp) && (0x0481 >= cp)) ||
             ((0x048a <= cp) && (0x04bf >= cp)) ||
             ((0x04d0 <= cp) && (0x04ff >= cp)) ||
             /* Cyrillic Supplement: odd codepoints are lowercase (even=upper) */
             ((0x0501 <= cp) && (0x052f >= cp)) ||
             /* Latin Extended-C: odd=lower ranges (even=upper) */
             ((0x2c73 <= cp) && (0x2c73 >= cp)) ||
             /* Latin Extended-D: odd=lower ranges (even=upper) */
             ((0xa722 <= cp) && (0xa72f >= cp)) ||
             ((0xa732 <= cp) && (0xa76f >= cp)) ||
             ((0xa77e <= cp) && (0xa787 >= cp)) ||
             ((0xa790 <= cp) && (0xa793 >= cp)) ||
             ((0xa796 <= cp) && (0xa7a9 >= cp)) ||
             ((0xa7b4 <= cp) && (0xa7c3 >= cp))) {
    cp &= ~0x1;
  } else if (((0x0139 <= cp) && (0x0148 >= cp)) ||
             ((0x0179 <= cp) && (0x017e >= cp)) ||
             ((0x01af <= cp) && (0x01b0 >= cp)) ||
             ((0x01b3 <= cp) && (0x01b6 >= cp)) ||
             ((0x01cd <= cp) && (0x01dc >= cp)) ||
             ((0x04c1 <= cp) && (0x04ce >= cp))) {
    cp -= 1;
    cp |= 0x1;
  } else {
    switch (cp) {
    default:
      break;
    case 0x00ff:
      cp = 0x0178;
      break;
    case 0x04cf:
      cp = 0x04c0;
      break;
    case 0x03c2:
      /* final sigma has no uppercase form of its own */
      cp = 0x03a3;
      break;
    case 0x0180:
      cp = 0x0243;
      break;
    case 0x01dd:
      cp = 0x018e;
      break;
    case 0x019a:
      cp = 0x023d;
      break;
    case 0x019e:
      cp = 0x0220;
      break;
    case 0x0292:
      cp = 0x01b7;
      break;
    case 0x01c6:
      cp = 0x01c4;
      break;
    case 0x01c9:
      cp = 0x01c7;
      break;
    case 0x01cc:
      cp = 0x01ca;
      break;
    case 0x01f3:
      cp = 0x01f1;
      break;
    case 0x01bf:
      cp = 0x01f7;
      break;
    case 0x0188:
      cp = 0x0187;
      break;
    case 0x018c:
      cp = 0x018b;
      break;
    case 0x0192:
      cp = 0x0191;
      break;
    case 0x0199:
      cp = 0x0198;
      break;
    case 0x01a8:
      cp = 0x01a7;
      break;
    case 0x01ad:
      cp = 0x01ac;
      break;
    case 0x01b9:
      cp = 0x01b8;
      break;
    case 0x01bd:
      cp = 0x01bc;
      break;
    case 0x01f5:
      cp = 0x01f4;
      break;
    case 0x023c:
      cp = 0x023b;
      break;
    case 0x0242:
      cp = 0x0241;
      break;
    case 0x037b:
      cp = 0x03fd;
      break;
    case 0x037c:
      cp = 0x03fe;
      break;
    case 0x037d:
      cp = 0x03ff;
      break;
    case 0x03f3:
      cp = 0x037f;
      break;
    case 0x03ac:
      cp = 0x0386;
      break;
    case 0x03ad:
      cp = 0x0388;
      break;
    case 0x03ae:
      cp = 0x0389;
      break;
    case 0x03af:
      cp = 0x038a;
      break;
    case 0x03cc:
      cp = 0x038c;
      break;
    case 0x03cd:
      cp = 0x038e;
      break;
    case 0x03ce:
      cp = 0x038f;
      break;
    case 0x0371:
      cp = 0x0370;
      break;
    case 0x0373:
      cp = 0x0372;
      break;
    case 0x0377:
      cp = 0x0376;
      break;
    case 0x03d1:
      cp = 0x0398;
      break;
    case 0x03d7:
      cp = 0x03cf;
      break;
    case 0x03f2:
      cp = 0x03f9;
      break;
    case 0x03f8:
      cp = 0x03f7;
      break;
    case 0x03fb:
      cp = 0x03fa;
      break;
    /* Latin Extended-C individual reverse mappings (lowercase -> uppercase) */
    case 0x2c61:
      cp = 0x2c60;
      break;
    /* Latin Extended-C even=lower (odd=upper) pairs: upr(even) = even-1 */
    case 0x2c68:
      cp = 0x2c67;
      break;
    case 0x2c6a:
      cp = 0x2c69;
      break;
    case 0x2c6c:
      cp = 0x2c6b;
      break;
    case 0x2c73:
      cp = 0x2c72;
      break;
    case 0x2c76:
      cp = 0x2c75;
      break;
    case 0x026b:
      cp = 0x2c62;
      break;
    case 0x1d7d:
      cp = 0x2c63;
      break;
    case 0x027d:
      cp = 0x2c64;
      break;
    case 0x0251:
      cp = 0x2c6d;
      break;
    case 0x0271:
      cp = 0x2c6e;
      break;
    case 0x0250:
      cp = 0x2c6f;
      break;
    case 0x0252:
      cp = 0x2c70;
      break;
    /* Latin Extended-D individual reverse mappings */
    /* Even=lower (odd=upper) pairs: upr(even) = even-1 */
    case 0xa77a:
      cp = 0xa779;
      break;
    case 0xa77c:
      cp = 0xa77b;
      break;
    case 0xa78c:
      cp = 0xa78b;
      break;
    case 0x1d79:
      cp = 0xa77d;
      break;
    case 0x0265:
      cp = 0xa78d;
      break;
    case 0x0266:
      cp = 0xa7aa;
      break;
    case 0x025c:
      cp = 0xa7ab;
      break;
    case 0x0261:
      cp = 0xa7ac;
      break;
    case 0x026c:
      cp = 0xa7ad;
      break;
    case 0x026a:
      cp = 0xa7ae;
      break;
    case 0x029e:
      cp = 0xa7b0;
      break;
    case 0x0287:
      cp = 0xa7b1;
      break;
    case 0x029d:
      cp = 0xa7b2;
      break;
    case 0xab53:
      cp = 0xa7b3;
      break;
    /* Cyrillic Extended-C: historic lowercase -> Cyrillic uppercase */
    case 0x1c80:
      cp = 0x0412;
      break;
    case 0x1c81:
      cp = 0x0414;
      break;
    case 0x1c82:
      cp = 0x041e;
      break;
    case 0x1c83:
      cp = 0x0421;
      break;
    case 0x1c84:
    case 0x1c85:
      cp = 0x0422;
      break;
    case 0x1c86:
      cp = 0x042a;
      break;
    case 0x1c87:
      cp = 0x0462;
      break;
    case 0x1c88:
      cp = 0xa64a;
      break;
    }
  }

  return cp;
}

utf8_constexpr14_impl utf8_int8_t *
utf8rcodepoint(const utf8_int8_t *utf8_restrict str,
               utf8_int32_t *utf8_restrict out_codepoint) {
  const utf8_int8_t *s = (const utf8_int8_t *)str;

  /* utf8codepoint stops at a NUL, so a truncated sequence is not over-read. */
  (void)utf8codepoint(s, out_codepoint);

  do {
    s--;
  } while ((0 != (0x80 & s[0])) && (0x80 == (0xc0 & s[0])));

  return (utf8_int8_t *)s;
}

utf8_int8_t *
utf8sep(utf8_int8_t ** stringp, const utf8_int8_t *delim)
{ utf8_int8_t *p, *t;

  if ((utf8_null == stringp) || (utf8_null == *stringp) || (utf8_null == delim)) {
    return utf8_null;
  }

  t = *stringp;
  p = utf8pbrk(t, delim);
  if (utf8_null != p) {
    *stringp = p + utf8codepointcalcsize(p);
    *p = '\0';
  } else {
    *stringp = utf8_null;
  }
  return t;
}

#undef utf8_restrict
#undef utf8_constexpr14
#undef utf8_null

#ifdef utf8_cplusplus
} /* extern "C" */
#endif

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

#endif /* SHEREDOM_UTF8_H_INCLUDED */
