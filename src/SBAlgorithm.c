#include "runtime.h"
#include "../stubs/SBAlgorithm_arginfo.h"

zend_class_entry *phpsb_ce_SBAlgorithmRef;
zend_class_entry *phpsb_ce_SBParagraphRef;
zend_class_entry *phpsb_ce_SBLineRef;
zend_class_entry *phpsb_ce_SBRun;

PHPSB_HANDLE_METHODS(SBAlgorithmRef)
PHPSB_HANDLE_METHODS(SBParagraphRef)
PHPSB_HANDLE_METHODS(SBLineRef)
PHPSB_HANDLE_METHODS(SBRun)

/* SBRun fields, read from the native record each time PHP reads them. */
static zval *phpsb_run_read(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	const SBRun *run = phpsb_handle_from(obj)->ptr;
	const char *n = ZSTR_VAL(name);

	if (strcmp(n, "offset") == 0) { ZVAL_LONG(rv, (zend_long) run->offset); return rv; }
	if (strcmp(n, "length") == 0) { ZVAL_LONG(rv, (zend_long) run->length); return rv; }
	if (strcmp(n, "level") == 0) { ZVAL_LONG(rv, (zend_long) run->level); return rv; }

	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

ZEND_FUNCTION(SBAlgorithmCreate)
{
	zval *sequence, keep;
	SBCodepointSequence seq;
	zend_string *buffer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(sequence, phpsb_ce_SBCodepointSequence)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpsb_sequence_in(sequence, 1, false, &seq, &buffer)) {
		RETURN_THROWS();
	}
	ZVAL_UNDEF(&keep);
	if (buffer != NULL) {
		ZVAL_STR(&keep, buffer);
	}
	/* The algorithm keeps the sequence's address of the string: the handle keeps the string. */
	phpsb_box(return_value, (void *) SBAlgorithmCreate(&seq), phpsb_ce_SBAlgorithmRef, &keep, 1);
}

ZEND_FUNCTION(SBAlgorithmGetBidiTypesPtr)
{
	zval *algorithm;
	SBAlgorithmRef a;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(algorithm, phpsb_ce_SBAlgorithmRef)
	ZEND_PARSE_PARAMETERS_END();

	a = phpsb_live_ptr(algorithm, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) (uintptr_t) SBAlgorithmGetBidiTypesPtr(a));
}

