#ifndef PHP_SHEENBIDI_H
#define PHP_SHEENBIDI_H

extern zend_module_entry sheenbidi_module_entry;
#define phpext_sheenbidi_ptr &sheenbidi_module_entry

#define PHP_SHEENBIDI_VERSION "0.11.0"

#if defined(ZTS) && defined(COMPILE_DL_SHEENBIDI)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
