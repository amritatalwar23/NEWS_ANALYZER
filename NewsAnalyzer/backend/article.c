/*
 * ============================================================
 * FILE: article.c
 * PURPOSE: Implements all functions declared in article.h
 *
 * RULE: This file contains the actual CODE.
 *       article.h contains the DECLARATIONS (what exists).
 *       article.c contains the DEFINITIONS (what it does).
 * ============================================================
 */

#include <stdio.h>      /* printf()                    */
#include <stdlib.h>     /* NULL, malloc() (later)      */
#include <string.h>     /* strlen(), strncpy(), strcmp() */

/*
 * We include our OWN header with quotes "", not angle brackets <>.
 * <> → system/library headers (compiler knows where they are)
 * "" → our own project headers (in the same directory)
 */
#include "article.h"


/* ============================================================
 * FUNCTION: init_article
 *
 * WHAT IT DOES:
 *   Sets every field of an Article to a safe "empty" state.
 *
 * WHY THIS MATTERS:
 *   In C, when you create a variable, it contains RANDOM GARBAGE
 *   from whatever was in memory before. This can cause bugs.
 *   We always "zero out" / initialize before using a struct.
 *
 * THE PARAMETER: Article *a
 *   This is a POINTER — it stores the MEMORY ADDRESS of an Article.
 *
 *   Think of memory like a row of numbered boxes:
 *   Box 100: [id field]
 *   Box 104: [headline starts here...]
 *
 *   When we write "Article *a", 'a' stores the number "100" —
 *   the address where the Article lives.
 *
 *   To access the actual Article through the pointer, we use
 *   the ARROW OPERATOR  (a->id) or DEREFERENCE (*a).id
 *   Both mean "go to the address stored in 'a', then access field"
 * ============================================================
 */
void init_article(Article *a) {
    /*
     * Safety check: if the pointer is NULL (address = 0),
     * there's no Article to initialize. We return immediately.
     * NULL means "this pointer points to nothing."
     */
    if (a == NULL) {
        return;
    }

    a->id             = -1;      /* -1 means "no valid ID assigned yet" */
    a->priority_score = 0.0f;    /* 0.0f → float literal (f suffix)     */
    a->keyword_count  = 0;
    a->group_id       = -1;      /* -1 means "not yet grouped"           */

    /*
     * memset fills a block of memory with a specific byte value.
     * memset(destination, value, number_of_bytes)
     *
     * Here we fill the entire headline[] array with '\0' (null bytes).
     * In C, a string ends at the first '\0'. By filling everything
     * with '\0', we ensure the string starts empty.
     *
     * This is safer than leaving random values in the array.
     */
    memset(a->headline, '\0', MAX_HEADLINE_LEN);
    memset(a->content,  '\0', MAX_CONTENT_LEN);
    memset(a->source,   '\0', MAX_SOURCE_LEN);
    memset(a->date,     '\0', MAX_DATE_LEN);

    /*
     * For the 2D keywords array, we clear the entire block.
     * sizeof(a->keywords) = MAX_KEYWORDS * MAX_KEYWORD_LEN bytes
     */
    memset(a->keywords, '\0', sizeof(a->keywords));
}


/* ============================================================
 * FUNCTION: create_article
 *
 * WHAT IT DOES:
 *   Creates and returns a fully populated Article.
 *
 * HOW IT WORKS:
 *   1. Creates a local Article variable (on the "stack")
 *   2. Calls init_article to zero it out
 *   3. Copies provided data into each field
 *   4. Returns the Article (C copies it by value)
 *
 * WHAT IS strncpy?
 *   strncpy(destination, source, max_chars)
 *   It copies a string from source to destination,
 *   but copies AT MOST max_chars characters.
 *   This prevents BUFFER OVERFLOW — one of the most dangerous
 *   bugs in C, where writing past the end of an array corrupts
 *   other memory. Always use strncpy, never strcpy.
 *
 * WHY max_chars - 1?
 *   We subtract 1 to leave room for the '\0' null terminator.
 *   Every C string must end with '\0' so functions know where
 *   the string ends.
 * ============================================================
 */
