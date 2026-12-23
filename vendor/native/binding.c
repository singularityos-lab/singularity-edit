#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* The declarations of tree_sitter/api.h this file uses: the header is in the tree of the runtime. */
typedef struct TSLanguage TSLanguage;
typedef struct TSParser TSParser;
typedef struct TSTree TSTree;
typedef struct TSQuery TSQuery;
typedef struct TSQueryCursor TSQueryCursor;
typedef struct { uint32_t row, column; } TSPoint;
typedef struct { uint32_t start_byte, old_end_byte, new_end_byte; TSPoint start_point, old_end_point, new_end_point; } TSInputEdit;
typedef struct { uint32_t context[4]; const void *id; const TSTree *tree; } TSNode;
typedef struct { TSNode node; uint32_t index; } TSQueryCapture;
typedef struct { uint32_t id; uint16_t pattern_index, capture_count; const TSQueryCapture *captures; } TSQueryMatch;
typedef struct { int type; uint32_t value_id; } TSQueryPredicateStep;

extern const TSLanguage *tree_sitter_go(void);
extern const TSLanguage *tree_sitter_python(void);
extern const TSLanguage *tree_sitter_rust(void);
extern const TSLanguage *tree_sitter_typescript(void);
extern const TSLanguage *tree_sitter_tsx(void);
extern TSParser *ts_parser_new(void);
extern void ts_parser_delete(TSParser *);
extern _Bool ts_parser_set_language(TSParser *, const TSLanguage *);
extern TSTree *ts_parser_parse_string(TSParser *, const TSTree *, const char *, uint32_t);
extern void ts_tree_delete(TSTree *);
extern TSNode ts_tree_root_node(const TSTree *);
extern void ts_tree_edit(TSTree *, const TSInputEdit *);
extern uint32_t ts_node_start_byte(TSNode);
extern uint32_t ts_node_end_byte(TSNode);
extern TSPoint ts_node_start_point(TSNode);
extern TSPoint ts_node_end_point(TSNode);
extern TSQuery *ts_query_new(const TSLanguage *, const char *, uint32_t, uint32_t *, int *);
extern void ts_query_delete(TSQuery *);
extern uint32_t ts_query_pattern_count(const TSQuery *);
extern const TSQueryPredicateStep *ts_query_predicates_for_pattern(const TSQuery *, uint32_t, uint32_t *);
extern const char *ts_query_string_value_for_id(const TSQuery *, uint32_t, uint32_t *);
extern const char *ts_query_capture_name_for_id(const TSQuery *, uint32_t, uint32_t *);
extern TSQueryCursor *ts_query_cursor_new(void);
extern void ts_query_cursor_delete(TSQueryCursor *);
extern void ts_query_cursor_exec(TSQueryCursor *, const TSQuery *, TSNode);
extern _Bool ts_query_cursor_next_match(TSQueryCursor *, TSQueryMatch *);
extern _Bool ts_query_cursor_next_capture(TSQueryCursor *, TSQueryMatch *, uint32_t *);

struct shared {
	int references;
	void *object;
	void (*release)(void *);
};

struct cursor {
	TSQueryCursor *cursor;
	TSQueryMatch match;
};

static struct shared *
share(void *object, void (*release)(void *))
{
	struct shared *shared;

	if (!object)
		return NULL;
	shared = malloc(sizeof *shared);
	if (!shared)
		abort();
	shared->references = 1;
	shared->object = object;
	shared->release = release;
	return shared;
}

void
treesitter_retain(struct shared *shared)
{
	if (shared)
		__atomic_add_fetch(&shared->references, 1, __ATOMIC_RELAXED);
}

void
treesitter_release(struct shared *shared)
{
	if (!shared || __atomic_sub_fetch(&shared->references, 1, __ATOMIC_ACQ_REL) > 0)
		return;
	shared->release(shared->object);
	free(shared);
}

static void release_parser(void *object) { ts_parser_delete(object); }
static void release_tree(void *object) { ts_tree_delete(object); }
static void release_query(void *object) { ts_query_delete(object); }

static void
release_cursor(void *object)
{
	struct cursor *cursor = object;

	ts_query_cursor_delete(cursor->cursor);
	free(cursor);
}

