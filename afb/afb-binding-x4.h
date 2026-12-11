/*
 * Copyright (C) 2015-2026 IoT.bzh Company
 * Author: José Bollo <jose.bollo@iot.bzh>
 *
 * SPDX-License-Identifier: LGPL-3.0-only
 */

/**< @file afb/afb-binding-x4.h */

#pragma once

#if AFB_BINDING_VERSION == 4

#include "afb-binding-x4-itf.h"

/** types ******************************************************************/

typedef afb_api_x4_t     afb_api_t;
typedef afb_req_x4_t     afb_req_t;
typedef afb_event_x4_t   afb_event_t;
typedef afb_data_x4_t    afb_data_t;
typedef afb_type_x4_t    afb_type_t;
typedef afb_evfd_x4_t    afb_evfd_t;
typedef afb_timer_x4_t   afb_timer_t;

typedef afb_type_flags_x4_t     afb_type_flags_t;
typedef afb_type_converter_x4_t afb_type_converter_t;
typedef afb_type_updater_x4_t   afb_type_updater_t;

typedef afb_api_callback_x4_t     afb_api_callback_t;
typedef afb_req_callback_x4_t     afb_req_callback_t;
typedef afb_call_callback_x4_t    afb_call_callback_t;
typedef afb_subcall_callback_x4_t afb_subcall_callback_t;
typedef afb_check_callback_x4_t   afb_check_callback_t;
typedef afb_event_handler_x4_t    afb_event_handler_t;
typedef afb_type_converter_x4_t   afb_type_converter_t;
typedef afb_type_updater_x4_t     afb_type_updater_t;
typedef afb_evfd_handler_x4_t     afb_evfd_handler_t;
typedef afb_timer_handler_x4_t    afb_timer_handler_t;

/** constants ***********************************************************/

#define Afb_Type_Flags_Shareable	Afb_Type_Flags_x4_Shareable
#define Afb_Type_Flags_Streamable	Afb_Type_Flags_x4_Streamable
#define Afb_Type_Flags_Opaque		Afb_Type_Flags_x4_Opaque

/******************************************************************************/

#if !defined(AFB_BINDING_NO_ROOT) /* use with caution, see @ref validity-v4 */

/******************************************************************************/
/**
 * Default root binding's api that can be used when no explicit context is
 * available.
 *
 * When @ref afbBindingV4 is defined, this variable records the corresponding
 * api handler. Otherwise, it points to a fake handles that allows logging
 * and api creation.
 *
 * @see afbBindingV4entry
 * @see afbBindingV4
 * @see @ref validity-v4
 */
afb_api_t afbBindingV4root __attribute__((weak));

#endif

/******************************************************************************/
/**
 * Instanciation of the interface to the binder
 */
const struct afb_binding_x4r1_itf *afbBindingV4r1_itfptr __attribute__((weak));
short afbBindingV4_itf_revision  __attribute__((weak)) = AFB_BINDING_X4R1_ITF_REVISION;

/** DATA ***********************************************************/
/** @defgroup AFB_DATA
 *  @{ */

/**
 * Checks whether the 'data' is valid or not.
 *
 * @param data the data to check
 *
 * @return 0 if not valid or 1 if valid.
 */
static inline
int
afb_data_is_valid(
	afb_data_t data
) {
	return data != 0;
}

/**
 * Creates a new data instance of the given type with the given values of
 * pointer, size, dispose and closure.
 *
 * A data is defined by the 5 given values defined here:
 *
 *   - type: is the public type of the data (it can be NULL -not recommended-)
 *   - pointer: a pointer that can be NULL
 *   - size: a size that can be zero but that must be less than 4294967296 (2**32)
 *   - dispose: a function called with closure when data is no more referenced
 *              it can be NULL if nothing has to be done to release resources
 *   - closure: the closure for the dispose callback
 *
 * Once created, the data wraps public values type, pointer and size for its life time.
 * The life time of the data is given by reference counting done using
 * functions @see afb_data_addref and @see afb_data_unref
 *
 * When the data is no more used, it will release the data using dispose if
 * dispose is not null
 *
 * In case of error, if the dispose function is defined, it is called to release
 * the wrapped data. The closure given to the dispose function can be the given
 * pointer or can be any meaningful value.
 *
 * @param data     pointer to the created data
 * @param type     type of the data to created
 * @param pointer  pointer of the data to create
 * @param size     size of the data to create
 * @param dispose  a callback for releasing resources
 * @param closure  a closure for re the callback dispose
 *
 * @return 0 in case of successful creation or negative value in case of error.
 */
static inline
int
afb_create_data_raw(
	afb_data_t *data,
	afb_type_t type,
	const void *buffer,
	size_t size,
	void (*dispose)(void*),
	void *closure
) {
	return afbBindingV4r1_itfptr->create_data_raw(data, type, buffer, size, dispose, closure);
}

/**
 * Creates a new data instance of the given type by allocating memory
 * of the given size. The allocated memory filled with zeroes.
 *
 * This function is equivalent to (if allocation doesn't fails):
 *
 *    *pointer = calloc(1, size);
 *    return afb_create_data_raw(data, type, *pointer, size, free, *pointer);
 *
 * @param data     pointer to the created data
 * @param type     type of the data to created
 * @param pointer  pointer of the data to create
 * @param size     size of the data to create
 *
 * @return 0 in case of successful creation or negative value in case of error.
 */
static inline
int
afb_create_data_alloc(
	afb_data_t *data,
	afb_type_t type,
	void **pointer,
	size_t size
) {
	return afbBindingV4r1_itfptr->create_data_alloc(data, type, pointer, size);
}

/**
 * Creates a new data instance of the given type by copying the memory
 * given by pointer and size. The memory where data is copied can eventually
 * be shared.
 *
 * This function is equivalent to (except it returns valid code):
 *
 *    if (afb_create_data_alloc(data, type, &ptr, size, 0) >= 0)
 *        memcpy(ptr, pointer, size);
 *
 * @param data     pointer to the created data
 * @param type     type of the data to created
 * @param pointer  pointer of the data to create
 * @param size     size of the data to create
 *
 * @return 0 in case of successful creation or negative value in case of error.
 */
static inline
int
afb_create_data_copy(
	afb_data_t *data,
	afb_type_t type,
	const void *buffer,
	size_t size
) {
	return afbBindingV4r1_itfptr->create_data_copy(data, type, buffer, size);
}

/**
 * Increases the count of references of 'data'
 *
 * @param data the data
 *
 * @return the data
 */
static inline
afb_data_t
afb_data_addref(
	afb_data_t data
) {
	return afbBindingV4r1_itfptr->data_addref(data);
}

/**
 * Decreases the count of references of 'data'.
 * Call this function when the data is no more used.
 * It destroys the data when the reference count falls to zero.
 *
 * @param data the data
 */
static inline
void
afb_data_unref(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_unref(data);
}

/**
 * Gets a new instance of the 'data' converted to the 'type'
 *
 * If a data is returned (no error case), it MUST be released
 * using afb_data_unref.
 *
 * When type is NULL, the function returns the current data
 * with a reference count incremented by one.
 *
 * @param data   the original data
 * @param type   the expected type
 * @param result location for storing the result of the conversion
 *
 * @return 0 in case of success or a negative value indication the error.
 */
static inline
int
afb_data_convert(
	afb_data_t data,
	afb_type_t type,
	afb_data_t *result
) {
	return afbBindingV4r1_itfptr->data_convert(data, type, result);
}

/**
 * Gets the type of the data.
 *
 * @param data the data
 *
 * @return the type of the data
 */
static inline
afb_type_t
afb_data_type(
	afb_data_t data
) {
	return afbBindingV4r1_itfptr->data_type(data);
}

/**
 * Gets a mutable pointer to the data and also its size
 * Getting a mutable pointer has the effect of automatically
 * notifying that the data changed (is changing).
 *
 * @param data the data
 * @param pointer if not NULL address where to store the pointer
 * @param size if not NULL address where to store the size
 *
 * @return 0 in case of success or -1 in case of error
 *
 * @see afb_data_notify_changed
 */
static inline
int
afb_data_get_mutable(
	afb_data_t data,
	void **pointer,
	size_t *size
) {
	return afbBindingV4r1_itfptr->data_get_mutable(data, pointer, size);
}

/**
 * Gets a pointer to the data for read only usage.
 * The returned pointer isn't tagged as const
 * for simplifying C casting if required.
 *
 * @param data the data
 * @param pointer if not NULL address where to store the pointer
 * @param size if not NULL address where to store the size
 *
 * @return 0 in case of success or -1 in case of error
 *
 * @return the pointer (can be NULL)
 */
static inline
int
afb_data_get_constant(
	afb_data_t data,
	void **pointer,
	size_t *size
) {
	return afbBindingV4r1_itfptr->data_get_constant(data, pointer, size);
}

/**
 * Gets the size of the data
 *
 * @param data the data
 *
 * @return the size of the data, can be zero
 */
static inline
size_t
afb_data_size(
	afb_data_t data
) {
	size_t sz;
	afb_data_get_constant(data, 0, &sz);
	return sz;
}

/**
 * Gets a read only pointer to the data
 *
 * @param data the data
 *
 * @return the buffer (can be NULL)
 */
static inline
void *
afb_data_ro_pointer(
	afb_data_t data
) {
	void *ptr;
	afb_data_get_constant(data, &ptr, 0);
	return ptr;
}