ZEND_FUNCTION(SBAlgorithmGetParagraphBoundary)
{
	zval *algorithm, *acutal_length, *separator_length;
	zend_long paragraph_offset, suggested_length;
	SBAlgorithmRef a;
	SBUInteger actual = 0, separator = 0;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(algorithm, phpsb_ce_SBAlgorithmRef)
		Z_PARAM_LONG(paragraph_offset)
		Z_PARAM_LONG(suggested_length)
		Z_PARAM_ZVAL(acutal_length)
		Z_PARAM_ZVAL(separator_length)
	ZEND_PARSE_PARAMETERS_END();

	a = phpsb_live_ptr(algorithm, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	SBAlgorithmGetParagraphBoundary(a, (SBUInteger) paragraph_offset, (SBUInteger) suggested_length, &actual, &separator);
	ZEND_TRY_ASSIGN_REF_LONG(acutal_length, (zend_long) actual);
	ZEND_TRY_ASSIGN_REF_LONG(separator_length, (zend_long) separator);
}

ZEND_FUNCTION(SBAlgorithmCreateParagraph)
{
	zval *algorithm;
	zend_long paragraph_offset, suggested_length, base_level;
	SBAlgorithmRef a;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(algorithm, phpsb_ce_SBAlgorithmRef)
		Z_PARAM_LONG(paragraph_offset)
		Z_PARAM_LONG(suggested_length)
		Z_PARAM_LONG(base_level)
	ZEND_PARSE_PARAMETERS_END();

	a = phpsb_live_ptr(algorithm, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpsb_box(return_value,
		(void *) SBAlgorithmCreateParagraph(a, (SBUInteger) paragraph_offset, (SBUInteger) suggested_length, (SBLevel) base_level),
		phpsb_ce_SBParagraphRef, phpsb_kept(Z_OBJ_P(algorithm)), 1);
}

ZEND_FUNCTION(SBAlgorithmRetain)
{
	zval *algorithm;
	SBAlgorithmRef a;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(algorithm, phpsb_ce_SBAlgorithmRef)
	ZEND_PARSE_PARAMETERS_END();

	a = phpsb_live_ptr(algorithm, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpsb_box(return_value, (void *) SBAlgorithmRetain(a), phpsb_ce_SBAlgorithmRef, NULL, 0);
	phpsb_retained(Z_OBJ_P(return_value));
}

ZEND_FUNCTION(SBAlgorithmRelease)
{
	zval *algorithm;
	SBAlgorithmRef a;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(algorithm, phpsb_ce_SBAlgorithmRef)
	ZEND_PARSE_PARAMETERS_END();

	a = phpsb_live_ptr(algorithm, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	SBAlgorithmRelease(a);
	phpsb_released(Z_OBJ_P(algorithm));
}

ZEND_FUNCTION(SBParagraphGetOffset)
{
	zval *paragraph;
	SBParagraphRef p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(paragraph, phpsb_ce_SBParagraphRef)
	ZEND_PARSE_PARAMETERS_END();

	p = phpsb_live_ptr(paragraph, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) SBParagraphGetOffset(p));
}

ZEND_FUNCTION(SBParagraphGetLength)
{
	zval *paragraph;
	SBParagraphRef p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(paragraph, phpsb_ce_SBParagraphRef)
	ZEND_PARSE_PARAMETERS_END();

	p = phpsb_live_ptr(paragraph, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) SBParagraphGetLength(p));
}

ZEND_FUNCTION(SBParagraphGetBaseLevel)
{
	zval *paragraph;
	SBParagraphRef p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(paragraph, phpsb_ce_SBParagraphRef)
	ZEND_PARSE_PARAMETERS_END();

	p = phpsb_live_ptr(paragraph, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(SBParagraphGetBaseLevel(p));
}

ZEND_FUNCTION(SBParagraphGetLevelsPtr)
{
	zval *paragraph;
	SBParagraphRef p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(paragraph, phpsb_ce_SBParagraphRef)
	ZEND_PARSE_PARAMETERS_END();

	p = phpsb_live_ptr(paragraph, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) (uintptr_t) SBParagraphGetLevelsPtr(p));
}

ZEND_FUNCTION(SBParagraphCreateLine)
{
	zval *paragraph;
	zend_long line_offset, line_length;
	SBParagraphRef p;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(paragraph, phpsb_ce_SBParagraphRef)
		Z_PARAM_LONG(line_offset)
		Z_PARAM_LONG(line_length)
	ZEND_PARSE_PARAMETERS_END();

	p = phpsb_live_ptr(paragraph, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	/* The line copies the paragraph's sequence, the string's address with it, and retains nothing. */
	phpsb_box(return_value, (void *) SBParagraphCreateLine(p, (SBUInteger) line_offset, (SBUInteger) line_length),
		phpsb_ce_SBLineRef, phpsb_kept(Z_OBJ_P(paragraph)), 1);
}

ZEND_FUNCTION(SBParagraphRetain)
{
	zval *paragraph;
	SBParagraphRef p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(paragraph, phpsb_ce_SBParagraphRef)
	ZEND_PARSE_PARAMETERS_END();

	p = phpsb_live_ptr(paragraph, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpsb_box(return_value, (void *) SBParagraphRetain(p), phpsb_ce_SBParagraphRef, NULL, 0);
	phpsb_retained(Z_OBJ_P(return_value));
}

ZEND_FUNCTION(SBParagraphRelease)
{
	zval *paragraph;
	SBParagraphRef p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(paragraph, phpsb_ce_SBParagraphRef)
	ZEND_PARSE_PARAMETERS_END();

	p = phpsb_live_ptr(paragraph, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	SBParagraphRelease(p);
	phpsb_released(Z_OBJ_P(paragraph));
}

ZEND_FUNCTION(SBLineGetOffset)
{
	zval *line;
	SBLineRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(line, phpsb_ce_SBLineRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(line, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) SBLineGetOffset(l));
}

ZEND_FUNCTION(SBLineGetLength)
{
	zval *line;
	SBLineRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(line, phpsb_ce_SBLineRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(line, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) SBLineGetLength(l));
}

ZEND_FUNCTION(SBLineGetRunCount)
{
	zval *line;
	SBLineRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(line, phpsb_ce_SBLineRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(line, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) SBLineGetRunCount(l));
}

ZEND_FUNCTION(SBLineGetRunsPtr)
{
	zval *line;
	SBLineRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(line, phpsb_ce_SBLineRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(line, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) (uintptr_t) SBLineGetRunsPtr(l));
}

ZEND_FUNCTION(SBLineRetain)
{
	zval *line;
	SBLineRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(line, phpsb_ce_SBLineRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(line, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpsb_box(return_value, (void *) SBLineRetain(l), phpsb_ce_SBLineRef, NULL, 0);
	phpsb_retained(Z_OBJ_P(return_value));
}

ZEND_FUNCTION(SBLineRelease)
{
	zval *line;
	SBLineRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(line, phpsb_ce_SBLineRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(line, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	SBLineRelease(l);
	phpsb_released(Z_OBJ_P(line));
}

void phpsb_register_SBAlgorithm(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpsb_ce_SBAlgorithmRef = register_class_SBAlgorithmRef();
	phpsb_handle_setup(phpsb_ce_SBAlgorithmRef);
	phpsb_ce_SBParagraphRef = register_class_SBParagraphRef();
	phpsb_handle_setup(phpsb_ce_SBParagraphRef);
	phpsb_ce_SBLineRef = register_class_SBLineRef();
	phpsb_handle_setup(phpsb_ce_SBLineRef);
	phpsb_ce_SBRun = register_class_SBRun();
	phpsb_record_setup(phpsb_ce_SBRun, phpsb_run_read);
}