Article create_article(int id,
                       const char *headline,
                       const char *content,
                       const char *source,
                       const char *date,
                       float priority_score) {

    /* Create a local Article on the stack */
    Article a;

    /* Zero out all fields first (good habit) */
    init_article(&a);  /* &a means "address of a" — passes the pointer */

    /* Fill in the fields */
    a.id             = id;
    a.priority_score = priority_score;

    /*
     * strncpy copies a string safely.
     * We always leave 1 byte for the '\0' terminator.
     * Note: a.headline is an array — its name IS its address,
     * so we don't need & here.
     */
    strncpy(a.headline, headline, MAX_HEADLINE_LEN - 1);
    strncpy(a.content,  content,  MAX_CONTENT_LEN  - 1);
    strncpy(a.source,   source,   MAX_SOURCE_LEN   - 1);
    strncpy(a.date,     date,     MAX_DATE_LEN     - 1);

    /*
     * Return the Article by VALUE.
     * C copies the entire struct and returns the copy.
     * This is fine for now. In Phase 3, we'll store articles
     * in a Dynamic Array to avoid making many copies.
     */
    return a;
}


/* ============================================================
 * FUNCTION: add_keyword
 *
 * WHAT IT DOES:
 *   Adds one keyword string to the article's keyword list.
 *   Does nothing if the list is already full.
 * ============================================================
 */
void add_keyword(Article *a, const char *keyword) {
    /* Safety checks */
    if (a == NULL || keyword == NULL) return;

    /* Check if we still have space for more keywords */
    if (a->keyword_count >= MAX_KEYWORDS) {
        printf("[WARNING] Article %d already has max keywords (%d). "
               "Cannot add: %s\n", a->id, MAX_KEYWORDS, keyword);
        return;
    }

    /*
     * a->keywords is a 2D array.
     * a->keywords[0] is the first keyword (a char array of 64 chars)
     * a->keywords[1] is the second keyword, and so on.
     *
     * a->keyword_count tells us the index of the NEXT empty slot.
     * After adding, we increment keyword_count.
     */
    strncpy(a->keywords[a->keyword_count], keyword, MAX_KEYWORD_LEN - 1);
    a->keyword_count++;
}


/* ============================================================
 * FUNCTION: display_article
 *
 * WHAT IT DOES:
 *   Prints all details of a single article, formatted nicely.
 *
 * NOTE: The parameter is "const Article *a" (read-only pointer).
 *   "const" means this function PROMISES not to modify the article.
 *   This is good practice — it documents our intent and the
 *   compiler will catch any accidental modification.
 * ============================================================
 */
void display_article(const Article *a) {
    if (a == NULL) {
        printf("[ERROR] Cannot display: null article pointer.\n");
        return;
    }

    int i;  /* loop variable — declared here for C89 compatibility */

    printf("\n");
    printf("╔══════════════════════════════════════════════════════╗\n");
    printf("  ARTICLE ID  : %d\n",   a->id);
    printf("  HEADLINE    : %s\n",   a->headline);
    printf("  SOURCE      : %s\n",   a->source);
    printf("  DATE        : %s\n",   a->date);
    printf("  PRIORITY    : %.1f / 10.0\n", a->priority_score);
    printf("  GROUP ID    : %s\n",
           a->group_id == -1 ? "Not yet grouped" :
           (a->group_id == 0 ? "0 (Unique story)" : "Assigned"));

    if (a->keyword_count > 0) {
        printf("  KEYWORDS    : ");
        for (i = 0; i < a->keyword_count; i++) {
            printf("[%s]", a->keywords[i]);
            if (i < a->keyword_count - 1) printf(" ");
        }
        printf("\n");
    } else {
        printf("  KEYWORDS    : (none yet — set in Phase 9)\n");
    }

    printf("  CONTENT     :\n");

    /*
     * Print the content with word wrap at ~55 characters.
     * We walk through the string and insert newlines.
     * This keeps the display tidy in the terminal.
     */
    printf("    %s\n", a->content);

    printf("╚══════════════════════════════════════════════════════╝\n");
}


