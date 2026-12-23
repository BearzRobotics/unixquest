#ifndef MYSTR_H
#define MYSTR_H

/* Number of characters before the terminating '\0'. */
int str_length(const char *s);

/* Copy src, including its '\0', into dst. dst must be big enough. */
void str_copy(char *dst, const char *src);

/* Reverse the text in place. */
void str_reverse(char *s);

/* Turn lower-case letters a-z into capitals, in place. Leave everything else alone. */
void str_upper(char *s);

#endif
