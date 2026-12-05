#include "runtime.h"
#include "../stubs/SBCodepoint_arginfo.h"

zend_class_entry *phpsb_ce_SBCodepointSequence;

ZEND_FUNCTION(SBCodepointGetBidiType)
{
	zend_long codepoint;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(codepoint)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(SBCodepointGetBidiType((SBCodepoint) codepoint));
}

ZEND_FUNCTION(SBCodepointGetGeneralCategory)
{
	zend_long codepoint;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(codepoint)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(SBCodepointGetGeneralCategory((SBCodepoint) codepoint));
}

ZEND_FUNCTION(SBCodepointGetMirror)
{
	zend_long codepoint;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(codepoint)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(SBCodepointGetMirror((SBCodepoint) codepoint));
}

ZEND_FUNCTION(SBCodepointGetScript)
{
	zend_long codepoint;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(codepoint)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(SBCodepointGetScript((SBCodepoint) codepoint));
}

ZEND_FUNCTION(SBCodepointDecodeNextFromUTF8)
{
	zend_string *buffer;
	zend_long length;
	zval *index;
	SBUInteger at;
	SBCodepoint codepoint;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(buffer)
		Z_PARAM_LONG(length)
		Z_PARAM_ZVAL(index)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpsb_units(buffer, length, 1, 2)) {
		RETURN_THROWS();
	}
	at = (SBUInteger) zval_get_long(Z_REFVAL_P(index));
	codepoint = SBCodepointDecodeNextFromUTF8((const SBUInt8 *) ZSTR_VAL(buffer), (SBUInteger) length, &at);
	ZEND_TRY_ASSIGN_REF_LONG(index, (zend_long) at);
	RETURN_LONG(codepoint);
}

ZEND_FUNCTION(SBCodepointDecodePreviousFromUTF8)
{
	zend_string *buffer;
	zend_long length;
	zval *index;
	SBUInteger at;
	SBCodepoint codepoint;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(buffer)
		Z_PARAM_LONG(length)
		Z_PARAM_ZVAL(index)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpsb_units(buffer, length, 1, 2)) {
		RETURN_THROWS();
	}
	at = (SBUInteger) zval_get_long(Z_REFVAL_P(index));
	codepoint = SBCodepointDecodePreviousFromUTF8((const SBUInt8 *) ZSTR_VAL(buffer), (SBUInteger) length, &at);
	ZEND_TRY_ASSIGN_REF_LONG(index, (zend_long) at);
	RETURN_LONG(codepoint);
}

ZEND_FUNCTION(SBCodepointDecodeNextFromUTF16)
{
	zend_string *buffer;
	zend_long length;
	zval *index;
	SBUInteger at;
	SBCodepoint codepoint;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(buffer)
		Z_PARAM_LONG(length)
		Z_PARAM_ZVAL(index)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpsb_units(buffer, length, sizeof(SBUInt16), 2)) {
		RETURN_THROWS();
	}
	at = (SBUInteger) zval_get_long(Z_REFVAL_P(index));
	codepoint = SBCodepointDecodeNextFromUTF16((const SBUInt16 *) ZSTR_VAL(buffer), (SBUInteger) length, &at);
	ZEND_TRY_ASSIGN_REF_LONG(index, (zend_long) at);
	RETURN_LONG(codepoint);
}

ZEND_FUNCTION(SBCodepointDecodePreviousFromUTF16)
{
	zend_string *buffer;
	zend_long length;
	zval *index;
	SBUInteger at;
	SBCodepoint codepoint;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(buffer)
		Z_PARAM_LONG(length)
		Z_PARAM_ZVAL(index)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpsb_units(buffer, length, sizeof(SBUInt16), 2)) {
		RETURN_THROWS();
	}
	at = (SBUInteger) zval_get_long(Z_REFVAL_P(index));
	codepoint = SBCodepointDecodePreviousFromUTF16((const SBUInt16 *) ZSTR_VAL(buffer), (SBUInteger) length, &at);
	ZEND_TRY_ASSIGN_REF_LONG(index, (zend_long) at);
	RETURN_LONG(codepoint);
}

ZEND_FUNCTION(SBCodepointSequenceGetCodepointBefore)
{
	zval *sequence, *string_index;
	SBCodepointSequence seq;
	SBUInteger at;
	SBCodepoint codepoint;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(sequence, phpsb_ce_SBCodepointSequence)
		Z_PARAM_ZVAL(string_index)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpsb_sequence_in(sequence, 1, true, &seq, NULL)) {
		RETURN_THROWS();
	}
	at = (SBUInteger) zval_get_long(Z_REFVAL_P(string_index));
	codepoint = SBCodepointSequenceGetCodepointBefore(&seq, &at);
	ZEND_TRY_ASSIGN_REF_LONG(string_index, (zend_long) at);
	RETURN_LONG(codepoint);
}

ZEND_FUNCTION(SBCodepointSequenceGetCodepointAt)
{
	zval *sequence, *string_index;
	SBCodepointSequence seq;
	SBUInteger at;
	SBCodepoint codepoint;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(sequence, phpsb_ce_SBCodepointSequence)
		Z_PARAM_ZVAL(string_index)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpsb_sequence_in(sequence, 1, true, &seq, NULL)) {
		RETURN_THROWS();
	}
	at = (SBUInteger) zval_get_long(Z_REFVAL_P(string_index));
	codepoint = SBCodepointSequenceGetCodepointAt(&seq, &at);
	ZEND_TRY_ASSIGN_REF_LONG(string_index, (zend_long) at);
	RETURN_LONG(codepoint);
}

ZEND_FUNCTION(SBScriptGetUnicodeTag)
{
	zend_long script;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(script)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(SBScriptGetUnicodeTag((SBScript) script));
}

ZEND_FUNCTION(SBVersionGetString)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_STRING(SBVersionGetString());
}

void phpsb_register_SBCodepoint(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpsb_ce_SBCodepointSequence = register_class_SBCodepointSequence();
	phpsb_struct_setup(phpsb_ce_SBCodepointSequence);
}