/**
 * Gets a read/write pointer to the data.
 * Returns NULL if the data is marked as constant.
 *
 * @param data the data
 *
 * @return the buffer (can be NULL)
 *
 * @see afb_data_is_constant
 */
static inline
void *
afb_data_rw_pointer(
	afb_data_t data
) {
	void *ptr;
	afb_data_get_mutable(data, &ptr, 0);
	return ptr;
}

/**
 * Notifies that the data changed and that any of its conversions are no
 * more valid.
 *
 * @param data the data that changed
 */
static inline
void
afb_data_notify_changed(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_notify_changed(data);
}

/**
 * Tests if the data is volatile. Conversions of volatile data are never cached.
 *
 * @param data the data to test
 *
 * @return 1 if the data is volatile or 0 otherwise
 */
static inline
int
afb_data_is_volatile(
	afb_data_t data
) {
	return afbBindingV4r1_itfptr->data_is_volatile(data);
}

/**
 * Makes the data volatile
 *
 * @param data the data to set
 */
static inline
void
afb_data_set_volatile(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_set_volatile(data);
}

/**
 * Makes the data not volatile
 *
 * @param data the data to set
 */
static inline
void
afb_data_set_not_volatile(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_set_not_volatile(data);
}

/**
 * Tests if the data is constant.
 *
 * @param data the data to test
 *
 * @return 1 if the data is constant or 0 otherwise
 */
static inline
int
afb_data_is_constant(
	afb_data_t data
) {
	return afbBindingV4r1_itfptr->data_is_constant(data);
}

/**
 * Makes the data constant
 *
 * @param data the data to set
 */
static inline
void
afb_data_set_constant(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_set_constant(data);
}

/**
 * Makes the data not constant
 *
 * @param data the data to set
 */
static inline
void
afb_data_set_not_constant(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_set_not_constant(data);
}

/**
 * Locks the data for read, blocks the current thread
 * until the data is available for reading.
 *
 * The data MUST be unlocked afterward using 'afb_data_unlock'
 *
 * @param data the data to lock for read
 */
static inline
void
afb_data_lock_read(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_lock_read(data);
}

/**
 * Tries to lock the data for read. Always returns immediately
 * with a status indicating whether the data has been locked
 * for read or whether it wasn't possible to lock it for read.
 *
 * If the lock was successful, the data MUST be unlocked
 * afterward using 'afb_data_unlock'.
 *
 * @param data the data to lock for read
 *
 * @return 0 in case of success or a negative -errno status if not locked
 */
static inline
int
afb_data_try_lock_read(
	afb_data_t data
) {
	return afbBindingV4r1_itfptr->data_try_lock_read(data);
}

/**
 * Locks the data for write, blocks the current thread
 * until the data is available for writing.
 *
 * The data MUST be unlocked afterward using 'afb_data_unlock'
 *
 * @param data the data to lock for write
 */
static inline
void
afb_data_lock_write(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_lock_write(data);
}

/**
 * Tries to lock the data for write. Always returns immediately
 * with a status indicating whether the data has been locked
 * for write or whether it wasn't possible to lock it for write.
 *
 * If the lock was successful, the data MUST be unlocked
 * afterward using 'afb_data_unlock'.
 *
 * @param data the data to lock for write
 *
 * @return 0 in case of success or a negative -errno status if not locked
 */
static inline
int
afb_data_try_lock_write(
	afb_data_t data
) {
	return afbBindingV4r1_itfptr->data_try_lock_write(data);
}

/**
 * Unlocks a locked data. It is an error to unlock a data that
 * the current thread doesn't hold locked.
 *
 * @param data the data to unlock
 */
static inline
void
afb_data_unlock(
	afb_data_t data
) {
	afbBindingV4r1_itfptr->data_unlock(data);
}

/**
 * Updates the value of the given data with the given value
 *
 * @param data the data to be changed, must be mutable
 * @param value the value to set to data, possibly with conversion
 *
 * @return 0 on success or a negative -errno like value
 */
static inline
int
afb_data_update(
	afb_data_t data,
	afb_data_t value
) {
	return afbBindingV4r1_itfptr->data_update(data, value);
}

/**
 * Replaces 'data' with the given 'value', taking care to unreference
 * the assigned data. But, caution, it does not increment the reference
 * count of the assigned value.
 *
 * This function does the following actions inline:
 *
 *     afb_data_unref(*data);
 *     *data = value;
 *
 * @param data address of the data to assign
 * @param value value to assign to the data
 */
static inline
void
afb_data_assign(
	afb_data_t *data,
	afb_data_t value
) {
	afb_data_t oldval = *data;
	*data = value;
	afb_data_unref(oldval);
}

/**
 * Adds one dependency from a data to another. This ensures
 * that pointers of the data @p to_data can be safely referenced
 * by the data @p from_data
 *
 * @param from_data the data that depends on @p to_data
 * @param to_data the data on which @p from_data depends
 *
 * @return 0 in case of success or a negative number
 */
static inline
int
afb_data_dependency_add(
	afb_data_t from_data,
	afb_data_t to_data
) {
	return afbBindingV4r1_itfptr->data_dependency_add(from_data, to_data);
}

/**
 * Removes one dependency from a data to another
 *
 * @param from_data the data that depends on @p to_data
 * @param to_data the data on which @p from_data depends
 *
 * @return 0 in case of success or a negative number
 */
static inline
int
afb_data_dependency_sub(
	afb_data_t from_data,
	afb_data_t to_data
) {
	return afbBindingV4r1_itfptr->data_dependency_sub(from_data, to_data);
}

/**
 * Remove all dependencies of the @p data
 *
 * @param data the data whose dependencies can be cleaned
 */
static inline
void
afb_data_dependency_drop_all(
	afb_data_t data
) {
	return afbBindingV4r1_itfptr->data_dependency_drop_all(data);
}

/*  @} */
/** DATA ARRAY ***********************************************************/
/** @defgroup AFB_DATA_ARRAY
 *  @{ */

/**
 * Increases the count of references of the array 'array'
 * that has 'count' data.
 *
 * @param count the count of data in the array
 * @param array the array of data
 */
static inline
void
afb_data_array_addref(
	unsigned count,
	afb_data_t const *array
) {
	while (count--)
		afb_data_addref(*array++);
}

/**
 * Decreases the count of references of the array 'array'
 * that has 'count' data.
 *
 * Calls this function when the data is no more used.
 * It destroys the data when the reference count falls to zero.
 *
 * @param count the count of data in the array
 * @param array the array of data
 */
static inline
void
afb_data_array_unref(
	unsigned count,
	afb_data_t const *array
) {
	while (count--)
		afb_data_unref(*array++);
}

/**
 * Gets a new instance of items of 'array_data' converted to the
 * corresponding types of 'array_type'
 *
 * If data are returned (no error case), they MUST be released
 * using afb_data_unref.
 *
 * @param count        count of items in the arrays
 * @param array_data   array of original data
 * @param array_type   array of expected types
 * @param array_result array for storing result of conversions
 *
 * @return 0 in case of success or a negative value indication the error.
 */
static inline
int
afb_data_array_convert(
	unsigned count,
	afb_data_t const * array_data,
	afb_type_t const * array_type,
	afb_data_t *array_result
) {
	int rc = 0;
	unsigned index = 0;

	while (rc >= 0 && index < count) {
		rc = afb_data_convert(array_data[index], array_type[index], &array_result[index]);
		if (rc >= 0)
			index++;
		else {
			while (index)
				afb_data_unref(array_result[--index]);
			while (index < count)
				array_result[index++] = 0;
		}
	}
	return rc;
}

/** @} */
/** REQ ***********************************************************/
/** @defgroup AFB_REQ
 *  @{ */

/**
 * Get the logmask of the 'req'.
 *
 * @param req the req whose logmask is to be returned
 *
 * @return logmask of the req.
 */
static inline
int
afb_req_logmask(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_logmask(req);
}

/**
 * Is the log message of 'level (as defined for syslog) required for the
 * request 'req'?
 *
 * @param req the request
 * @param level the level to check as defined for syslog:
 *
 *      EMERGENCY         0        System is unusable
 *      ALERT             1        Action must be taken immediately
 *      CRITICAL          2        Critical conditions
 *      ERROR             3        Error conditions
 *      WARNING           4        Warning conditions
 *      NOTICE            5        Normal but significant condition
 *      INFO              6        Informational
 *      DEBUG             7        Debug-level messages
 *
 * @return 0 if not required or a value not null if required
 *
 * @see syslog
 */
static inline
int
afb_req_wants_log_level(
	afb_req_t req,
	int level
) {
	return AFB_SYSLOG_MASK_WANT(afb_req_logmask(req), level);
}

/**
 * Checks whether the request 'req' is valid or not.
 *
 * @param req the request to check
 *
 * @return 0 if not valid or 1 if valid.
 */
static inline
int
afb_req_is_valid(
	afb_req_t req
) {
	return !!req;
}

/**
 * Retrieves the api that serves the request
 *
 * @param req the request whose serving api is queried
 *
 * @return the api serving the request
 */
static inline
afb_api_t
afb_req_get_api(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_api(req);
}

/**
 * Retrieves the callback data of the verb. This callback data is set
 * when the verb is created.
 *
 * @param req whose verb vcbdata is queried
 *
 * @return the callback data attached to the verb description
 */