/* ============================================================
 * FUNCTION: display_article_brief
 *
 * WHAT IT DOES:
 *   Prints a compact one-line summary.
 *   Useful for showing a list of many articles quickly.
 * ============================================================
 */
void display_article_brief(const Article *a) {
    if (a == NULL) return;

    /*
     * We want to show only the first 50 characters of the headline.
     * If the headline is longer, we add "..." at the end.
     *
     * strlen() returns the length of a string (not counting '\0').
     */
    char short_headline[54];  /* 50 chars + "..." + '\0' = 54 */
    int  headline_len = (int)strlen(a->headline);

    if (headline_len > 50) {
        strncpy(short_headline, a->headline, 50);
        short_headline[50] = '.';
        short_headline[51] = '.';
        short_headline[52] = '.';
        short_headline[53] = '\0';
    } else {
        strncpy(short_headline, a->headline, 53);
        short_headline[53] = '\0';
    }

    /*
     * %-3d  → print integer, left-aligned, minimum 3 characters wide
     * %-53s → print string,  left-aligned, minimum 53 characters wide
     * %-16s → print string,  left-aligned, minimum 16 characters wide
     * %4.1f → print float,   4 chars wide, 1 decimal place
     * These format specifiers keep our table columns aligned.
     */
    printf("  [%3d] %-53s | %-16s | %4.1f\n",
           a->id,
           short_headline,
           a->source,
           a->priority_score);
}


/* ============================================================
 * FUNCTION: load_sample_articles
 *
 * WHAT IT DOES:
 *   Populates a provided array with 20 realistic sample articles.
 *   Returns the number of articles loaded.
 *
 * WHY A SAMPLE DATASET?
 *   We need realistic articles to test our algorithms.
 *   The dataset contains:
 *     - GROUP A (IDs 1-4):  Apple/iPhone articles (similar)
 *     - GROUP B (IDs 5-8):  Climate change articles (similar)
 *     - GROUP C (IDs 9-11): Stock market articles (similar)
 *     - GROUP D (IDs 12-14):India cricket articles (similar)
 *     - GROUP E (IDs 15-20):Unrelated articles (unique stories)
 *   This lets us verify our similarity algorithm later.
 *
 * PARAMETER: Article *articles
 *   A pointer to the FIRST element of an array of Articles.
 *   articles[0] is the first, articles[1] the second, etc.
 *
 * PARAMETER: int max_count
 *   The maximum number of articles we can safely write.
 *   We won't write more than this to avoid going out of bounds.
 * ============================================================
 */
