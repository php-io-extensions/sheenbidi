/*
 * sheenbidi: 1:1 bindings of SheenBidi at the 3.0.0 API. Functions, handles, structs and constants keep their
 * C names. Dropping the last PHP reference does not release the native object.
 */

#include "runtime.h"
#include "ext/standard/info.h"
#include "../stubs/sheenbidi_arginfo.h"

ZEND_DECLARE_MODULE_GLOBALS(sheenbidi)

static PHP_GINIT_FUNCTION(sheenbidi)
{
#if defined(COMPILE_DL_SHEENBIDI) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&sheenbidi_globals->boxes, 64, NULL, NULL, 1);
}

static PHP_GSHUTDOWN_FUNCTION(sheenbidi)
{
	zend_hash_destroy(&sheenbidi_globals->boxes);
}

PHP_MINIT_FUNCTION(sheenbidi)
{
	register_sheenbidi_symbols(module_number);
#ifdef PHPSB_PROBES
	/* A probe build: env PHPSB_PROBE_OFF=<site id> turns that kept refusal off (tests/Probes). */
	REGISTER_BOOL_CONSTANT("PHPSB_PROBES", true, CONST_PERSISTENT);
#endif
	phpsb_register_SBCodepoint(module_number);
	phpsb_register_SBAlgorithm(module_number);
	phpsb_register_SBLocator(module_number);

	return SUCCESS;
}

PHP_RINIT_FUNCTION(sheenbidi)
{
#if defined(COMPILE_DL_SHEENBIDI) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

PHP_MINFO_FUNCTION(sheenbidi)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "sheenbidi support", "enabled");
	php_info_print_table_row(2, "Version", PHP_SHEENBIDI_VERSION);
	php_info_print_table_row(2, "SheenBidi headers", SHEENBIDI_VERSION_STRING);
	php_info_print_table_row(2, "SheenBidi library", SBVersionGetString());
	php_info_print_table_end();
}

zend_module_entry sheenbidi_module_entry = {
	STANDARD_MODULE_HEADER,
	"sheenbidi",
	NULL,
	PHP_MINIT(sheenbidi),
	NULL,
	PHP_RINIT(sheenbidi),
	NULL,
	PHP_MINFO(sheenbidi),
	PHP_SHEENBIDI_VERSION,
	PHP_MODULE_GLOBALS(sheenbidi),
	PHP_GINIT(sheenbidi),
	PHP_GSHUTDOWN(sheenbidi),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_SHEENBIDI
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(sheenbidi)
#endif