static inline
void *
afb_req_get_vcbdata(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_vcbdata(req);
}

/**
 * Retrieve the name of the called api.
 *
 * @param req the request
 *
 * @return the name of the called api
 *
 * @see afb_alias_api
 */
static inline
const char *
afb_req_get_called_api(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_called_api(req);
}

/**
 * Retrieve the name of the called verb
 *
 * @param req the request
 *
 * @return the name of the called verb
 */
static inline
const char *
afb_req_get_called_verb(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_called_verb(req);
}

/**
 * Increments the count of references of 'req'.
 *
 * @param req the request
 *
 * @return returns the request req
 */
static inline
afb_req_t
afb_req_addref(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_addref(req);
}

/**
 * Decrement the count of references of 'req'.
 *
 * @param req the request
 */
static inline
void
afb_req_unref(
	afb_req_t req
) {
	afbBindingV4r1_itfptr->req_unref(req);
}

/**
 * Sends a message with verbosity 'level' to the journal. The message is associated to 'req'
 * and described by 'fmt' and its 'args'.
 *
 * 'file', 'line' and 'func' are indicators of position of the code in source files
 * (see macros __FILE__, __LINE__ and __func__).
 *
 * 'level' is defined by syslog standard:
 *      EMERGENCY         0        System is unusable
 *      ALERT             1        Action must be taken immediately
 *      CRITICAL          2        Critical conditions
 *      ERROR             3        Error conditions
 *      WARNING           4        Warning conditions
 *      NOTICE            5        Normal but significant condition
 *      INFO              6        Informational
 *      DEBUG             7        Debug-level messages
 *
 * @param req the request
 * @param level the level of the message
 * @param file the source filename that emits the message or NULL
 * @param line the line number in the source filename that emits the message
 * @param func the name of the function that emits the message or NULL
 * @param fmt the message format as for printf
 * @param args the arguments to the format 'fmt'
 *
 * @see printf
 * @see afb_req_verbose
 */
static inline
void
afb_req_vverbose(
	afb_req_t req,
	int level, const char *file,
	int line,
	const char * func,
	const char *fmt,
	va_list args
) {
	afbBindingV4r1_itfptr->req_vverbose(req, level, file, line, func, fmt, args);
}

/**
 * Sends a message with verbosity 'level' to the journal. The message is associated to 'req'
 * and described by 'fmt' following parameters.
 *
 * 'file', 'line' and 'func' are indicators of position of the code in source files
 * (see macros __FILE__, __LINE__ and __func__).
 *
 * 'level' is defined by syslog standard:
 *      EMERGENCY         0        System is unusable
 *      ALERT             1        Action must be taken immediately
 *      CRITICAL          2        Critical conditions
 *      ERROR             3        Error conditions
 *      WARNING           4        Warning conditions
 *      NOTICE            5        Normal but significant condition
 *      INFO              6        Informational
 *      DEBUG             7        Debug-level messages
 *
 * @param req the request
 * @param level the level of the message
 * @param file the source filename that emits the message or NULL
 * @param line the line number in the source filename that emits the message
 * @param func the name of the function that emits the message or NULL
 * @param fmt the message format as for printf
 * @param ... the arguments of the format 'fmt'
 *
 * @see printf
 * @see afb_req_vverbose
 */
__attribute__((format(printf, 6, 7)))
static inline
void
afb_req_verbose(
	afb_req_t req,
	int level, const char *file,
	int line,
	const char * func,
	const char *fmt,
	...
) {
	va_list args;
	va_start(args, fmt);
	afb_req_vverbose(req, level, file, line, func, fmt, args);
	va_end(args);
}

/**
 * Manage the pointer stored by the binding for the client session of 'req'.
 *
 * If some value was set as context by a previous call to 'afb_req_context' or
 * 'afb_req_context_set', return that value where 'ptrval' points.
 *
 * Otherwise, call the initialization callback 'initcb' with the given 'closure'
 * to initialize the value. The callback 'initcb' must initialize the 3 data
 * whose pointers are given: value, freecb and freeclo, as for the function
 * 'afb_req_context_set'.
 *
 * It is allowed to pass NULL for 'initcb'. In that case, the value of the
 * context is initialized to 'closure'.
 *
 * This function is atomic: it ensures that 2 threads will not race together.
 *
 * @param req the request
 * @param ptrval if not zero the value of the context is returned where pointed
 * @param initcb the initialization function or NULL
 * @param closure the closure to the creation function
 *
 * @return 0 if context was set, 1 if context has been created, a negative value on error
 */
static inline
int
afb_req_context(
	afb_req_t req,
	void **ptrval,
	int (*initcb)(void *closure, void **value, void (**freecb)(void*), void **freeclo),
	void *closure
) {
	return afbBindingV4r1_itfptr->req_cookie_getinit(req, ptrval, initcb, closure);
}

/**
 * Gets in '*ptrval' the pointer stored by the binding for the session of 'req'.
 * When the binding has not yet recorded a pointer, NULL is returned.
 *
 * @param req the request
 * @param ptrval if not zero the value of the context is returned where pointed
 *
 * @return 0 on success, a negative value on error
 */
static inline
int
afb_req_context_get(
	afb_req_t req,
	void **ptrval
) {
	return afbBindingV4r1_itfptr->req_cookie_get(req, ptrval);
}

/**
 * Stores for the binding the pointer 'value' to the session of 'req'.
 * The function 'freecb' will be called with the given 'freeclo' when the
 * session is closed or if binding stores an other value.
 *
 * @param req the request
 * @param value the context value to store
 * @param freecb the cleaning function for the stored context (can be NULL)
 * @param freeclo the closure for the cleaning function 'freecb' (can be 'context')
 *
 * @return 0 in case of success or a negative error code
 */
static inline
int
afb_req_context_set(
	afb_req_t req,
	void *value,
	void (*freecb)(void*),
	void *freeclo
) {
	return afbBindingV4r1_itfptr->req_cookie_set(req, value, freecb, freeclo);
}

/**
 * Frees the pointer stored by the binding for the session of 'req'
 * and sets it to NULL.
 *
 * @param req the request
 *
 * @return 0 in case of success or a negative error code
 */
static inline
int
afb_req_context_drop(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_cookie_drop(req);
}

/**
 * Closes the session associated with 'req'
 * and delete all associated contexts.
 *
 * @param req the request
 */
static inline
void
afb_req_session_close(
	afb_req_t req
) {
	afbBindingV4r1_itfptr->req_session_close(req);
}

/**
 * Sets the level of assurance of the session of 'req'
 * to 'level'. The effect of this function is subject of
 * security policies.
 *
 * @param req the request
 * @param level of assurance from 0 to 7
 *
 * @return the LOA set or a negative error code
 */
static inline
int
afb_req_session_set_LOA(
	afb_req_t req,
	unsigned level
) {
	return afbBindingV4r1_itfptr->req_session_set_LOA(req, level);
}

/**
 * Gets the current level of assurance of the session of 'req'.
 *
 * @param req the request
 *
 * @return the current LOA, a value of 0 to 7
 */
static inline
unsigned
afb_req_session_get_LOA(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_session_get_LOA(req);
}

/**
 * Establishes for the client link identified by 'req' a subscription
 * to the 'event'.
 *
 * Establishing subscription MUST be called BEFORE replying to the request.
 *
 * @param req the request
 * @param event the event to subscribe
 *
 * @return 0 in case of successful subscription or -1 in case of error.
 */
static inline
int
afb_req_subscribe(
	afb_req_t req,
	afb_event_t event
) {
	return afbBindingV4r1_itfptr->req_subscribe(req, event);
}

/**
 * Revokes the subscription established to the 'event' for the client
 * link identified by 'req'.
 *
 * Revoking subscription MUST be called BEFORE replying to the request.
 *
 * @param req the request
 * @param event the event to revoke
 *
 * @return a negative value is returned in case of error,
 *         1 is returned is the subscription existed,
 *         0 is returned if no subscription to the event existed.
 */
static inline
int
afb_req_unsubscribe(
	afb_req_t req,
	afb_event_t event
) {
	return afbBindingV4r1_itfptr->req_unsubscribe(req, event);
}

/**
 * Check whether the 'permission' is granted or not to the client
 * identified by 'req'.
 *
 * @param req the request
 * @param permission string to check
 * @param callback that receive the result of the check
 * @param closure closure for the callback
 */
static inline
void
afb_req_check_permission(
	afb_req_t req,
	const char *permission,
	afb_check_callback_t callback,
	void *closure
) {
	afbBindingV4r1_itfptr->req_check_permission(req, permission, callback, closure);
}

/**
 * Get information about the client of the
 * request 'req'.
 *
 * Returns an object with client information:
 *  {
 *    "pid": int, "uid": int, "gid": int,
 *    "label": string, "id": string, "user": string,
 *    "uuid": string, "LOA": int
 *  }
 *
 * If some of this information can't be computed, the field of the return
 * object will not be set at all.
 *
 * @param req the request
 *
 * @return a JSON object that must be freed using @ref json_object_put
 */
static inline
struct json_object *
afb_req_get_client_info(
	afb_req_t req
) {
	return afbBindingV4r1_itfptr->req_get_client_info(req);
}

