// -*- mode: c++; -*-
/*!
 *  \file  tdfglobal.h
 *
 *  This file defines any global variables needed by the TdfIO Library
 */
/*--------------------------------------------------------------------
  Copyright (C)  2008  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_GLOBAL_H
#define TAI_TDF_GLOBAL_H

#if defined( WIN32 ) || defined( _WIN32 ) || defined( __WIN32__ ) || defined( __NT__ )
#  define TAI_OS_WIN32
#endif

#if defined( TAI_OS_WIN32 )
#  if defined( TAI_DLL )
/*
 * The user is using the TDFIO library as a dynamic library
 */
#    if defined( COMPILING_DLL )  // TAI-Defined
                                  /*
                                   * The TDFIO library is being compiled from source code. Any public
                                   * functions will be defined as exported.
                                   */
#      define TAI_EXPORT __declspec( dllexport )
#    else
/*
 * The TDFIO library is not being compiled but is being linked into an
 * application. Any public functions will be defined as imported.
 */
#      define TAI_EXPORT __declspec( dllimport )
#    endif
#  else
/*
 * The user is using the TDFIO library as a static library
 */
#    define TAI_EXPORT
#  endif
#else
/*
 * Ensure that the symbols are visible in the TDFIO shared library on linux.
 */
#  define TAI_EXPORT __attribute__( ( __visibility__( "default" ) ) )
#endif

// Used to skip construction of base classes.
struct TAI_INTERNAL_SKIP
{};

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/

inline int TaiBoolToInt( bool value )
{
  return ( value ? 1 : 0 );
}
inline bool TaiIntToBool( int value )
{
  return ( value ? true : false );
}

/*--------------------------------------------------------------------
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/
#endif
