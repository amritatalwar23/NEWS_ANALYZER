/*
 * ============================================================
 * FILE: article.h
 * PURPOSE: Defines the Article data structure and declares
 *          all functions that work with articles.
 *
 * WHY A HEADER FILE?
 *   Any file that wants to use Articles just writes:
 *       #include "article.h"
 *   and gets access to the struct and all function prototypes.
 *   This keeps our code modular and organized.
 * ============================================================
 */

/*
 * ---- WHAT IS AN INCLUDE GUARD? ----
 * #ifndef ARTICLE_H means "if ARTICLE_H is NOT defined yet..."
 * #define ARTICLE_H   means "now define it"
 * #endif             means "end of the guarded section"
 *
 * WHY DO WE NEED THIS?
 * If two files both #include "article.h", without this guard,
 * the compiler would see the struct definition TWICE and throw
 * a "redefinition" error. The guard prevents that.
 * This is called an "include guard" or "header guard."
 */
#ifndef ARTICLE_H
#define ARTICLE_H

/* ---- CONSTANTS ----
 * These define the maximum sizes for strings inside our Article.
 * We use fixed-size character arrays for now (not dynamic memory).
 * Phase 3 (Dynamic Array) will handle growing storage.
 *
 * WHY FIXED SIZES?
 * C does not have a built-in "string" type like Python.
 * A string in C is an array of characters ending with '\0' (null).
 * We must decide the maximum length upfront when using arrays.
 */
#define MAX_HEADLINE_LEN   256   /* Max characters in a headline    */
#define MAX_CONTENT_LEN   1024   /* Max characters in article body  */
#define MAX_SOURCE_LEN      64   /* Max characters in source name   */
#define MAX_DATE_LEN        32   /* Max characters in date string   */
#define MAX_KEYWORDS        10   /* Max keywords per article        */
#define MAX_KEYWORD_LEN     64   /* Max characters per keyword      */
#define MAX_ARTICLES       100   /* Max articles we can store       */

/*
 * ---- THE ARTICLE STRUCT ----
 *
 * WHAT IS A STRUCT?
 * A struct groups related variables together.
 * Once defined, "Article" becomes a NEW DATA TYPE we can use,
 * just like int or float.
 *
 * WHAT IS typedef?
 * Without typedef, you'd have to write "struct Article a;"
 * With typedef, you can just write "Article a;"
 * typedef creates a shorter alias for the type name.
 *
 * MEMORY LAYOUT (approximate):
 * Each Article variable will occupy:
 *   id              →    4 bytes  (int)
 *   headline        →  256 bytes  (char array)
 *   content         → 1024 bytes  (char array)
 *   source          →   64 bytes  (char array)
 *   date            →   32 bytes  (char array)
 *   priority_score  →    4 bytes  (float)
 *   keywords        →  640 bytes  (10 keywords × 64 chars each)
 *   keyword_count   →    4 bytes  (int)
 *   group_id        →    4 bytes  (int)
 *                   = ~2032 bytes per article (~2 KB)
 */
typedef struct {

    int id;                               /* Unique number for each article     */
    char headline[MAX_HEADLINE_LEN];      /* The title/headline of the article  */
    char content[MAX_CONTENT_LEN];        /* The main body of the article       */
    char source[MAX_SOURCE_LEN];          /* e.g., "BBC News", "TechCrunch"     */
    char date[MAX_DATE_LEN];              /* e.g., "2026-11-28"                 */
    float priority_score;                 /* 0.0 to 10.0 (used in Phase 8)      */

    /*
     * keywords is a 2D array:
     *   - 10 rows    (up to 10 keywords per article)
     *   - 64 columns (each keyword up to 64 characters)
     * Think of it as a table with 10 rows and 64 columns.
     */
    char keywords[MAX_KEYWORDS][MAX_KEYWORD_LEN];
    int  keyword_count;                   /* How many keywords are filled in    */

    int  group_id;                        /* Which cluster this belongs to.     */
                                          /* -1 means "not yet grouped"         */
                                          /* Set during Phase 12 (BFS/DFS)      */

} Article;


/* ============================================================
 * FUNCTION PROTOTYPES
 * These declare what functions exist. The actual code is
 * in article.c. Including this .h file gives you access
 * to all these functions.
 * ============================================================
 */

/*
 * init_article: Sets all fields of an Article to safe empty values.
 * WHY? Uninitialized variables in C contain random "garbage" values.
 * We always initialize before use to avoid bugs.
 *
 * Parameter: Article *a  → a POINTER to an Article
 * What is a pointer? A pointer stores a MEMORY ADDRESS.
 * Instead of copying the whole Article, we pass its address
 * so the function can modify the original.
 */
void init_article(Article *a);

/*
 * create_article: Fills in an Article with the given data.
 * Returns a fully populated Article.
 */
Article create_article(int id,
                       const char *headline,
                       const char *content,
                       const char *source,
                       const char *date,
                       float priority_score);

/*
 * add_keyword: Adds a keyword to an article's keyword list.
 * Does nothing if the article already has MAX_KEYWORDS keywords.
 */
void add_keyword(Article *a, const char *keyword);

/*
 * display_article: Prints ALL details of an article (verbose).
 */
void display_article(const Article *a);

/*
 * display_article_brief: Prints a one-line summary of the article.
 * Useful for showing lists of articles.
 */
void display_article_brief(const Article *a);

/*
 * load_sample_articles: Fills the given array with 20 sample articles.
 * Returns the number of articles loaded.
 * This is our built-in test dataset.
 */
int load_sample_articles(Article *articles, int max_count);

#endif  /* ARTICLE_H */