/**
 * Get the parameters of the request
 *
 * @param req      the request
 * @param params   pointer where to store the address to the array of data parameters
 *                 (can be NULL)
 *
 * @return the count of parameters
 */
static inline
unsigned
afb_req_parameters(
	afb_req_t req,
	afb_data_t const **params
) {
	return afbBindingV4r1_itfptr->req_parameters(req, params);
}

/**
 * Convert the parameter of the request of the given index
 * to a given type and return it.
 *
 * The converted result is substituted to the previous parameter.
 * There is no need to unreference the returned data as it becomes
 * part of the request and will be released .
 *
 * Previous value of the parameter is automatically unreferenced.
 * If you want keep it, you have to first reference it using afb_data_addref.
 *
 * @since 4.0.2
 * @since AFB_BINDING_X4R1_ITF_REVISION == 2
 *
 * @param req      the request
 * @param index    index of the parameter to convert
 * @param type     target type of the conversion
 * @param result   where to store the result (can be NULL)
 *
 * @return 0 in case of success, a negative code on error
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 2
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 2")))
#endif
static inline
int
afb_req_param_convert(
	afb_req_t req,
	unsigned index,
	afb_type_t type,
	afb_data_t *result
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 2
	return afbBindingV4r1_itfptr->req_param_convert(req, index, type, result);
#else
	return AFB_ERRNO_NOT_AVAILABLE;
#endif
}

/**
 * Reply to the request
 *
 * NOTE: For convenience, the function calls 'afb_data_array_unref' for items of
 * 'replies'. Thus, in the case where some data of 'replies' should remain
 * available after the function returns, the function 'afb_data_addref'
 * shall be used on such items before the call.
 *
 * @param req      the request
 * @param status   an integer status
 * @param nreplies count of replied data
 * @param replies  array of the replied data if any (can be NULL when nparams is 0)
 */
static inline
void
afb_req_reply(
	afb_req_t req,
	int status,
	unsigned nreplies,
	afb_data_t const *replies
) {
	afbBindingV4r1_itfptr->req_reply(req, status, nreplies, replies);
}

/**
 * Calls the 'verb' of the 'api' with the parameters 'params' and 'verb' in the name of the binding.
 * The result of the call is delivered to the 'callback' function with the 'callback_closure'.
 *
 * NOTE: For convenience, the function calls 'afb_data_array_unref' for items of
 * 'params'. Thus, in the case where some data of 'params' should remain
 * available after the function returns, the function 'afb_data_addref'
 * shall be used on such items before the call.
 *
 * The 'callback' receives 5 arguments:
 *  1. 'closure'  the user defined closure pointer 'closure',
 *  2. 'status'   the replied status
 *  3. 'nreplies' the count of replied data
 *  4. 'replies'  the array of replied data
 *  5. 'req'      the req
 *
 * NOTE: For convenience, the data received by the callback function in the
 * array 'replies' are released automatically after the return of the
 * callback. Thus, in the case where some data of 'replies' should remain
 * available after the end of the callback, the function 'afb_data_addref'
 * shall be used on such items to keep them alive after end of callback.
 *
 * @param req      The request
 * @param apiname  The api name of the method to call
 * @param verbname The verb name of the method to call
 * @param nparams  count of parameter data
 * @param params   array of parameter data (can be NULL when nparams is zero)
 * @param flags    The bit field of flags for the subcall as defined by @ref afb_req_subcall_flags
 * @param callback The to call on completion
 * @param closure  The closure to pass to the callback
 *
 * @see also 'afb_req_subcall_sync'
 */
static inline
void
afb_req_subcall(
	afb_req_t req,
	const char *apiname,
	const char *verbname,
	unsigned nparams,
	afb_data_t const params[],
	int flags,
	afb_subcall_callback_t callback,
	void *closure
) {
	afbBindingV4r1_itfptr->req_subcall(req, apiname, verbname, nparams, params, flags, callback, closure);
}

/**
 * Makes a call to the method of name 'api' / 'verb' with the parameters 'params'.
 * This call is made in the context of the request 'req'.
 * This call is synchronous, it waits until completion of the request.
 * It returns 0 on success or a negative value on error answer.
 *
 * At call, the value pointed by nreplies must be the count of data
 * of the array replies. The values in replies are not used at call and
 * can be anything of any value, the caller does not care or use it.
 *
 * NOTE: For convenience, the function calls 'afb_data_array_unref' for items of
 * 'params'. Thus, in the case where some data of 'params' should remain
 * available after the function returns, the function 'afb_data_addref'
 * shall be used on such items before the call.
 *
 * At return, status receives the reply status, nreplies receives the count
 * of value replied and stored in the array replies.
 *
 * NOTE: The data returned by the call in the array replies MUST be released
 * by the caller using 'afb_data_unref' or 'afb_data_array_unref'.
 *
 * If the array 'replies' is too small to receive all the replied data, the
 * reply is truncated to the count of 'replies' (indicated by 'nreplies'),
 * the remaining data replied are ignored.
 *
 * @param req      The request
 * @param apiname  The api name of the method to call
 * @param verbname The verb name of the method to call
 * @param nparams  count of parameter data
 * @param params   array of parameter data (can be NULL when nparams is zero)
 * @param flags    The bit field of flags for the subcall as defined by @ref afb_req_subcall_flags
 * @param status   the replied status of the call
 * @param nreplies at call, size of params, at return, count of data in replies
 * @param replies  where to store the replied data
 *
 * @return 0 in case of success or -1 in case of error
 */
static inline
int
afb_req_subcall_sync(
	afb_req_t req,
	const char *apiname,
	const char *verbname,
	unsigned nparams,
	afb_data_t const params[],
	int flags,
	int *status,
	unsigned *nreplies,
	afb_data_t replies[]
) {
	return afbBindingV4r1_itfptr->req_subcall_sync(req, apiname, verbname, nparams, params, flags, status, nreplies, replies);
}

/**
 * Get a specialized interface for the request 'req'. The nature of the
 * interface is given by its 'itfid'.
 *
 * @since 4.0.3
 * @since AFB_BINDING_X4R1_ITF_REVISION == 3
 *
 * @param req     The request
 * @param itfid   The id of the interface to return
 * @param result  The returned interface
 *
 * @return 0 in case of success or -1 in case of error
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 3
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 3")))
#endif
static inline
int
afb_req_get_interface_by_id(
	afb_req_t req,
	int itfid,
	void **result
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 3
	return afbBindingV4r1_itfptr->req_interface_by_id(req, itfid, result);
#else
	return AFB_ERRNO_NOT_AVAILABLE;
#endif
}

/**
 * Get a specialized interface for the request 'req'. The nature of the
 * interface is given by its 'name'.
 *
 * @since 4.0.3
 * @since AFB_BINDING_X4R1_ITF_REVISION == 3
 *
 * @param req     The request
 * @param name    The name of the interface to return
 * @param result  The returned interface
 *
 * @return 0 in case of success or -1 in case of error
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 3
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 3")))
#endif
static inline
int
afb_req_get_interface_by_name(
	afb_req_t req,
	const char *name,
	void **result
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 3
	return afbBindingV4r1_itfptr->req_interface_by_name(req, name, result);
#else
	return AFB_ERRNO_NOT_AVAILABLE;
#endif
}

/**
 * Get the user data associated to the request.
 *
 * @since 4.1.0
 * @since AFB_BINDING_X4R1_ITF_REVISION == 4
 *
 * @param req The request
 *
 * @return the current user data
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 4
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 4")))
#endif
static inline
void *
afb_req_get_userdata(
	afb_req_t req
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 4
	return afbBindingV4r1_itfptr->req_get_userdata(req);
#else
	return NULL;
#endif
}

/** set (associate) the user data to the request
 *
 * @since 4.1.0
 * @since AFB_BINDING_X4R1_ITF_REVISION == 4
 *
 * @param req The request
 * @param userdata The userdata to set
 * @param freecb a function to call when the request is about to be freed (can be NULL)
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 4
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 4")))
#endif
static inline
void
afb_req_set_userdata(
	afb_req_t req,
	void *userdata,
	void (*freecb)(void*)
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 4
	afbBindingV4r1_itfptr->req_set_userdata(req, userdata, freecb);
#endif
}

/** @} */

/** EVENT ***********************************************************/
/** @defgroup AFB_EVENT
 *  @{ */

/**
 * Checks whether the 'event' is valid or not.
 *
 * @param event the event to check
 *
 * @return 0 if not valid or 1 if valid.
 */
static inline
int
afb_event_is_valid(
	afb_event_t event
) {
	return !!event;
}

/**
 * Increases the count of references to 'event'
 *
 * @param event the event
 *
 * @return the event
 */
static inline
afb_event_t
afb_event_addref(
	afb_event_t event
) {
	return afbBindingV4r1_itfptr->event_addref(event);
}

/**
 * Decreases the count of references to 'event'.
 * Call this function when the event is no more used.
 * It destroys the event when the reference count falls to zero.
 *
 * @param event the event
 */
static inline
void
afb_event_unref(
	afb_event_t event
) {
	afbBindingV4r1_itfptr->event_unref(event);
}

/**
 * Gets the name associated to 'event'.
 *
 * @param event the event whose name is requested
 *
 * @return the name of the event
 *
 * The returned name can be used until call to 'afb_event_unref'.
 * It shouldn't be freed.
 */
