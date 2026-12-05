/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 01db30c8bf15fedeabc9c065504651e3ab51ef28 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBAlgorithmCreate, 0, 1, SBAlgorithmRef, 1)
	ZEND_ARG_OBJ_INFO(0, codepointSequence, SBCodepointSequence, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBAlgorithmGetBidiTypesPtr, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, algorithm, SBAlgorithmRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBAlgorithmGetParagraphBoundary, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, algorithm, SBAlgorithmRef, 0)
	ZEND_ARG_TYPE_INFO(0, paragraphOffset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, suggestedLength, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, acutalLength, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(1, separatorLength, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBAlgorithmCreateParagraph, 0, 4, SBParagraphRef, 1)
	ZEND_ARG_OBJ_INFO(0, algorithm, SBAlgorithmRef, 0)
	ZEND_ARG_TYPE_INFO(0, paragraphOffset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, suggestedLength, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, baseLevel, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBAlgorithmRetain, 0, 1, SBAlgorithmRef, 0)
	ZEND_ARG_OBJ_INFO(0, algorithm, SBAlgorithmRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBAlgorithmRelease, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, algorithm, SBAlgorithmRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBParagraphGetOffset, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, paragraph, SBParagraphRef, 0)
ZEND_END_ARG_INFO()

#define arginfo_SBParagraphGetLength arginfo_SBParagraphGetOffset

#define arginfo_SBParagraphGetBaseLevel arginfo_SBParagraphGetOffset

#define arginfo_SBParagraphGetLevelsPtr arginfo_SBParagraphGetOffset

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBParagraphCreateLine, 0, 3, SBLineRef, 1)
	ZEND_ARG_OBJ_INFO(0, paragraph, SBParagraphRef, 0)
	ZEND_ARG_TYPE_INFO(0, lineOffset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lineLength, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBParagraphRetain, 0, 1, SBParagraphRef, 0)
	ZEND_ARG_OBJ_INFO(0, paragraph, SBParagraphRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBParagraphRelease, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, paragraph, SBParagraphRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBLineGetOffset, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, line, SBLineRef, 0)
ZEND_END_ARG_INFO()

#define arginfo_SBLineGetLength arginfo_SBLineGetOffset

#define arginfo_SBLineGetRunCount arginfo_SBLineGetOffset

