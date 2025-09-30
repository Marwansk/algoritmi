#ifndef edit_distance_h_jfkculvlcglvugvjh
#define edit_distance_h_jfkculvlcglvugvjh

/**
 * Recursive version of the edit-distance algorithm
 * Calculates the minimum number of edits to transform one word to another.
 * @param s1 First string
 * @param s2 Second string
 * @return Minimum edit distance
 */
int edit_distance(const char *s1, const char *s2);

/**
 * Dynamic programming version of the edit-distance algorithm
 * Uses memoization for efficiency.
 * @param s1 First string
 * @param s2 Second string
 * @return Minimum edit distance
 */
int edit_distance_dyn(const char *s1, const char *s2);

#endif