static inline
const char *
afb_event_name(
	afb_event_t event
) {
	return afbBindingV4r1_itfptr->event_name(event);
}

/**
 * Pushes for 'event' the data of the array 'params' to its observers.
 * It is possible to push an event without params.
 *
 * NOTE: For convenience, the function calls 'afb_data_array_unref' for 'params'.
 * Thus, in the case where 'params' should remain available after
 * the function returns, the function 'afb_data_addref' shall be used.
 *
 * @param event    the event to push
 * @param nparams  count of parameter data
 * @param params   array of parameter data (can be NULL when nparams is zero)
 *
 * @Return
 *   *  1 if at least one client listen for the event
 *   *  0 if no more client listen for the event
 *   * -1 in case of error (the event can't be delivered)
 */
static inline
int
afb_event_push(
	afb_event_t event,
	unsigned nparams,
	afb_data_t const params[]
) {
	return afbBindingV4r1_itfptr->event_push(event, nparams, params);
}

/**
 * Broadcast for 'event' the data of the array 'params' to its observers.
 * It is possible to broadcast an event without params.
 *
 * NOTE: For convenience, the function calls 'afb_data_array_unref' for 'params'.
 * Thus, in the case where 'params' should remain available after
 * the function returns, the function 'afb_data_addref' shall be used.
 *
 * @param event    the event to broadcast
 * @param nparams  count of parameter data
 * @param params   array of parameter data (can be NULL when nparams is zero)
 *
 * @return 0 in case of success or -1 in case of error
 */
static inline
int
afb_event_broadcast(
	afb_event_t event,
	unsigned nparams,
	afb_data_t const params[]
) {
	return afbBindingV4r1_itfptr->event_broadcast(event, nparams, params);
}

/** @} */

/** TYPE ***********************************************************/
/** @defgroup AFB_TYPE
 *  @{ */

/**
 * Lookups for an existing type
 *
 * @param type pointer to the type returned if found
 * @param name name of the searched type
 *
 * @return 0 in case of success or a negative error code
 */
static inline
int
afb_type_lookup(
	afb_type_t *type,
	const char *name
) {
	return afbBindingV4r1_itfptr->type_lookup(type, name);
}

/**
 * Registers a type
 *
 * @param type pointer to the returned created type
 * @param name name of the type to be created
 * @param flags flags of the created type: a or combination of
 *                 - Afb_Type_Flags_Shareable:
 *                      Data of that type can be shared through memory
 *                 - Afb_Type_Flags_Streamable:
 *                      Data of that type can be streamed
 *                 - Afb_Type_Flags_Opaque:
 *                      Data of that type can be opacified.
 *
 * @return 0 in case of success or a negative error code
 */
static inline
int
afb_type_register(
	afb_type_t *type,
	const char *name,
	afb_type_flags_t flags
) {
	return afbBindingV4r1_itfptr->type_register(type, name, flags);
}

/**
 * Gets the name of a type
 *
 * @param type the type whose name is queried
 *
 * @return the name of the type
 */
static inline
const char *
afb_type_name(
	afb_type_t type
) {
	return afbBindingV4r1_itfptr->type_name(type);
}

/**
 * Sets the family of the type. An instance of a type naturally converts
 * to an instance of its family.
 *
 * @param type the type whose family is to update
 * @param family the family to set to the type
 *
 * @return 0 on success or a negative -errno like error code
 */
static inline
int
afb_type_set_family(
	afb_type_t type,
	afb_type_t family
) {
	return afbBindingV4r1_itfptr->type_set_family(type, family);
}

/**
 * Adds a conversion routine to a given type
 *
 * @param type the reference type
 * @param to_type the type to convert to
 * @param converter the converter routine
 * @param closure the closure for the converter
 *
 * @return 0 in case of success or a negative error code
 */
static inline
int
afb_type_add_convert_to(
	afb_type_t type,
	afb_type_t to_type,
	afb_type_converter_t converter,
	void *closure
) {
	return afbBindingV4r1_itfptr->type_add_converter(type, to_type, converter, closure);
}

/**
 * Adds a conversion routine from a given type
 *
 * @param type the reference type
 * @param from_type the type to convert from
 * @param converter the converter routine
 * @param closure the closure for the converter
 *
 * @return 0 in case of success or a negative error code
 */
static inline
int
afb_type_add_convert_from(
	afb_type_t type,
	afb_type_t from_type,
	afb_type_converter_t converter,
	void *closure
) {
	return afbBindingV4r1_itfptr->type_add_converter(from_type, type, converter, closure);
}

/**
 * Adds an update routine to a given type
 *
 * @param type the reference type
 * @param to_type the type to update to
 * @param updater the updater routine
 * @param closure the closure for the converter
 *
 * @return 0 in case of success or a negative error code
 */
static inline
int
afb_type_add_update_to(
	afb_type_t type,
	afb_type_t to_type,
	afb_type_updater_t updater,
	void *closure
) {
	return afbBindingV4r1_itfptr->type_add_updater(type, to_type, updater, closure);
}

/**
 * Adds an update routine from a given type
 *
 * @param type the reference type
 * @param from_type the type to update from
 * @param updater the updater routine
 * @param closure the closure for the converter
 *
 * @return 0 in case of success or a negative error code
 */
static inline
int
afb_type_add_update_from(
	afb_type_t type,
	afb_type_t from_type,
	afb_type_updater_t updater,
	void *closure
) {
	return afbBindingV4r1_itfptr->type_add_updater(from_type, type, updater, closure);
}

/** @} */
/** API ***********************************************************/
/** @defgroup AFB_API
 *  @{ */

/**
 * Get the logmask of the 'api'.
 *
 * @param api the api whose logmask is to be returned
 *
 * @return logmask of the api.
 */
static inline
int
afb_api_logmask(
	afb_api_t api
) {
	return afbBindingV4r1_itfptr->api_logmask(api);
}

/**
 * Get the name of the 'api'.
 *
 * @param api the api whose name is to be returned
 *
 * @return the name of the api.
 *
 * The returned value must not be changed nor freed.
 */
static inline
const char *
afb_api_name(
	afb_api_t api
) {
	return afbBindingV4r1_itfptr->api_name(api);
}

/**
 * Get the "userdata" pointer of the 'api'
 *
 * @param api the api whose user's data is to be returned
 *
 * @return the user's data  pointer of the api.
 *
 * @see afb_api_set_userdata
 */
static inline
void *
afb_api_get_userdata(
	afb_api_t api
) {
	return afbBindingV4r1_itfptr->api_get_userdata(api);
}

/**
 * Set the "userdata" pointer of the 'api' to 'value'
 *
 * @param api   the api whose user's data is to be set
 * @param value the data to set
 *
 * @return the previous value
 *
 * @see afb_api_get_userdata
 */
static inline
void *
afb_api_set_userdata(
	afb_api_t api,
	void *value
) {
	return afbBindingV4r1_itfptr->api_set_userdata(api, value);
}

/**
 * Is the log message of 'level (as defined for syslog) required for the api?
 *
 * @param api   the api to check
 * @param level the level to check as defined for syslog:
 *
 *      EMERGENCY         0        System is unusable
 *      ALERT             1        Action must be taken immediately
 *      CRITICAL          2        Critical conditions
 *      ERROR             3        Error conditions
 *      WARNING           4        Warning conditions
 *      NOTICE            5        Normal but significant condition
 *      INFO              6        Informational
 *      DEBUG             7        Debug-level messages
 *
 * @return 0 if not required or a value not null if required
 *
 * @see syslog
 */
static inline
int
afb_api_wants_log_level(
	afb_api_t api,
	int level
) {
	return AFB_SYSLOG_MASK_WANT(afb_api_logmask(api), level);
}

/**
 * Send to the journal with the logging 'level' a message described
 * by 'fmt' applied to the va-list 'args'.
 *
 * 'file', 'line' and 'func' are indicators of code position in source files
 * (see macros __FILE__, __LINE__ and __func__).
 *
 * 'level' is defined by syslog standard:
 *
 *      EMERGENCY         0        System is unusable
 *      ALERT             1        Action must be taken immediately
 *      CRITICAL          2        Critical conditions
 *      ERROR             3        Error conditions
 *      WARNING           4        Warning conditions
 *      NOTICE            5        Normal but significant condition
 *      INFO              6        Informational
 *      DEBUG             7        Debug-level messages
 *
 * @param api the api that collects the logging message
 * @param level the level of the message
 * @param file the source file that logs the messages or NULL
 * @param line the line in the source file that logs the message
 * @param func the name of the function in the source file that logs (or NULL)
 * @param fmt the format of the message as in printf
 * @param args the arguments to the format string of the message as a va_list
 *
 * @see syslog
 * @see printf
 */
static inline
void
afb_api_vverbose(
	afb_api_t api,
	int level,
	const char *file,
	int line,
	const char *func,
	const char *fmt,
	va_list args
) {
	afbBindingV4r1_itfptr->api_vverbose(api, level, file, line, func, fmt, args);
}

