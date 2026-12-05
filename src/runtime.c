#include "runtime.h"

/* The boxes key: one PHP object per native address and class, so a fromPointer() of another class at the
 * same address does not clear a live handle. */
typedef struct {
	void *ptr;
	zend_class_entry *ce;
} phpsb_box_key;

static zend_object_handlers phpsb_struct_handlers;

static zend_object *phpsb_create_object(zend_class_entry *ce)
{
	phpsb_handle *intern = zend_object_alloc(sizeof(phpsb_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = ce->default_object_handlers;
	intern->ptr = NULL;
	intern->refs = 0;
	ZVAL_UNDEF(&intern->keep);

	return &intern->std;
}

static void phpsb_forget(phpsb_handle *intern)
{
	phpsb_box_key key = { intern->ptr, intern->std.ce };

	if (intern->ptr != NULL
		&& zend_hash_str_find_ptr(&PHPSB_G(boxes), (const char *) &key, sizeof(key)) == &intern->std) {
		zend_hash_str_del(&PHPSB_G(boxes), (const char *) &key, sizeof(key));
	}
}

static void phpsb_free_object(zend_object *object)
{
	phpsb_handle *intern = phpsb_handle_from(object);

	phpsb_forget(intern);
	intern->ptr = NULL;
	zval_ptr_dtor(&intern->keep);
	ZVAL_UNDEF(&intern->keep);
	zend_object_std_dtor(object);
}

void phpsb_handle_setup_in(zend_object_handlers *h, zend_class_entry *ce)
{
	memcpy(h, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	h->offset = XtOffsetOf(phpsb_handle, std);
	h->free_obj = phpsb_free_object;
	h->clone_obj = NULL;
	ce->create_object = phpsb_create_object;
	ce->default_object_handlers = h;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

/* A record property reads the native record; a handle that holds NULL has none to read. */
static zval *phpsb_read_record(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	if (!PHPSB_PROBE_OFF("sheenbidi-null-record") && phpsb_handle_from(obj)->ptr == NULL) {
		zend_value_error("%s holds NULL: it was made from address 0", ZSTR_VAL(obj->ce->name)); /* binding:sheenbidi-null-record */
		return &EG(uninitialized_zval);
	}
	return ((const phpsb_record_handlers *) obj->handlers)->read(obj, name, type, cache_slot, rv);
}

/* isset() and empty() on a record property ask the native record; a handle that holds NULL has none. */
static int phpsb_has_record(zend_object *obj, zend_string *name, int check_empty, void **cache_slot)
{
	zval rv, *value;
	int has;

	if (phpsb_handle_from(obj)->ptr == NULL) {
		return zend_std_has_property(obj, name, check_empty, cache_slot);
	}
	value = obj->handlers->read_property(obj, name, BP_VAR_IS, NULL, &rv);
	has = check_empty == ZEND_PROPERTY_NOT_EMPTY ? zend_is_true(value) : Z_TYPE_P(value) != IS_NULL;
	if (value == &rv) {
		zval_ptr_dtor(&rv);
	}
	return has;
}

/* var_dump() and print_r() show the native record, read field by field. */
static HashTable *phpsb_record_debug_info(zend_object *obj, int *is_temp)
{
	zend_property_info *info;
	HashTable *fields;

	if (phpsb_handle_from(obj)->ptr == NULL) {
		*is_temp = 0;
		return zend_std_get_properties(obj);
	}
	*is_temp = 1;
	fields = zend_new_array(zend_hash_num_elements(&obj->ce->properties_info));
	ZEND_HASH_MAP_FOREACH_PTR(&obj->ce->properties_info, info) {
		zval rv, copy, *value;

		if (info->flags & ZEND_ACC_STATIC) {
			continue;
		}
		value = obj->handlers->read_property(obj, info->name, BP_VAR_IS, NULL, &rv);
		ZVAL_COPY(&copy, value);
		if (value == &rv) {
			zval_ptr_dtor(&rv);
		}
		zend_hash_update(fields, info->name, &copy);
	} ZEND_HASH_FOREACH_END();

	return fields;
}

void phpsb_record_setup_in(phpsb_record_handlers *h, zend_class_entry *ce, zend_object_read_property_t read)
{
	phpsb_handle_setup_in(&h->std, ce);
	h->read = read;
	h->std.read_property = phpsb_read_record;
	h->std.has_property = phpsb_has_record;
	h->std.get_debug_info = phpsb_record_debug_info;
}

void phpsb_struct_setup(zend_class_entry *ce)
{
	static bool ready = false;

	if (!ready) {
		memcpy(&phpsb_struct_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
		phpsb_struct_handlers.clone_obj = NULL;
		ready = true;
	}
	ce->default_object_handlers = &phpsb_struct_handlers;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

void phpsb_box(zval *rv, void *ptr, zend_class_entry *ce, zval *keep, uint32_t refs)
{
	phpsb_box_key key = { ptr, ce };
	zend_object *existing;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	existing = zend_hash_str_find_ptr(&PHPSB_G(boxes), (const char *) &key, sizeof(key));
	if (existing != NULL) {
		ZVAL_OBJ_COPY(rv, existing);
		return;
	}
	object_init_ex(rv, ce);
	phpsb_handle_from(Z_OBJ_P(rv))->ptr = ptr;
	phpsb_handle_from(Z_OBJ_P(rv))->refs = refs;
	phpsb_keep(Z_OBJ_P(rv), keep);
	zend_hash_str_update_ptr(&PHPSB_G(boxes), (const char *) &key, sizeof(key), Z_OBJ_P(rv));
}

void *phpsb_handle_ptr(zval *zv)
{
	return phpsb_handle_from(Z_OBJ_P(zv))->ptr;
}

void *phpsb_live_ptr(zval *zv, uint32_t arg_num)
{
	void *ptr = phpsb_handle_ptr(zv);

	if (!PHPSB_PROBE_OFF("sheenbidi-null-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, "holds NULL: it was released, or made from address 0"); /* binding:sheenbidi-null-handle */
	}
	return ptr;
}

void phpsb_keep(zend_object *obj, zval *keep)
{
	phpsb_handle *intern = phpsb_handle_from(obj);
	zval old;

	ZVAL_COPY_VALUE(&old, &intern->keep);
	if (keep != NULL && Z_TYPE_P(keep) == IS_STRING) {
		ZVAL_COPY(&intern->keep, keep);
	} else {
		ZVAL_UNDEF(&intern->keep);
	}
	zval_ptr_dtor(&old);
}

void phpsb_retained(zend_object *obj)
{
	phpsb_handle_from(obj)->refs++;
}

void phpsb_released(zend_object *obj)
{
	phpsb_handle *intern = phpsb_handle_from(obj);

	if (intern->refs > 1) {
		intern->refs--;
		return;
	}
	phpsb_forget(intern);
	intern->ptr = NULL;
	intern->refs = 0;
	phpsb_keep(obj, NULL);
}

/* The bytes of one code unit of an encoding SheenBidi decodes; 0 for an encoding it does not, whose buffer it
 * never reads. */
static size_t phpsb_unit(SBStringEncoding encoding)
{
	switch (encoding) {
	case SBStringEncodingUTF8:
		return 1;
	case SBStringEncodingUTF16:
		return 2;
	case SBStringEncodingUTF32:
		return 4;
	}
	return 0;
}

bool phpsb_sequence_in(zval *obj, uint32_t arg_num, bool null_read, SBCodepointSequence *seq, zend_string **buffer)
{
	zval rv_encoding, rv_string, rv_length;
	zval *encoding, *string, *length;
	size_t unit, units;

	encoding = zend_read_property(phpsb_ce_SBCodepointSequence, Z_OBJ_P(obj), ZEND_STRL("stringEncoding"), 0, &rv_encoding);
	if (EG(exception)) {
		return false;
	}
	string = zend_read_property(phpsb_ce_SBCodepointSequence, Z_OBJ_P(obj), ZEND_STRL("stringBuffer"), 0, &rv_string);
	if (EG(exception)) {
		return false;
	}
	length = zend_read_property(phpsb_ce_SBCodepointSequence, Z_OBJ_P(obj), ZEND_STRL("stringLength"), 0, &rv_length);
	if (EG(exception)) {
		return false;
	}

	seq->stringEncoding = (SBStringEncoding) Z_LVAL_P(encoding);
	seq->stringBuffer = Z_TYPE_P(string) == IS_STRING ? ZSTR_VAL(Z_STR_P(string)) : NULL;
	seq->stringLength = (SBUInteger) Z_LVAL_P(length);

	unit = phpsb_unit(seq->stringEncoding);
	units = Z_TYPE_P(string) == IS_STRING ? ZSTR_LEN(Z_STR_P(string)) / (unit > 0 ? unit : 1) : 0;
	if (!PHPSB_PROBE_OFF("sheenbidi-sequence-length") && unit > 0 && (seq->stringBuffer != NULL || null_read)
		&& seq->stringLength > units) {
		zend_argument_value_error(arg_num, "has a stringLength of " ZEND_ULONG_FMT " code units, past the %zu its stringBuffer holds", (zend_ulong) seq->stringLength, units); /* binding:sheenbidi-sequence-length */
		return false;
	}
	if (buffer != NULL) {
		*buffer = Z_TYPE_P(string) == IS_STRING ? Z_STR_P(string) : NULL;
	}
	return true;
}

bool phpsb_units(zend_string *buffer, zend_long length, size_t unit, uint32_t arg_num)
{
	size_t units = ZSTR_LEN(buffer) / unit;

	if (!PHPSB_PROBE_OFF("sheenbidi-buffer-length") && (zend_ulong) length > units) {
		zend_argument_value_error(arg_num, "is " ZEND_ULONG_FMT " code units, past the %zu the buffer holds", (zend_ulong) length, units); /* binding:sheenbidi-buffer-length */
		return false;
	}
	return true;
}

#ifdef PHPSB_PROBES
bool phpsb_probe_off(const char *id)
{
	const char *off = getenv("PHPSB_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