#define arginfo_SBLineGetRunsPtr arginfo_SBLineGetOffset

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBLineRetain, 0, 1, SBLineRef, 0)
	ZEND_ARG_OBJ_INFO(0, line, SBLineRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBLineRelease, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, line, SBLineRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_SBAlgorithmRef___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_SBAlgorithmRef_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_SBAlgorithmRef_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_SBParagraphRef___construct arginfo_class_SBAlgorithmRef___construct

#define arginfo_class_SBParagraphRef_pointer arginfo_class_SBAlgorithmRef_pointer

#define arginfo_class_SBParagraphRef_fromPointer arginfo_class_SBAlgorithmRef_fromPointer

#define arginfo_class_SBLineRef___construct arginfo_class_SBAlgorithmRef___construct

#define arginfo_class_SBLineRef_pointer arginfo_class_SBAlgorithmRef_pointer

#define arginfo_class_SBLineRef_fromPointer arginfo_class_SBAlgorithmRef_fromPointer

#define arginfo_class_SBRun___construct arginfo_class_SBAlgorithmRef___construct

#define arginfo_class_SBRun_pointer arginfo_class_SBAlgorithmRef_pointer

#define arginfo_class_SBRun_fromPointer arginfo_class_SBAlgorithmRef_fromPointer

ZEND_FUNCTION(SBAlgorithmCreate);
ZEND_FUNCTION(SBAlgorithmGetBidiTypesPtr);
ZEND_FUNCTION(SBAlgorithmGetParagraphBoundary);
ZEND_FUNCTION(SBAlgorithmCreateParagraph);
ZEND_FUNCTION(SBAlgorithmRetain);
ZEND_FUNCTION(SBAlgorithmRelease);
ZEND_FUNCTION(SBParagraphGetOffset);
ZEND_FUNCTION(SBParagraphGetLength);
ZEND_FUNCTION(SBParagraphGetBaseLevel);
ZEND_FUNCTION(SBParagraphGetLevelsPtr);
ZEND_FUNCTION(SBParagraphCreateLine);
ZEND_FUNCTION(SBParagraphRetain);
ZEND_FUNCTION(SBParagraphRelease);
ZEND_FUNCTION(SBLineGetOffset);
ZEND_FUNCTION(SBLineGetLength);
ZEND_FUNCTION(SBLineGetRunCount);
ZEND_FUNCTION(SBLineGetRunsPtr);
ZEND_FUNCTION(SBLineRetain);
ZEND_FUNCTION(SBLineRelease);
ZEND_METHOD(SBAlgorithmRef, __construct);
ZEND_METHOD(SBAlgorithmRef, pointer);
ZEND_METHOD(SBAlgorithmRef, fromPointer);
ZEND_METHOD(SBParagraphRef, __construct);
ZEND_METHOD(SBParagraphRef, pointer);
ZEND_METHOD(SBParagraphRef, fromPointer);
ZEND_METHOD(SBLineRef, __construct);
ZEND_METHOD(SBLineRef, pointer);
ZEND_METHOD(SBLineRef, fromPointer);
ZEND_METHOD(SBRun, __construct);
ZEND_METHOD(SBRun, pointer);
ZEND_METHOD(SBRun, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(SBAlgorithmCreate, arginfo_SBAlgorithmCreate)
	ZEND_FE(SBAlgorithmGetBidiTypesPtr, arginfo_SBAlgorithmGetBidiTypesPtr)
	ZEND_FE(SBAlgorithmGetParagraphBoundary, arginfo_SBAlgorithmGetParagraphBoundary)
	ZEND_FE(SBAlgorithmCreateParagraph, arginfo_SBAlgorithmCreateParagraph)
	ZEND_FE(SBAlgorithmRetain, arginfo_SBAlgorithmRetain)
	ZEND_FE(SBAlgorithmRelease, arginfo_SBAlgorithmRelease)
	ZEND_FE(SBParagraphGetOffset, arginfo_SBParagraphGetOffset)
	ZEND_FE(SBParagraphGetLength, arginfo_SBParagraphGetLength)
	ZEND_FE(SBParagraphGetBaseLevel, arginfo_SBParagraphGetBaseLevel)
	ZEND_FE(SBParagraphGetLevelsPtr, arginfo_SBParagraphGetLevelsPtr)
	ZEND_FE(SBParagraphCreateLine, arginfo_SBParagraphCreateLine)
	ZEND_FE(SBParagraphRetain, arginfo_SBParagraphRetain)
	ZEND_FE(SBParagraphRelease, arginfo_SBParagraphRelease)
	ZEND_FE(SBLineGetOffset, arginfo_SBLineGetOffset)
	ZEND_FE(SBLineGetLength, arginfo_SBLineGetLength)
	ZEND_FE(SBLineGetRunCount, arginfo_SBLineGetRunCount)
	ZEND_FE(SBLineGetRunsPtr, arginfo_SBLineGetRunsPtr)
	ZEND_FE(SBLineRetain, arginfo_SBLineRetain)
	ZEND_FE(SBLineRelease, arginfo_SBLineRelease)
	ZEND_FE_END
};

static const zend_function_entry class_SBAlgorithmRef_methods[] = {
	ZEND_ME(SBAlgorithmRef, __construct, arginfo_class_SBAlgorithmRef___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(SBAlgorithmRef, pointer, arginfo_class_SBAlgorithmRef_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(SBAlgorithmRef, fromPointer, arginfo_class_SBAlgorithmRef_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_SBParagraphRef_methods[] = {
	ZEND_ME(SBParagraphRef, __construct, arginfo_class_SBParagraphRef___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(SBParagraphRef, pointer, arginfo_class_SBParagraphRef_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(SBParagraphRef, fromPointer, arginfo_class_SBParagraphRef_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_SBLineRef_methods[] = {
	ZEND_ME(SBLineRef, __construct, arginfo_class_SBLineRef___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(SBLineRef, pointer, arginfo_class_SBLineRef_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(SBLineRef, fromPointer, arginfo_class_SBLineRef_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_SBRun_methods[] = {
	ZEND_ME(SBRun, __construct, arginfo_class_SBRun___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(SBRun, pointer, arginfo_class_SBRun_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(SBRun, fromPointer, arginfo_class_SBRun_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_SBAlgorithmRef(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SBAlgorithmRef", class_SBAlgorithmRef_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_SBParagraphRef(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SBParagraphRef", class_SBParagraphRef_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_SBLineRef(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SBLineRef", class_SBLineRef_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_SBRun(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SBRun", class_SBRun_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_offset_default_value;
	ZVAL_UNDEF(&property_offset_default_value);
	zend_string *property_offset_name = zend_string_init("offset", sizeof("offset") - 1, 1);
	zend_declare_typed_property(class_entry, property_offset_name, &property_offset_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_offset_name);

	zval property_length_default_value;
	ZVAL_UNDEF(&property_length_default_value);
	zend_string *property_length_name = zend_string_init("length", sizeof("length") - 1, 1);
	zend_declare_typed_property(class_entry, property_length_name, &property_length_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_length_name);

	zval property_level_default_value;
	ZVAL_UNDEF(&property_level_default_value);
	zend_string *property_level_name = zend_string_init("level", sizeof("level") - 1, 1);
	zend_declare_typed_property(class_entry, property_level_name, &property_level_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_level_name);

	return class_entry;
}
