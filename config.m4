PHP_ARG_ENABLE([sheenbidi],
  [whether to enable sheenbidi support],
  [AS_HELP_STRING([--enable-sheenbidi], [Enable the SheenBidi bindings])],
  [no])

PHP_ARG_ENABLE([sheenbidi-probes],
  [whether to build the sheenbidi probe switch],
  [AS_HELP_STRING([--enable-sheenbidi-probes],
    [Build the PHPSB_PROBE_OFF switch that tests/Probes drives: env PHPSB_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_SHEENBIDI" != "no"; then
  if test "$PHP_SHEENBIDI_PROBES" != "no"; then
    AC_DEFINE([PHPSB_PROBES], [1], [Kept refusal sites can be turned off through env PHPSB_PROBE_OFF])
  fi

  dnl SheenBidi 3.0.0 is the floor.
  PKG_CHECK_MODULES([SHEENBIDI], [sheenbidi >= 3.0.0])
  PHP_EVAL_INCLINE([$SHEENBIDI_CFLAGS])
  PHP_EVAL_LIBLINE([$SHEENBIDI_LIBS], [SHEENBIDI_SHARED_LIBADD])
  PHP_SUBST([SHEENBIDI_SHARED_LIBADD])

  PHP_NEW_EXTENSION([sheenbidi],
    [src/sheenbidi.c src/runtime.c src/SBCodepoint.c src/SBAlgorithm.c src/SBLocator.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -Wall -Wextra])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
