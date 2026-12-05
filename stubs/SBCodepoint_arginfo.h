/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: cab87c530a847599db927fdb33d756a034e7da44 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBCodepointGetBidiType, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, codepoint, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_SBCodepointGetGeneralCategory arginfo_SBCodepointGetBidiType

#define arginfo_SBCodepointGetMirror arginfo_SBCodepointGetBidiType

#define arginfo_SBCodepointGetScript arginfo_SBCodepointGetBidiType

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBCodepointDecodeNextFromUTF8, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, length, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_SBCodepointDecodePreviousFromUTF8 arginfo_SBCodepointDecodeNextFromUTF8

#define arginfo_SBCodepointDecodeNextFromUTF16 arginfo_SBCodepointDecodeNextFromUTF8

#define arginfo_SBCodepointDecodePreviousFromUTF16 arginfo_SBCodepointDecodeNextFromUTF8

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBCodepointSequenceGetCodepointBefore, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, codepointSequence, SBCodepointSequence, 0)
	ZEND_ARG_TYPE_INFO(1, stringIndex, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_SBCodepointSequenceGetCodepointAt arginfo_SBCodepointSequenceGetCodepointBefore

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBScriptGetUnicodeTag, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, script, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBVersionGetString, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(SBCodepointGetBidiType);
ZEND_FUNCTION(SBCodepointGetGeneralCategory);
ZEND_FUNCTION(SBCodepointGetMirror);
ZEND_FUNCTION(SBCodepointGetScript);
ZEND_FUNCTION(SBCodepointDecodeNextFromUTF8);
ZEND_FUNCTION(SBCodepointDecodePreviousFromUTF8);
ZEND_FUNCTION(SBCodepointDecodeNextFromUTF16);
ZEND_FUNCTION(SBCodepointDecodePreviousFromUTF16);
ZEND_FUNCTION(SBCodepointSequenceGetCodepointBefore);
ZEND_FUNCTION(SBCodepointSequenceGetCodepointAt);
ZEND_FUNCTION(SBScriptGetUnicodeTag);
ZEND_FUNCTION(SBVersionGetString);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(SBCodepointGetBidiType, arginfo_SBCodepointGetBidiType)
	ZEND_FE(SBCodepointGetGeneralCategory, arginfo_SBCodepointGetGeneralCategory)
	ZEND_FE(SBCodepointGetMirror, arginfo_SBCodepointGetMirror)
	ZEND_FE(SBCodepointGetScript, arginfo_SBCodepointGetScript)
	ZEND_FE(SBCodepointDecodeNextFromUTF8, arginfo_SBCodepointDecodeNextFromUTF8)
	ZEND_FE(SBCodepointDecodePreviousFromUTF8, arginfo_SBCodepointDecodePreviousFromUTF8)
	ZEND_FE(SBCodepointDecodeNextFromUTF16, arginfo_SBCodepointDecodeNextFromUTF16)
	ZEND_FE(SBCodepointDecodePreviousFromUTF16, arginfo_SBCodepointDecodePreviousFromUTF16)
	ZEND_FE(SBCodepointSequenceGetCodepointBefore, arginfo_SBCodepointSequenceGetCodepointBefore)
	ZEND_FE(SBCodepointSequenceGetCodepointAt, arginfo_SBCodepointSequenceGetCodepointAt)
	ZEND_FE(SBScriptGetUnicodeTag, arginfo_SBScriptGetUnicodeTag)
	ZEND_FE(SBVersionGetString, arginfo_SBVersionGetString)
	ZEND_FE_END
};

static zend_class_entry *register_class_SBCodepointSequence(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SBCodepointSequence", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_stringEncoding_default_value;
	ZVAL_LONG(&property_stringEncoding_default_value, 0);
	zend_string *property_stringEncoding_name = zend_string_init("stringEncoding", sizeof("stringEncoding") - 1, 1);
	zend_declare_typed_property(class_entry, property_stringEncoding_name, &property_stringEncoding_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_stringEncoding_name);

	zval property_stringBuffer_default_value;
	ZVAL_NULL(&property_stringBuffer_default_value);
	zend_string *property_stringBuffer_name = zend_string_init("stringBuffer", sizeof("stringBuffer") - 1, 1);
	zend_declare_typed_property(class_entry, property_stringBuffer_name, &property_stringBuffer_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_stringBuffer_name);

	zval property_stringLength_default_value;
	ZVAL_LONG(&property_stringLength_default_value, 0);
	zend_string *property_stringLength_name = zend_string_init("stringLength", sizeof("stringLength") - 1, 1);
	zend_declare_typed_property(class_entry, property_stringLength_name, &property_stringLength_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_stringLength_name);

	return class_entry;
}