/**
 * Send to the journal with the log 'level' a message described
 * by 'fmt' and following parameters.
 *
 * 'file', 'line' and 'func' are indicators of position of the code in source files
 * (see macros __FILE__, __LINE__ and __func__).
 *
 * 'level' is defined by syslog standard:
 *      EMERGENCY         0        System is unusable
 *      ALERT             1        Action must be taken immediately
 *      CRITICAL          2        Critical conditions
 *      ERROR             3        Error conditions
 *      WARNING           4        Warning conditions
 *      NOTICE            5        Normal but significant condition
 *      INFO              6        Informational
 *      DEBUG             7        Debug-level messages
 *
 * @param api the api that collects the logging message
 * @param level the level of the message
 * @param file the source file that logs the messages or NULL
 * @param line the line in the source file that logs the message
 * @param func the name of the function in the source file that logs (or NULL)
 * @param fmt the format of the message as in printf
 * @param ... the arguments to the format string of the message
 *
 * @see syslog
 * @see printf
 */
__attribute__((format(printf, 6, 7)))
static inline
void
afb_api_verbose(
	afb_api_t api,
	int level,
	const char *file,
	int line,
	const char *func,
	const char *fmt,
	...
) {
	va_list args;
	va_start(args, fmt);
	afbBindingV4r1_itfptr->api_vverbose(api, level, file, line, func, fmt, args);
	va_end(args);
}

/**
 * Broadcast widely for event of name the data of the array 'params'.
 * It is possible to broadcast an event without params.
 *
 * NOTE: For convenience, the function calls 'afb_data_array_unref' for 'params'.
 * Thus, in the case where 'params' should remain available after
 * the function returns, the function 'afb_data_addref' shall be used.
 *
 * Calling this function is forbidden during preinit.
 *
 * The event sent as the name API/name where API is the name of the
 * api.
 *
 * @param api      the api that broadcast the event
 * @param name     the event name suffix
 * @param nparams  count of parameter data
 * @param params   array of parameter data (can be NULL when nparams is zero)
 *
 * @return the count of clients that received the event.
 */
static inline
int
afb_api_broadcast_event(
	afb_api_t api,
	const char *name,
	unsigned nparams,
	afb_data_t const params[]
) {
	return afbBindingV4r1_itfptr->api_event_broadcast(api, name, nparams, params);
}

/**
 * Check that it requires the API of 'name'.
 * If 'initialized' is not zero it request the API to be
 * initialized, implying its initialization if needed.
 *
 * Calling this function is only allowed within init.
 *
 * A single request allows to require multiple apis.
 *
 * @param api the api that requires the other api by its name
 * @param name a space separated list of required api names
 * @param initialized if zero, the api is just required to exist. If not zero,
 * the api is required to exist and to be initialized at return of the call
 * (initializing it if needed and possible as a side effect of the call).
 *
 * @return 0 in case of success or -1 in case of error with errno set appropriately.
 */
static inline
int
afb_api_require_api(
	afb_api_t api,
	const char *name,
	int initialized
) {
	return afbBindingV4r1_itfptr->api_require_api(api, name, initialized);
}

/**
 * Creates an event of 'name'.
 *
 * Calling this function is forbidden during preinit.
 *
 * The event created as the name API/name where API is the name of the
 * api.
 *
 * @param api the api that creates the event
 * @param name the event name suffix
 * @param event pointer for storing created event
 *
 * @return 0 in case of success or negative value on error.
 *         On error no event is created.
 *
 * @see afb_event_is_valid
 */
static inline
int
afb_api_new_event(
	afb_api_t api,
	const char *name,
	afb_event_t *event
) {
	return afbBindingV4r1_itfptr->api_new_event(api, name, event);
}

/**
 * Add one verb to the dynamic set of the api
 *
 * @param api the api to change
 * @param verb name of the verb
 * @param info brief description of the verb, can be NULL
 * @param callback callback function implementing the verb
 * @param vcbdata data for the verb callback, available through req
 * @param auth required authorization, can be NULL
 * @param session authorization and session requirements of the verb
 * @param glob is the verb glob name
 *
 * @return 0 in case of success or -1 on failure with errno set
 *
 * @see afb_verb_v3
 * @see afb_api_del_verb
 * @see afb_api_set_verbs_v3
 * @see fnmatch for matching names using glob
 */
static inline
int
afb_api_add_verb(
	afb_api_t api,
	const char *verb,
	const char *info,
	afb_req_callback_t callback,
	void *vcbdata,
	const struct afb_auth *auth,
	uint32_t session,
	int glob
) {
	return afbBindingV4r1_itfptr->api_add_verb(api, verb, info, callback, vcbdata, auth, session, glob);
}

/**
 * Delete one verb from the dynamic set of the api
 *
 * @param api the api to change
 * @param verb name of the verb to delete
 * @param vcbdata if not NULL will receive the vcbdata of the deleted verb
 *
 * @return 0 in case of success or -1 on failure with errno set
 *
 * @see afb_api_add_verb
 */
static inline
int
afb_api_del_verb(
	afb_api_t api,
	const char *verb,
	void **vcbdata
) {
	return afbBindingV4r1_itfptr->api_del_verb(api, verb, vcbdata);
}

/**
 * Seal the api. After a call to this function the api can not be modified
 * anymore.
 *
 * @param api the api to be sealed
 */
static inline
void
afb_api_seal(
	afb_api_t api
) {
	afbBindingV4r1_itfptr->api_seal(api);
}

/**
 * Set the verbs of the 'api' using description of verbs of the api v2
 *
 * @param api the api that will get the verbs
 * @param verbs the array of verbs to add terminated with an item with name=NULL
 *
 * @return 0 in case of success or -1 on failure with errno set
 *
 * @see afb_verb_v4
 * @see afb_api_add_verb
 * @see afb_api_del_verb
 */
static inline
int
afb_api_set_verbs(
	afb_api_t api,
	const struct afb_verb_v4 *verbs
) {
	return afbBindingV4r1_itfptr->api_set_verbs(api, verbs);
}

/**
 * Add a specific event handler for the api
 *
 * The handler callback is called when an event matching the given pattern
 * is received (it is received if broadcasted or after subscription through
 * a call or a subcall).
 *
 * The handler callback receives 5 arguments:
 *
 *  - the closure given here
 *  - the event full name
 *  - the count of parameter data of the event
 *  - the array of parameter data of the event
 *  - the api that subscribed the event
 *
 * @param api the api that creates the handler
 * @param pattern the global pattern of the event to handle
 * @param callback the handler callback function
 * @param closure the closure of the handler
 *
 * @return 0 in case of success or -1 on failure with errno set
 *
 * @see afb_api_on_event
 * @see afb_api_event_handler_del
 */
static inline
int
afb_api_event_handler_add(
	afb_api_t api,
	const char *pattern,
	afb_event_handler_t callback,
	void *closure
) {
	return afbBindingV4r1_itfptr->api_event_handler_add(api, pattern, callback, closure);
}

/**
 * Delete a specific event handler for the api
 *
 * @param api the api that the handler belongs to
 * @param pattern the global pattern of the handler to remove
 * @param closure if not NULL it will receive the closure set to the handler
 *
 * @return 0 in case of success or -1 on failure with errno set
 *
 * @see afb_api_on_event
 * @see afb_api_event_handler_add
 */
static inline
int
afb_api_event_handler_del(
	afb_api_t api,
	const char *pattern,
	void **closure
) {
	return afbBindingV4r1_itfptr->api_event_handler_del(api, pattern, closure);
}

/**
 * Calls the 'verb' of the 'api' with the arguments 'args' and 'verb' in the name of the binding.
 * The result of the call is delivered to the 'callback' function with the 'callback_closure'.
 *
 * NOTE: For convenience, the function calls 'afb_data_array_unref' for items of
 * 'params'. Thus, in the case where some data of 'params' should remain
 * available after the function returns, the function 'afb_data_addref'
 * shall be used on such items before the call.
 *
 * The 'callback' receives 5 arguments:
 *  1. 'closure'  the user defined closure pointer 'closure',
 *  2. 'status'   the replied status
 *  3. 'nreplies' the count of replied data
 *  4. 'replies'  the array of replied data
 *  5. 'api'      the api
 *
 * NOTE: For convenience, the data received by the callback function in the
 * array 'replies' are released automatically after the return of the
 * callback. Thus, in the case where some data of 'replies' should remain
 * available after the end of the callback, the function 'afb_data_addref'
 * shall be used on such items to keep them alive after end of callback.
 *
 * @param api      The api that makes the call
 * @param apiname  The api name of the method to call
 * @param verbname The verb name of the method to call
 * @param nparams  count of parameter data
 * @param params   array of parameter data (can be NULL when nparams is zero)
 * @param callback The to call on completion
 * @param closure  The closure to pass to the callback
 *
 * @see afb_req_subcall
 * @see afb_req_subcall_sync
 * @see afb_api_call_sync
 */
static inline
void
afb_api_call(
	afb_api_t api,
	const char *apiname,
	const char *verbname,
	unsigned nparams,
	afb_data_t const params[],
	afb_call_callback_t callback,
	void *closure
) {
	afbBindingV4r1_itfptr->api_call(api, apiname, verbname, nparams, params, callback, closure);
}

