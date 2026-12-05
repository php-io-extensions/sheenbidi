#ifndef PHPSB_RUNTIME_H
#define PHPSB_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_sheenbidi.h"
#include <SheenBidi/SheenBidi.h>

ZEND_BEGIN_MODULE_GLOBALS(sheenbidi)
	HashTable boxes;               /* (native address, class) => zend_object*, live handles only, not refcounted */
ZEND_END_MODULE_GLOBALS(sheenbidi)

ZEND_EXTERN_MODULE_GLOBALS(sheenbidi)
#define PHPSB_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(sheenbidi, v)

typedef struct {
	void *ptr;                     /* the native object; NULL once released, or from fromPointer(0) */
	zval keep;                     /* the PHP string the native object reads through its SBCodepointSequence; undef for none */
	uint32_t refs;                 /* the references PHP holds: 1 from a Create call, one more for each Retain */
	zend_object std;
} phpsb_handle;

static zend_always_inline phpsb_handle *phpsb_handle_from(zend_object *obj)
{
	return (phpsb_handle *) ((char *) obj - XtOffsetOf(phpsb_handle, std));
}

/* Handle class setup: object layout, no clone, not serializable, final. Each call site keeps its own static
 * handler table, so there is no limit on the number of handle classes. */
void phpsb_handle_setup_in(zend_object_handlers *h, zend_class_entry *ce);
#define phpsb_handle_setup(ce) do { static zend_object_handlers phpsb_h_; phpsb_handle_setup_in(&phpsb_h_, (ce)); } while (0)
/* Record class setup: a handle class whose properties read, through read, the native record it holds each time
 * PHP reads them; a handle that holds NULL has no record, and a read of one is refused. */
typedef struct {
	zend_object_handlers std;
	zend_object_read_property_t read;
} phpsb_record_handlers;
void phpsb_record_setup_in(phpsb_record_handlers *h, zend_class_entry *ce, zend_object_read_property_t read);
#define phpsb_record_setup(ce, read) do { static phpsb_record_handlers phpsb_r_; phpsb_record_setup_in(&phpsb_r_, (ce), (read)); } while (0)
/* Struct class setup: final, no clone, not serializable. */
void phpsb_struct_setup(zend_class_entry *ce);
/* The PHP object holding ptr, or a new one of class ce holding refs references (1 from a Create call, 0 from
 * fromPointer()); NULL ptr → null. keep, when not NULL, is the string a new handle's native object reads: the
 * handle holds it until its last release. */
void phpsb_box(zval *rv, void *ptr, zend_class_entry *ce, zval *keep, uint32_t refs);
/* The native pointer a handle holds (NULL once released, or from fromPointer(0)). */
void *phpsb_handle_ptr(zval *zv);
/* The native pointer of handle parameter arg_num for a call that dereferences it: NULL, with a ValueError, when
 * the handle holds NULL. */
void *phpsb_live_ptr(zval *zv, uint32_t arg_num);
/* After a Retain call: PHP holds one more reference. */
void phpsb_retained(zend_object *obj);
/* After a Release call: PHP holds one reference fewer, and with none left the handle is released. */
void phpsb_released(zend_object *obj);
/* Sets what a handle keeps: a copy of keep when it is a string, else nothing. */
void phpsb_keep(zend_object *obj, zval *keep);
/* What a handle keeps: its string, or NULL. */
static zend_always_inline zval *phpsb_kept(zend_object *obj)
{
	return Z_TYPE(phpsb_handle_from(obj)->keep) == IS_STRING ? &phpsb_handle_from(obj)->keep : NULL;
}
/* The SBCodepointSequence parameter arg_num copied into seq, its stringBuffer pointing into the PHP string.
 * false, with an exception, when a property cannot be read, or when SheenBidi would read stringLength code units
 * past the end of the string; null_read says whether the call reads a NULL stringBuffer (SBAlgorithmCreate
 * declines one). buffer, when not NULL, is set to the stringBuffer string, or NULL; the property holds it for the
 * length of the call. */
bool phpsb_sequence_in(zval *obj, uint32_t arg_num, bool null_read, SBCodepointSequence *seq, zend_string **buffer);
/* The code units of string parameter arg_num, of unit bytes each, that a decoder reads: false, with a
 * ValueError, when length is past the end of the string. */
bool phpsb_units(zend_string *buffer, zend_long length, size_t unit, uint32_t arg_num);

#ifdef PHPSB_PROBES
bool phpsb_probe_off(const char *id);
# define PHPSB_PROBE_OFF(id) phpsb_probe_off(id)
#else
# define PHPSB_PROBE_OFF(id) 0
#endif

/* __construct (private, empty), pointer() and fromPointer() for a handle class. fromPointer(0) answers a
 * handle that holds NULL. Any other address is trusted; a handle made from one holds no reference. */
#define PHPSB_HANDLE_METHODS(cls) \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); } \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) phpsb_handle_ptr(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		zend_class_entry *scope = zend_get_called_scope(execute_data); \
		if (p == 0) { object_init_ex(return_value, scope); return; } \
		phpsb_box(return_value, (void *) (uintptr_t) p, scope, NULL, 0); }

extern zend_class_entry *phpsb_ce_SBCodepointSequence;
extern zend_class_entry *phpsb_ce_SBAlgorithmRef;
extern zend_class_entry *phpsb_ce_SBParagraphRef;
extern zend_class_entry *phpsb_ce_SBLineRef;
extern zend_class_entry *phpsb_ce_SBRun;
extern zend_class_entry *phpsb_ce_SBScriptAgent;
extern zend_class_entry *phpsb_ce_SBScriptLocatorRef;
extern zend_class_entry *phpsb_ce_SBMirrorLocatorRef;

void phpsb_register_SBCodepoint(int module_number);
void phpsb_register_SBAlgorithm(int module_number);
void phpsb_register_SBLocator(int module_number);

#endif