static const TSLanguage *
language(int32_t which)
{
	switch (which) {
	case 0: return tree_sitter_go();
	case 1: return tree_sitter_rust();
	case 2: return tree_sitter_python();
	case 3: return tree_sitter_typescript();
	default: return tree_sitter_tsx();
	}
}

struct shared *
treesitter_parser_new(int32_t which)
{
	TSParser *parser = ts_parser_new();

	ts_parser_set_language(parser, language(which));
	return share(parser, release_parser);
}

struct shared *
treesitter_parse(struct shared *parser, struct shared *old, const char *text, uint32_t length)
{
	return share(ts_parser_parse_string(parser->object, old ? old->object : NULL, text, length), release_tree);
}

void
treesitter_tree_edit(struct shared *tree, const uint32_t *numbers)
{
	TSInputEdit edit = {
		numbers[0], numbers[1], numbers[2],
		{ numbers[3], numbers[4] }, { numbers[5], numbers[6] }, { numbers[7], numbers[8] },
	};

	ts_tree_edit(tree->object, &edit);
}

struct shared *
treesitter_query_new(int32_t which, const char *source, uint32_t length, uint32_t *offset, int32_t *problem)
{
	int code = 0;
	TSQuery *query = ts_query_new(language(which), source, length, offset, &code);

	*problem = code;
	return share(query, release_query);
}

uint32_t
treesitter_query_patterns(struct shared *query)
{
	return ts_query_pattern_count(query->object);
}

uint32_t
treesitter_query_steps(struct shared *query, uint32_t pattern)
{
	uint32_t count = 0;

	ts_query_predicates_for_pattern(query->object, pattern, &count);
	return count;
}

/* Returns the value of a step and writes its type: 0 done, 1 capture, 2 text. */
uint32_t
treesitter_query_step(struct shared *query, uint32_t pattern, uint32_t index, int32_t *type)
{
	uint32_t count = 0;
	const TSQueryPredicateStep *steps = ts_query_predicates_for_pattern(query->object, pattern, &count);

	*type = steps[index].type;
	return steps[index].value_id;
}

const char *
treesitter_query_text(struct shared *query, uint32_t id)
{
	uint32_t length = 0;

	return ts_query_string_value_for_id(query->object, id, &length);
}

const char *
treesitter_query_capture_name(struct shared *query, uint32_t id)
{
	uint32_t length = 0;

	return ts_query_capture_name_for_id(query->object, id, &length);
}

/* Runs a query over a whole tree. */
struct shared *
treesitter_cursor_new(struct shared *query, struct shared *tree)
{
	struct cursor *cursor = calloc(1, sizeof *cursor);

	if (!cursor)
		abort();
	cursor->cursor = ts_query_cursor_new();
	ts_query_cursor_exec(cursor->cursor, query->object, ts_tree_root_node(tree->object));
	return share(cursor, release_cursor);
}

int32_t
treesitter_cursor_next_match(struct shared *shared)
{
	struct cursor *cursor = shared->object;

	return ts_query_cursor_next_match(cursor->cursor, &cursor->match);
}

/* Returns the index of the next capture in the current match, or -1 at the end. */
int32_t
treesitter_cursor_next_capture(struct shared *shared)
{
	struct cursor *cursor = shared->object;
	uint32_t index = 0;

	if (!ts_query_cursor_next_capture(cursor->cursor, &cursor->match, &index))
		return -1;
	return (int32_t)index;
}

uint32_t
treesitter_cursor_pattern(struct shared *shared)
{
	return ((struct cursor *)shared->object)->match.pattern_index;
}

uint32_t
treesitter_cursor_captures(struct shared *shared)
{
	return ((struct cursor *)shared->object)->match.capture_count;
}

/* Writes the capture id, the first and last byte, and the rows and columns of the start and end of a capture. */
void
treesitter_cursor_capture(struct shared *shared, uint32_t index, uint32_t *numbers)
{
	const TSQueryCapture *capture = &((struct cursor *)shared->object)->match.captures[index];
	TSPoint start = ts_node_start_point(capture->node), end = ts_node_end_point(capture->node);

	numbers[0] = capture->index;
	numbers[1] = ts_node_start_byte(capture->node);
	numbers[2] = ts_node_end_byte(capture->node);
	numbers[3] = start.row;
	numbers[4] = start.column;
	numbers[5] = end.row;
	numbers[6] = end.column;
}