/**
 * Calls the 'verb' of the 'api' with the arguments 'args' and 'verb' in the name of the binding.
 * 'result' will receive the response.
 *
 * At call, the value pointed by nreplies must be the count of data
 * of the array replies. The values in replies are not used at call and
 * can be anything of any value, the caller does not care or use it.
 *
 * NOTE: For convenience, the function calls 'afb_data_array_unref' for items of
 * 'params'. Thus, in the case where some data of 'params' should remain
 * available after the function returns, the function 'afb_data_addref'
 * shall be used on such items before the call.
 *
 * At return, status receives the reply status, nreplies receives the count
 * of value replied and stored in the array replies.
 *
 * NOTE: The data returned by the call in replies MUST be released by the caller
 * using 'afb_data_unref'.
 *
 * If the array 'replies' is too small to receive all the replied data, the
 * reply is truncated to the count of 'replies' (indicated by 'nreplies'),
 * the remaining data replied are ignored.
 *
 * @param api      The api that makes the call
 * @param apiname  The api name of the method to call
 * @param verbname The verb name of the method to call
 * @param nparams  count of parameter data
 * @param params   array of parameter data (can be NULL when nparams is zero)
 * @param status   the replied status of the call
 * @param nreplies at call, size of params, at return, count of data in replies
 * @param replies  where to store the replied data
 *
 * @returns 0 in case of success or a negative value in case of error.
 *
 * @see afb_req_subcall
 * @see afb_req_subcall_sync
 * @see afb_api_call
 */
static inline
int
afb_api_call_sync(
	afb_api_t api,
	const char *apiname,
	const char *verbname,
	unsigned nparams,
	afb_data_t const params[],
	int *status,
	unsigned *nreplies,
	afb_data_t replies[]
) {
	return afbBindingV4r1_itfptr->api_call_sync(api,
			apiname, verbname, nparams, params,
			status, nreplies, replies);
}

/**
 * Tells that the api provides a class of features. Classes are intended to
 * allow ordering of initializations: apis that provides a given class are
 * initialized before apis requiring it.
 *
 * This function is only valid during the pre-initialization stage.
 *
 * @param api  the api that provides the classes
 * @param name a space separated list of the names of the provided classes
 *
 * @returns 0 in case of success or a negative value in case of error.
 *
 * @see afb_api_require_class
 */
static inline
int
afb_api_provide_class(
	afb_api_t api,
	const char *name
) {
	return afbBindingV4r1_itfptr->api_class_provide(api, name);
}

/**
 * Tells that the api requires a set of class features. Classes are intended to
 * allow ordering of initializations: apis that provides a given class are
 * initialized before apis requiring it.
 *
 * This function is only valid during the pre-initialization stage.
 *
 * @param api  the api that requires the classes
 * @param name a space separated list of the names of the required classes
 *
 * @returns 0 in case of success or a negative value in case of error.
 *
 * @see afb_api_provide_class
 */
static inline
int
afb_api_require_class(
	afb_api_t api,
	const char *name
) {
	return afbBindingV4r1_itfptr->api_class_require(api, name);
}

/**
 * Delete the given api.
 *
 * It is of the responsibility of the caller to don't used the deleted api
 * anymore after this function returned.
 *
 * @param api the api to delete
 *
 * @returns 0 in case of success or a negative value in case of error.
 *
 * @see afb_create_api
 */
static inline
int
afb_api_delete(
	afb_api_t api
) {
	return afbBindingV4r1_itfptr->api_delete(api);
}

/**
 * Settings of the api.
 *
 * Get the settings of the API. The settings are recorded
 * as a JSON object. The returned object should not be modified.
 * It MUST NOT be released using json_object_put.
 *
 * @param api the api whose settings are required
 *
 * @returns The setting object.
 */
static inline
struct json_object *
afb_api_settings(
	afb_api_t api
) {
	return afbBindingV4r1_itfptr->api_settings(api);
}

/**
 * Unshare the session
 *
 * By default, every API of a same binder are sharing the
 * same session. This policy can be wrong when API of a same
 * binder must be seen as independent of their binder. Calling
 * this verb ensure that the given API run on its own session.
 *
 * @since 4.1.4
 * @since AFB_BINDING_X4R1_ITF_REVISION == 6
 *
 * @param api the api that un-shares session
 *
 * @returns 0 in case of success or a negative value in case of error.
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 6
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 6")))
#endif
static inline
int
afb_api_unshare_session(
	afb_api_t api
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 6
	return afbBindingV4r1_itfptr->api_unshare_session(api);
#else
	return AFB_ERRNO_NOT_AVAILABLE;
#endif
}

/**
 * Set the specification returned by info verb.
 *
 * The given specification string if not NULL is not copied and not freeed.
 *
 * @since 4.3.0
 * @since AFB_BINDING_X4R1_ITF_REVISION == 9
 *
 * @param api            the api to be set
 * @param specification  the specification or NULL to unset
 *
 * @returns 0 in case of success or a negative value in case of error.
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 9
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 9")))
#endif
static inline
int
afb_api_set_specification(
	afb_api_t api,
	const char *specification
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 9
	return afbBindingV4r1_itfptr->api_set_specification(api, specification);
#else
	return AFB_ERRNO_NOT_AVAILABLE;
#endif
}

/** MISC ***********************************************************/
/** @defgroup AFB_MISC
 *  @{ */

/**
 * Creates a new api of name 'apiname' briefly described by 'info' (that can
 * be NULL).
 *
 * When the pre-initialization function is given, it is a function that
 * receives 2 parameters:
 *
 *  - the closure as given in the call
 *  - the created api that can be initialized
 *
 * This pre-initialization function must return a negative value to abort
 * the creation of the api. Otherwise, it returns a non-negative value to
 * continue.
 *
 * @param api the api that creates the other one
 * @param apiname the name of the new api
 * @param info the brief description of the new api (can be NULL)
 * @param noconcurrency zero or not zero whether the new api is reentrant or not
 * @param mainctl the main api callback (if any, can be NULL)
 * @param userdata the initial value of userdata
 *
 * @return the created api in case of success or NULL on error
 *
 * @see afb_api_delete_api
 */
static inline
int
afb_create_api(
	afb_api_t *newapi,
	const char *apiname,
	const char *info,
	int noconcurrency,
	afb_api_callback_t mainctl,
	void *userdata
) {
#if !defined(AFB_BINDING_NO_ROOT)
	return afbBindingV4r1_itfptr->create_api(afbBindingV4root, newapi, apiname, info, noconcurrency, mainctl, userdata);
#else
	return AFB_ERRNO_NOT_AVAILABLE;
#endif
}

/**
 * Queue the job defined by 'callback' and 'argument' for being executed asynchronously
 * in this thread (later) or in an other thread.
 *
 * If 'delay' is not 0, it represent the minimal delay in milliseconds before the start
 * of the job.
 *
 * If 'timeout' is not 0, it represent the maximum execution time for the job in seconds.
 * At first, the job is called with 0 as signum and the given argument.
 *
 * If 'group' is not NULL, the jobs queued with a same value (as the pointer value 'group')
 * are executed in sequence in the order of there submission.
 *
 * The job is executed with the monitoring of its time and some signals like SIGSEGV and
 * SIGFPE. When a such signal is caught, the job is terminated and re-executed but with
 * signum being the signal number (SIGALRM when timeout expired).
 *
 * When executed, the callback function receives 2 arguments:
 *
 *  - int signum: the signal catched if any or zero at the beginning
 *  - void *arg: the parameter 'argument'
 *
 * A typical implementation of the job callback is:
 *
 * ```c
 * void my_job_cb(int signum, void *arg)
 * {
 *	struct myarg_t *myarg = arg;
 *	if (signum)
 *		AFB_API_ERROR(myarg->api, "job interrupted with signal %s", strsignal(signum));
 *	else
 *		really_do_my_job(myarg);
 * }
 * ```
 *
 * @param delayms the minimal delay (in milliseconds) before starting the job
 * @param timeout the timeout (in seconds) of execution of the job
 * @param callback the job as a callback function
 * @param argument the argument to pass to the queued job
 * @param group the group of the job, NULL if no group
 *
 * @return on success, returns the id of the job, a positive number
 *         but if it fails, returns a negative value in case of error.
 *
 * @see afb_job_abort
 */
static inline
int
afb_job_post(
	long delayms,
	int timeout,
	void (*callback)(int signum, void *arg),
	void *argument,
	void *group
) {
#if !defined(AFB_BINDING_NO_ROOT)
	return afbBindingV4r1_itfptr->job_post(afbBindingV4root, delayms, timeout, callback, argument, group);
#else
	return afbBindingV4r1_itfptr->job_post(NULL, delayms, timeout, callback, argument, group);
#endif
}

/**
 * Aborts the job of given id. The job must be posted using 'afb_job_post'
 * that returned its id.
 * Two cases are possible:
 *   - the job has not started: it is cancelled and is called immediately
 *                              with signal = SIGABRT
 *   - the job has started (and was maybe finish): the action has no effect
 *
 * @since 4.1.2
 * @since AFB_BINDING_X4R1_ITF_REVISION == 5
 *
 * @param jobid the id of the job has returned by 'afb_job_post'
 * @return 0 on success or a negative error code
 *
 * @see afb_job_post
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 5
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 5")))
#endif
static inline
int
afb_job_abort(
	int jobid
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 5
#if !defined(AFB_BINDING_NO_ROOT)
	return afbBindingV4r1_itfptr->job_abort(afbBindingV4root, jobid);
#else
	return afbBindingV4r1_itfptr->job_abort(NULL, jobid);
#endif
#else
	return AFB_ERRNO_NOT_AVAILABLE;
#endif
}

/**
 * Create an aliased name 'as_name' for the api 'name'.
 * Calling this function is only allowed within preinit.
 *
 * @param name the api to alias
 * @param as_name the aliased name
 *
 * @return 0 in case of success or -1 in case of error with errno set appropriately.
 */
