/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 914768ecf468634d43e926d6a6e322fa53b0447e */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBScriptLocatorCreate, 0, 0, SBScriptLocatorRef, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBScriptLocatorLoadCodepoints, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBScriptLocatorRef, 0)
	ZEND_ARG_OBJ_INFO(0, codepointSequence, SBCodepointSequence, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBScriptLocatorGetAgent, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBScriptLocatorRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBScriptLocatorMoveNext, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBScriptLocatorRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBScriptLocatorReset, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBScriptLocatorRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBScriptLocatorRetain, 0, 1, SBScriptLocatorRef, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBScriptLocatorRef, 0)
ZEND_END_ARG_INFO()

#define arginfo_SBScriptLocatorRelease arginfo_SBScriptLocatorReset

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBMirrorLocatorCreate, 0, 0, SBMirrorLocatorRef, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBMirrorLocatorLoadLine, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBMirrorLocatorRef, 0)
	ZEND_ARG_OBJ_INFO(0, line, SBLineRef, 1)
	ZEND_ARG_TYPE_INFO(0, stringBuffer, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBMirrorLocatorGetAgent, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBMirrorLocatorRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBMirrorLocatorMoveNext, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBMirrorLocatorRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SBMirrorLocatorReset, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBMirrorLocatorRef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SBMirrorLocatorRetain, 0, 1, SBMirrorLocatorRef, 0)
	ZEND_ARG_OBJ_INFO(0, locator, SBMirrorLocatorRef, 0)
ZEND_END_ARG_INFO()

#define arginfo_SBMirrorLocatorRelease arginfo_SBMirrorLocatorReset

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_SBScriptLocatorRef___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_SBScriptLocatorRef_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_SBScriptLocatorRef_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_SBMirrorLocatorRef___construct arginfo_class_SBScriptLocatorRef___construct

#define arginfo_class_SBMirrorLocatorRef_pointer arginfo_class_SBScriptLocatorRef_pointer

#define arginfo_class_SBMirrorLocatorRef_fromPointer arginfo_class_SBScriptLocatorRef_fromPointer

#define arginfo_class_SBScriptAgent___construct arginfo_class_SBScriptLocatorRef___construct

#define arginfo_class_SBScriptAgent_pointer arginfo_class_SBScriptLocatorRef_pointer

#define arginfo_class_SBScriptAgent_fromPointer arginfo_class_SBScriptLocatorRef_fromPointer

ZEND_FUNCTION(SBScriptLocatorCreate);
ZEND_FUNCTION(SBScriptLocatorLoadCodepoints);
ZEND_FUNCTION(SBScriptLocatorGetAgent);
ZEND_FUNCTION(SBScriptLocatorMoveNext);
ZEND_FUNCTION(SBScriptLocatorReset);
ZEND_FUNCTION(SBScriptLocatorRetain);
ZEND_FUNCTION(SBScriptLocatorRelease);
ZEND_FUNCTION(SBMirrorLocatorCreate);
ZEND_FUNCTION(SBMirrorLocatorLoadLine);
ZEND_FUNCTION(SBMirrorLocatorGetAgent);
ZEND_FUNCTION(SBMirrorLocatorMoveNext);
ZEND_FUNCTION(SBMirrorLocatorReset);
ZEND_FUNCTION(SBMirrorLocatorRetain);
ZEND_FUNCTION(SBMirrorLocatorRelease);
ZEND_METHOD(SBScriptLocatorRef, __construct);
ZEND_METHOD(SBScriptLocatorRef, pointer);
ZEND_METHOD(SBScriptLocatorRef, fromPointer);
ZEND_METHOD(SBMirrorLocatorRef, __construct);
ZEND_METHOD(SBMirrorLocatorRef, pointer);
ZEND_METHOD(SBMirrorLocatorRef, fromPointer);
ZEND_METHOD(SBScriptAgent, __construct);
ZEND_METHOD(SBScriptAgent, pointer);
ZEND_METHOD(SBScriptAgent, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(SBScriptLocatorCreate, arginfo_SBScriptLocatorCreate)
	ZEND_FE(SBScriptLocatorLoadCodepoints, arginfo_SBScriptLocatorLoadCodepoints)
	ZEND_FE(SBScriptLocatorGetAgent, arginfo_SBScriptLocatorGetAgent)
	ZEND_FE(SBScriptLocatorMoveNext, arginfo_SBScriptLocatorMoveNext)
	ZEND_FE(SBScriptLocatorReset, arginfo_SBScriptLocatorReset)
	ZEND_FE(SBScriptLocatorRetain, arginfo_SBScriptLocatorRetain)
	ZEND_FE(SBScriptLocatorRelease, arginfo_SBScriptLocatorRelease)
	ZEND_FE(SBMirrorLocatorCreate, arginfo_SBMirrorLocatorCreate)
	ZEND_FE(SBMirrorLocatorLoadLine, arginfo_SBMirrorLocatorLoadLine)
	ZEND_FE(SBMirrorLocatorGetAgent, arginfo_SBMirrorLocatorGetAgent)
	ZEND_FE(SBMirrorLocatorMoveNext, arginfo_SBMirrorLocatorMoveNext)
	ZEND_FE(SBMirrorLocatorReset, arginfo_SBMirrorLocatorReset)
	ZEND_FE(SBMirrorLocatorRetain, arginfo_SBMirrorLocatorRetain)
	ZEND_FE(SBMirrorLocatorRelease, arginfo_SBMirrorLocatorRelease)
	ZEND_FE_END
};

static const zend_function_entry class_SBScriptLocatorRef_methods[] = {
	ZEND_ME(SBScriptLocatorRef, __construct, arginfo_class_SBScriptLocatorRef___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(SBScriptLocatorRef, pointer, arginfo_class_SBScriptLocatorRef_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(SBScriptLocatorRef, fromPointer, arginfo_class_SBScriptLocatorRef_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_SBMirrorLocatorRef_methods[] = {
	ZEND_ME(SBMirrorLocatorRef, __construct, arginfo_class_SBMirrorLocatorRef___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(SBMirrorLocatorRef, pointer, arginfo_class_SBMirrorLocatorRef_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(SBMirrorLocatorRef, fromPointer, arginfo_class_SBMirrorLocatorRef_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_SBScriptAgent_methods[] = {
	ZEND_ME(SBScriptAgent, __construct, arginfo_class_SBScriptAgent___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(SBScriptAgent, pointer, arginfo_class_SBScriptAgent_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(SBScriptAgent, fromPointer, arginfo_class_SBScriptAgent_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_SBScriptLocatorRef(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SBScriptLocatorRef", class_SBScriptLocatorRef_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_SBMirrorLocatorRef(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SBMirrorLocatorRef", class_SBMirrorLocatorRef_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_SBScriptAgent(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SBScriptAgent", class_SBScriptAgent_methods);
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

	zval property_script_default_value;
	ZVAL_UNDEF(&property_script_default_value);
	zend_string *property_script_name = zend_string_init("script", sizeof("script") - 1, 1);
	zend_declare_typed_property(class_entry, property_script_name, &property_script_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_script_name);

	return class_entry;
}
