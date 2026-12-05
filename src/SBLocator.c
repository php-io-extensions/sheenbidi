#include "runtime.h"
#include "../stubs/SBLocator_arginfo.h"

zend_class_entry *phpsb_ce_SBScriptLocatorRef;
zend_class_entry *phpsb_ce_SBMirrorLocatorRef;
zend_class_entry *phpsb_ce_SBScriptAgent;

PHPSB_HANDLE_METHODS(SBScriptLocatorRef)
PHPSB_HANDLE_METHODS(SBMirrorLocatorRef)
PHPSB_HANDLE_METHODS(SBScriptAgent)

/* SBScriptAgent fields, read from the native record each time PHP reads them. */
static zval *phpsb_agent_read(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	const SBScriptAgent *agent = phpsb_handle_from(obj)->ptr;
	const char *n = ZSTR_VAL(name);

	if (strcmp(n, "offset") == 0) { ZVAL_LONG(rv, (zend_long) agent->offset); return rv; }
	if (strcmp(n, "length") == 0) { ZVAL_LONG(rv, (zend_long) agent->length); return rv; }
	if (strcmp(n, "script") == 0) { ZVAL_LONG(rv, (zend_long) agent->script); return rv; }

	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

ZEND_FUNCTION(SBScriptLocatorCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpsb_box(return_value, (void *) SBScriptLocatorCreate(), phpsb_ce_SBScriptLocatorRef, NULL, 1);
}

ZEND_FUNCTION(SBScriptLocatorLoadCodepoints)
{
	zval *locator, *sequence, keep;
	SBScriptLocatorRef l;
	SBCodepointSequence seq;
	zend_string *buffer;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBScriptLocatorRef)
		Z_PARAM_OBJECT_OF_CLASS(sequence, phpsb_ce_SBCodepointSequence)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	if (!phpsb_sequence_in(sequence, 2, true, &seq, &buffer)) {
		RETURN_THROWS();
	}
	SBScriptLocatorLoadCodepoints(l, &seq);
	/* The locator keeps the sequence, the string's address with it: the handle keeps the string. */
	ZVAL_UNDEF(&keep);
	if (buffer != NULL) {
		ZVAL_STR(&keep, buffer);
	}
	phpsb_keep(Z_OBJ_P(locator), &keep);
}

ZEND_FUNCTION(SBScriptLocatorGetAgent)
{
	zval *locator;
	SBScriptLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBScriptLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) (uintptr_t) SBScriptLocatorGetAgent(l));
}

ZEND_FUNCTION(SBScriptLocatorMoveNext)
{
	zval *locator;
	SBScriptLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBScriptLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(SBScriptLocatorMoveNext(l));
}

ZEND_FUNCTION(SBScriptLocatorReset)
{
	zval *locator;
	SBScriptLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBScriptLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	SBScriptLocatorReset(l);
}

ZEND_FUNCTION(SBScriptLocatorRetain)
{
	zval *locator;
	SBScriptLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBScriptLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpsb_box(return_value, (void *) SBScriptLocatorRetain(l), phpsb_ce_SBScriptLocatorRef, NULL, 0);
	phpsb_retained(Z_OBJ_P(return_value));
}

ZEND_FUNCTION(SBScriptLocatorRelease)
{
	zval *locator;
	SBScriptLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBScriptLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	SBScriptLocatorRelease(l);
	phpsb_released(Z_OBJ_P(locator));
}

ZEND_FUNCTION(SBMirrorLocatorCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpsb_box(return_value, (void *) SBMirrorLocatorCreate(), phpsb_ce_SBMirrorLocatorRef, NULL, 1);
}

ZEND_FUNCTION(SBMirrorLocatorLoadLine)
{
	zval *locator, *line = NULL, keep;
	zend_string *string_buffer = NULL;
	SBMirrorLocatorRef l;
	SBLineRef native_line;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBMirrorLocatorRef)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(line, phpsb_ce_SBLineRef)
		Z_PARAM_STR_OR_NULL(string_buffer)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	/* SheenBidi checks the line for NULL and loads it only when the buffer is the line's own, by address. */
	native_line = line != NULL ? phpsb_handle_ptr(line) : NULL;
	SBMirrorLocatorLoadLine(l, native_line, string_buffer != NULL ? ZSTR_VAL(string_buffer) : NULL);
	/* The locator retains a line it loads, which reads that buffer: the handle keeps the string. */
	ZVAL_UNDEF(&keep);
	if (native_line != NULL && string_buffer != NULL) {
		ZVAL_STR(&keep, string_buffer);
	}
	phpsb_keep(Z_OBJ_P(locator), &keep);
}

ZEND_FUNCTION(SBMirrorLocatorGetAgent)
{
	zval *locator;
	SBMirrorLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBMirrorLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) (uintptr_t) SBMirrorLocatorGetAgent(l));
}

ZEND_FUNCTION(SBMirrorLocatorMoveNext)
{
	zval *locator;
	SBMirrorLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBMirrorLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(SBMirrorLocatorMoveNext(l));
}

ZEND_FUNCTION(SBMirrorLocatorReset)
{
	zval *locator;
	SBMirrorLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBMirrorLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	SBMirrorLocatorReset(l);
}

ZEND_FUNCTION(SBMirrorLocatorRetain)
{
	zval *locator;
	SBMirrorLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBMirrorLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpsb_box(return_value, (void *) SBMirrorLocatorRetain(l), phpsb_ce_SBMirrorLocatorRef, NULL, 0);
	phpsb_retained(Z_OBJ_P(return_value));
}

ZEND_FUNCTION(SBMirrorLocatorRelease)
{
	zval *locator;
	SBMirrorLocatorRef l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(locator, phpsb_ce_SBMirrorLocatorRef)
	ZEND_PARSE_PARAMETERS_END();

	l = phpsb_live_ptr(locator, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	SBMirrorLocatorRelease(l);
	phpsb_released(Z_OBJ_P(locator));
}

void phpsb_register_SBLocator(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpsb_ce_SBScriptLocatorRef = register_class_SBScriptLocatorRef();
	phpsb_handle_setup(phpsb_ce_SBScriptLocatorRef);
	phpsb_ce_SBMirrorLocatorRef = register_class_SBMirrorLocatorRef();
	phpsb_handle_setup(phpsb_ce_SBMirrorLocatorRef);
	phpsb_ce_SBScriptAgent = register_class_SBScriptAgent();
	phpsb_record_setup(phpsb_ce_SBScriptAgent, phpsb_agent_read);
}