static inline
int
afb_alias_api(
	const char *name,
	const char *as_name
) {
#if !defined(AFB_BINDING_NO_ROOT)
	return afbBindingV4r1_itfptr->alias_api(afbBindingV4root, name, as_name);
#else
	return AFB_ERRNO_NOT_AVAILABLE;
#endif
}

/**
 * Setup the given shared object.
 *
 * This function allows bindings to load shared object that use the binder
 * functions.
 *
 * @param api the api that requires to setup the shared object can be null
 * @param handle the handle of the shared object (as returned by dlopen)
 *
 * @return 0 in case of success or -1 in case of error with errno set appropriately.
 */
static inline
int
afb_setup_shared_object(
	afb_api_t api,
	void *handle
) {
	return afbBindingV4r1_itfptr->setup_shared_object(api, handle);
}

/** @} */
/** PREDEFINED TYPE ***********************************************************/
/** @defgroup AFB_PREDEFINED_TYPE
 *  @{ */

/**
 * The opaque type is anything represented by its address
 */
#define AFB_PREDEFINED_TYPE_OPAQUE  (afbBindingV4r1_itfptr->type_opaque)

/**
 * Type of zero terminated string. The length includes the tailing zero.
 * A length of zero is compatible with a value NULL.
 */
#define AFB_PREDEFINED_TYPE_STRINGZ (afbBindingV4r1_itfptr->type_stringz)

/**
 * Type of json string terminated by a zero
 */
#define AFB_PREDEFINED_TYPE_JSON    (afbBindingV4r1_itfptr->type_json)

/**
 * Type of json object as handled by libjson-c
 */
#define AFB_PREDEFINED_TYPE_JSON_C  (afbBindingV4r1_itfptr->type_json_c)

/**
 * Type of arrays of bytes
 *
 * @since 4.0.2
 * @since AFB_BINDING_X4R1_ITF_REVISION == 2
 */
#if AFB_BINDING_X4R1_ITF_REVISION >= 2
#define AFB_PREDEFINED_TYPE_BYTEARRAY (afbBindingV4r1_itfptr->type_bytearray)
#else
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 2")))
static inline
afb_type_t _AFB_PREDEFINED_TYPE_BYTEARRAY_() { return NULL; }
#define AFB_PREDEFINED_TYPE_BYTEARRAY _AFB_PREDEFINED_TYPE_BYTEARRAY_()
#endif

/**
 * Type of boolean values
 */
#define AFB_PREDEFINED_TYPE_BOOL    (afbBindingV4r1_itfptr->type_bool)

/**
 * Type of signed 32 bit integers
 */
#define AFB_PREDEFINED_TYPE_I32     (afbBindingV4r1_itfptr->type_i32)

/**
 * Type of unsigned 32 bit integers
 */
#define AFB_PREDEFINED_TYPE_U32     (afbBindingV4r1_itfptr->type_u32)

/**
 * Type of signed 64 bit integers
 */
#define AFB_PREDEFINED_TYPE_I64     (afbBindingV4r1_itfptr->type_i64)

/**
 * Type of unsigned 64 bit integers
 */
#define AFB_PREDEFINED_TYPE_U64     (afbBindingV4r1_itfptr->type_u64)

/**
 * Type of doubles
 */
#define AFB_PREDEFINED_TYPE_DOUBLE  (afbBindingV4r1_itfptr->type_double)

/**
 * Type of UUID
 *
 * @since 4.1.12
 * @since AFB_BINDING_X4R1_ITF_REVISION == 8
 */
#if AFB_BINDING_X4R1_ITF_REVISION >= 8
#define AFB_PREDEFINED_TYPE_UUID  (afbBindingV4r1_itfptr->type_UUID)
#else
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 8")))
static inline
afb_type_t _AFB_PREDEFINED_TYPE_UUID_() { return NULL; }
#define AFB_PREDEFINED_TYPE_UUID _AFB_PREDEFINED_TYPE_UUID_()
#endif

/** @} */
/** FD's EVENT HANDLING ***********************************************************/
/** @defgroup AFB_EVFD
 *  @{ */

/**
 * Creates a callback for asynchronously handling the events associated with
 * the file descriptor 'fd'.
 *
 * @param efd pointer to receive the created evfd result
 * @param fd  the file descriptor to be handled
 * @param events the events for triggering callbacks (see epoll_ctl)
 * @param handler the callback handler
 * @param closure the closure for the handler
 * @param autounref boolean, if not null the evfd if automatically unreferenced at close
 * @param autoclose boolean, if not null fd if automatically closed when unreferenced
 *
 * @return 0 in case of success or a negative -errno like value
 */
static inline
int
afb_evfd_create(
	afb_evfd_t *efd,
	int fd,
	uint32_t events,
	afb_evfd_handler_t handler,
	void *closure,
	int autounref,
	int autoclose
) {
	return afbBindingV4r1_itfptr->evfd_create(
			efd, fd, events, handler, closure, autounref, autoclose);
}

/**
 * Add one reference to the evfd object 'efd'
 *
 * @param efd the object to reference
 *
 * @return the referenced object
 */
static inline
afb_evfd_t
afb_evfd_addref(
	afb_evfd_t efd
) {
	return afbBindingV4r1_itfptr->evfd_addref(efd);
}

/**
 * Remove one reference to the evfd object 'efd' and
 * destroys the object if not referenced anymore
 *
 * @param efd the object to unreference
 */
static inline
void
afb_evfd_unref(
	afb_evfd_t efd
) {
	return afbBindingV4r1_itfptr->evfd_unref(efd);
}

/**
 * Retrieve the file descriptor of the evfd object 'efd'
 *
 * @param efd the object to query
 *
 * @return the file descriptor of the object
 */
static inline
int
afb_evfd_get_fd(
	afb_evfd_t efd
) {
	return afbBindingV4r1_itfptr->evfd_get_fd(efd);
}

/**
 * Retrieve the event flags for the evfd object 'efd'
 *
 * @param efd the object to query
 *
 * @return the event flags of the object
 */
static inline
uint32_t
afb_evfd_get_events(
	afb_evfd_t efd
) {
	return afbBindingV4r1_itfptr->evfd_get_events(efd);
}

/**
 * Set the event flags for the evfd object 'efd'
 *
 * @param efd    the object to query
 * @param events the events flags (see epoll_ctl)
 */
static inline
void
afb_evfd_set_events(
	afb_evfd_t efd,
	uint32_t events
) {
	return afbBindingV4r1_itfptr->evfd_set_events(efd, events);
}

/** @} */
/** TIMER HANDLING ***********************************************************/
/** @defgroup AFB_TIMER
 *  @{ */

/**
 * Creates a timer handler object
 *
 * @param timer pointer to receive the created timer result
 * @param absolute boolean indicating if the start is given in absolute (relative to epoch)
 * @param start_sec start time in seconds
 * @param start_ms millisecond part of the start time
 * @param count count of time the handler must be called (zero for endlessly)
 * @param period_ms the period in milliseconds between to calls to the handler
 * @param accuracy_ms the expected accuracy in the period
 * @param handler the handler callback
 * @param closure closure pointer for the handler
 * @param autounref boolean if not null the timer is automatically unreferenced when finished
 *
 * @return 0 in case of success or a negative -errno like value
 */
static inline
int
afb_timer_create(
	afb_timer_t *timer,
	int absolute,
	time_t start_sec,
	unsigned start_ms,
	unsigned count,
	unsigned period_ms,
	unsigned accuracy_ms,
	afb_timer_handler_t handler,
	void *closure,
	int autounref
) {
	return afbBindingV4r1_itfptr->timer_create(
		timer, absolute, start_sec, start_ms,
		count, period_ms, accuracy_ms,
		handler, closure, autounref);
}

/**
 * Adds one reference to the 'timer' object
 *
 * @param timer the timer object to reference
 *
 * @return the referenced timer object
 */
static inline
afb_timer_t
afb_timer_addref(
	afb_timer_t timer
) {
	return afbBindingV4r1_itfptr->timer_addref(timer);
}

/**
 * Removes one reference to the 'timer' object and
 * destroys the object if not more referenced
 *
 * @param timer the timer object to unreference
 */
static inline
void
afb_timer_unref(
	afb_timer_t timer
) {
	return afbBindingV4r1_itfptr->timer_unref(timer);
}

/**
 * Modifies the period of a periodic timer.
 * The method can be used within the timer handler.
 * The new period is taken into account immediately.
 * So after return, the timer triggers after the given period.
 *
 * @since 4.1.8
 * @since AFB_BINDING_X4R1_ITF_REVISION == 7
 *
 * @param timer the timer object whose period is to modify
 * @param period_ms the new required period for the timer
 */
#if AFB_BINDING_X4R1_ITF_REVISION < 7
__attribute__((error("Requires AFB_BINDING_X4R1_ITF_REVISION >= 7")))
#endif
static inline
void
afb_timer_modify_period(
	afb_timer_t timer,
	unsigned period_ms
) {
#if AFB_BINDING_X4R1_ITF_REVISION >= 7
	return afbBindingV4r1_itfptr->timer_modify_period(timer, period_ms);
#endif
}

/** @} */
/******************************************************************************/

#endif