int load_sample_articles(Article *articles, int max_count) {

    int count = 0;  /* Tracks how many articles we've loaded */

    /* Safety check */
    if (articles == NULL || max_count <= 0) {
        return 0;
    }

    /*
     * We use a macro to safely add an article.
     * After creating it, we add keywords and increment count.
     * We always check that count < max_count before adding.
     */

    /* ======================================================
     * GROUP A — Apple / iPhone articles
     * These 4 articles discuss the SAME event (new iPhone).
     * Our similarity algorithm should group them together.
     * Expected similarity score: HIGH (> 0.5)
     * ====================================================== */

    if (count < max_count) {
        articles[count] = create_article(
            1,
            "Apple unveils new iPhone with groundbreaking camera system",
            "Apple Inc. today unveiled its latest iPhone model, featuring "
            "a revolutionary new camera system with improved low-light "
            "photography and AI-powered video stabilization. The new device "
            "is set to launch next month at a starting price of $999.",
            "TechCrunch",
            "2026-11-15",
            8.5f
        );
        add_keyword(&articles[count], "apple");
        add_keyword(&articles[count], "iphone");
        add_keyword(&articles[count], "camera");
        add_keyword(&articles[count], "smartphone");
        add_keyword(&articles[count], "launch");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            2,
            "Apple announces its latest iPhone model at special event",
            "Apple has officially announced a brand new iPhone at its "
            "annual special event held in Cupertino. The smartphone "
            "comes with a next-generation camera and an upgraded chip. "
            "Pre-orders begin this Friday across all Apple retail stores.",
            "BBC News",
            "2026-11-15",
            8.0f
        );
        add_keyword(&articles[count], "apple");
        add_keyword(&articles[count], "iphone");
        add_keyword(&articles[count], "smartphone");
        add_keyword(&articles[count], "camera");
        add_keyword(&articles[count], "event");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            3,
            "Apple introduces newest mobile device with advanced features",
            "Apple has introduced its newest mobile device to the market, "
            "boasting advanced photography features and an upgraded processor. "
            "The company claims the new iPhone outperforms all previous models "
            "and competing smartphones in benchmark tests.",
            "CNN",
            "2026-11-15",
            7.5f
        );
        add_keyword(&articles[count], "apple");
        add_keyword(&articles[count], "mobile");
        add_keyword(&articles[count], "device");
        add_keyword(&articles[count], "iphone");
        add_keyword(&articles[count], "processor");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            4,
            "Apple launches new smartphone with improved camera technology",
            "Apple launched its new smartphone to overwhelming consumer "
            "interest. The device features Apple's most powerful chip yet "
            "and a dramatically improved camera capable of shooting "
            "professional-quality video. Analysts predict record sales.",
            "Reuters",
            "2026-11-16",
            8.2f
        );
        add_keyword(&articles[count], "apple");
        add_keyword(&articles[count], "smartphone");
        add_keyword(&articles[count], "camera");
        add_keyword(&articles[count], "launch");
        add_keyword(&articles[count], "sales");
        count++;
    }

    /* ======================================================
     * GROUP B — Climate Change / Global Warming articles
     * These 4 articles discuss the SAME event.
     * Expected similarity: HIGH
     * ====================================================== */

    if (count < max_count) {
        articles[count] = create_article(
            5,
            "UN warns of rapidly rising global temperatures in 2026",
            "The United Nations has issued an urgent warning about rapidly "
            "rising global temperatures, stating that 2026 is on track to "
            "be the hottest year ever recorded. Scientists urge immediate "
            "action to reduce carbon emissions worldwide.",
            "Reuters",
            "2026-11-10",
            9.0f
        );
        add_keyword(&articles[count], "UN");
        add_keyword(&articles[count], "climate");
        add_keyword(&articles[count], "temperature");
        add_keyword(&articles[count], "global");
        add_keyword(&articles[count], "emissions");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            6,
            "Climate scientists report record high global temperatures",
            "Climate scientists from around the world have reported that "
            "global temperatures have reached record highs in 2026. The "
            "findings, published in Nature, warn of severe consequences "
            "if carbon emissions are not drastically reduced within a decade.",
            "BBC News",
            "2026-11-10",
            8.8f
        );
        add_keyword(&articles[count], "climate");
        add_keyword(&articles[count], "scientists");
        add_keyword(&articles[count], "temperature");
        add_keyword(&articles[count], "global");
        add_keyword(&articles[count], "carbon");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            7,
            "Global warming reaches critical levels, urgent UN report reveals",
            "A new United Nations report reveals that global warming has "
            "reached critical and potentially irreversible levels. The report "
            "urges governments worldwide to take immediate and drastic action "
            "to cut greenhouse gas emissions and limit temperature rise.",
            "The Guardian",
            "2026-11-11",
            9.2f
        );
        add_keyword(&articles[count], "global");
        add_keyword(&articles[count], "warming");
        add_keyword(&articles[count], "UN");
        add_keyword(&articles[count], "emissions");
        add_keyword(&articles[count], "temperature");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            8,
            "Scientists issue urgent warning over global temperature rise",
            "An international panel of scientists has issued one of its "
            "strongest warnings yet over the rapid rise in global temperatures. "
            "The panel calls on world leaders to implement emergency climate "
            "policies and transition away from fossil fuels immediately.",
            "AP News",
            "2026-11-11",
            8.9f
        );
        add_keyword(&articles[count], "scientists");
        add_keyword(&articles[count], "temperature");
        add_keyword(&articles[count], "global");
        add_keyword(&articles[count], "climate");
        add_keyword(&articles[count], "fossil");
        count++;
    }

    /* ======================================================
     * GROUP C — Stock Market / Inflation articles
     * These 3 articles discuss the SAME event.
     * Expected similarity: HIGH
     * ====================================================== */

    if (count < max_count) {
        articles[count] = create_article(
            9,
            "Stock markets tumble amid growing inflation fears worldwide",
            "Global stock markets saw significant declines today as investor "
            "fears over rising inflation intensified. The Dow Jones fell over "
            "500 points while the S&P 500 dropped 2.3 percent, its worst "
            "single-day performance in three months.",
            "Bloomberg",
            "2026-11-20",
            8.0f
        );
        add_keyword(&articles[count], "stocks");
        add_keyword(&articles[count], "market");
        add_keyword(&articles[count], "inflation");
        add_keyword(&articles[count], "dow");
        add_keyword(&articles[count], "decline");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            10,
            "Wall Street falls sharply as inflation concerns grow",
            "Wall Street suffered heavy losses as inflation concerns "
            "continue to rattle investors. The Nasdaq composite index fell "
            "nearly 3 percent while tech stocks bore the brunt of the "
            "sell-off. The Federal Reserve is expected to respond.",
            "Reuters",
            "2026-11-20",
            7.8f
        );
        add_keyword(&articles[count], "wall street");
        add_keyword(&articles[count], "inflation");
        add_keyword(&articles[count], "nasdaq");
        add_keyword(&articles[count], "stocks");
        add_keyword(&articles[count], "market");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            11,
            "Market decline continues as inflation worries rattle investors",
            "Stock markets continued their downward trend for the third "
            "consecutive day, driven by persistent inflation worries. "
            "Economists warn that if inflation remains unchecked, central "
            "banks may be forced to aggressively raise interest rates.",
            "Financial Times",
            "2026-11-21",
            7.5f
        );
        add_keyword(&articles[count], "market");
        add_keyword(&articles[count], "inflation");
        add_keyword(&articles[count], "stocks");
        add_keyword(&articles[count], "interest rates");
        add_keyword(&articles[count], "decline");
        count++;
    }

    /* ======================================================
     * GROUP D — India Cricket articles
     * These 3 articles discuss the SAME match.
     * Expected similarity: HIGH
     * ====================================================== */

    if (count < max_count) {
        articles[count] = create_article(
            12,
            "India defeats Australia in a thrilling final Test match",
            "India pulled off a stunning victory against Australia in the "
            "final Test match of the series, winning by 7 wickets. "
            "Virat Kohli's magnificent century and Jasprit Bumrah's "
            "five-wicket haul were the highlights of the match.",
            "ESPN Cricinfo",
            "2026-11-22",
            7.0f
        );
        add_keyword(&articles[count], "india");
        add_keyword(&articles[count], "australia");
        add_keyword(&articles[count], "cricket");
        add_keyword(&articles[count], "test");
        add_keyword(&articles[count], "victory");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            13,
            "Indian cricket team wins Test series against Australia",
            "The Indian cricket team has won the Test series against "
            "Australia after a dominant performance across all five matches. "
            "India's bowling attack proved too strong for the Australian "
            "batting lineup throughout the series.",
            "Times of India",
            "2026-11-22",
            6.8f
        );
        add_keyword(&articles[count], "india");
        add_keyword(&articles[count], "cricket");
        add_keyword(&articles[count], "australia");
        add_keyword(&articles[count], "series");
        add_keyword(&articles[count], "test");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            14,
            "Team India beats Australia to clinch Test series victory",
            "Team India clinched an emphatic victory in the Test series "
            "against Australia, defeating them in the decider. The win "
            "cements India's position as the top-ranked Test cricket "
            "nation in the world for the fourth consecutive year.",
            "NDTV Sports",
            "2026-11-23",
            7.2f
        );
        add_keyword(&articles[count], "india");
        add_keyword(&articles[count], "australia");
        add_keyword(&articles[count], "test");
        add_keyword(&articles[count], "cricket");
        add_keyword(&articles[count], "series");
        count++;
    }

    /* ======================================================
     * GROUP E — Completely UNRELATED articles
     * These should NOT be grouped with any of the above.
     * Expected similarity with others: LOW (< 0.2)
     * ====================================================== */

    if (count < max_count) {
        articles[count] = create_article(
            15,
            "Bengaluru announces new traffic restrictions from December",
            "The Bengaluru city administration has announced new traffic "
            "restrictions to be implemented from December 1st. Several "
            "major roads will be closed between 8 AM and 10 AM to ease "
            "peak-hour congestion in the IT corridor.",
            "Deccan Herald",
            "2026-11-18",
            5.0f
        );
        add_keyword(&articles[count], "bengaluru");
        add_keyword(&articles[count], "traffic");
        add_keyword(&articles[count], "restrictions");
        add_keyword(&articles[count], "roads");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            16,
            "New metro line inaugurated in Mumbai connecting suburbs",
            "Mumbai's newest metro line was officially inaugurated today, "
            "connecting the western suburbs to the city center in under "
            "30 minutes. The line is expected to reduce road traffic by "
            "15 percent and serve over 400,000 commuters daily.",
            "Times of India",
            "2026-11-19",
            6.0f
        );
        add_keyword(&articles[count], "mumbai");
        add_keyword(&articles[count], "metro");
        add_keyword(&articles[count], "transport");
        add_keyword(&articles[count], "suburbs");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            17,
            "Scientists discover rare deep-sea species near Pacific Ocean",
            "Marine biologists have discovered a previously unknown species "
            "of deep-sea fish near the Pacific Ocean floor at a depth of "
            "over 4,000 meters. The creature, named after the research "
            "vessel that found it, features bioluminescent properties.",
            "National Geographic",
            "2026-11-14",
            7.3f
        );
        add_keyword(&articles[count], "ocean");
        add_keyword(&articles[count], "species");
        add_keyword(&articles[count], "discovery");
        add_keyword(&articles[count], "marine");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            18,
            "New COVID variant detected in Southeast Asia by health officials",
            "Health officials in Southeast Asia have detected a new variant "
            "of the COVID-19 virus in multiple countries. WHO is monitoring "
            "the situation closely. Early reports suggest the variant has "
            "higher transmissibility but causes milder symptoms.",
            "WHO News",
            "2026-11-17",
            9.5f
        );
        add_keyword(&articles[count], "covid");
        add_keyword(&articles[count], "variant");
        add_keyword(&articles[count], "WHO");
        add_keyword(&articles[count], "health");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            19,
            "SpaceX successfully launches new satellite constellation",
            "SpaceX has successfully launched another batch of Starlink "
            "satellites into low Earth orbit, expanding its global internet "
            "coverage constellation to over 7,000 active satellites. "
            "The launch marks the company's 50th successful mission this year.",
            "Space.com",
            "2026-11-13",
            7.8f
        );
        add_keyword(&articles[count], "spacex");
        add_keyword(&articles[count], "satellite");
        add_keyword(&articles[count], "starlink");
        add_keyword(&articles[count], "orbit");
        count++;
    }

    if (count < max_count) {
        articles[count] = create_article(
            20,
            "Parliament passes new national education reform bill",
            "The Indian Parliament has passed a landmark education reform "
            "bill aimed at overhauling the national curriculum for schools "
            "and universities. The bill introduces coding as a mandatory "
            "subject from grade 6 and strengthens vocational training programs.",
            "NDTV",
            "2026-11-12",
            8.1f
        );
        add_keyword(&articles[count], "parliament");
        add_keyword(&articles[count], "education");
        add_keyword(&articles[count], "reform");
        add_keyword(&articles[count], "schools");
        count++;
    }

    return count;  /* Return total number of articles loaded */
}
