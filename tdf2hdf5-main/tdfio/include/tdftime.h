/** @addtogroup timeutilitygroup Time Functions
 *
 *  Time functions are available for converting between the
 *  standard C time struct to the time stamps that are used in
 *  a Tdf file.
 *
 *  @{
 */

/*!
 *  \file  tdftime.h
 *  \brief Time conversion function prototypes
 *
 *  This file contains the definition of the functions available
 *  for converting between the standard C time struct to the time
 *  stamps that are used in the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TIME_H
#  define TAI_TDF_TIME_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

#  if defined( TAI_OS_WIN32 )
#    include <ctime>
#  else
#    include <sys/time.h>
#  endif

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
extern "C"
{
  /*----------------------------------------------------------------------
   *  TimeStampToTimeStruct
   */
  /*!
   * \brief  Fills a standard time container with the time retrieved from
   *         the Tdf file
   *
   *    This function takes a time that has been retrieved from the Tdf file,
   *    measured as the number of seconds from 12:00:00 noon Dec 31, 1899,
   *    and fills a standard time container, so that the time can be easily
   *    seen and manipulated.
   *
   * \param timeStamp  Time from Tdf file to convert.
   *
   * \if CppDoc
   *   \param timeStruct      Return value.  Standard C time struct that will
   *                          be filled.  Note that the standard C time struct
   *                          does not support years prior to 1900.
   *
   *   \param partialSeconds  Return value.  The standard C time struct will
   *                          only handle integer seconds.  The Tdf Library
   *                          does not have this restriction, so this value
   *                          holds the extra data that may be present.
   *
   *   \return  Returns TDF::Success upon successful completion.
   *            Other return values indicate a failure occurred.
   *
   * \elseif PyDoc
   *   \return Returns datetime object containing the converted date and time
   *
   *   \throw Exception Exception raised on failure.
   *
   * \endif
   * \sa  TimeStructToTimeStamp()
   */
  TAI_EXPORT TDF::TdfStatus TimeStampToTimeStruct( double timeStamp,
                                                   struct tm* timeStruct,
                                                   double* partialSeconds );

  /*----------------------------------------------------------------------
   *  TimeStructToTimeStamp
   */
  /*!
   * \brief  Creates a time as used in the Tdf file for natural environments
   *         from a standard time container
   *
   *  This function creates a time stamp that is used in the Tdf file for
   *  measuring natural environment time by reading the values from a standard
   *  time container.  The time used in the Tdf file is defined as the number
   *  of seconds from 12:00:00 noon Dec 31, 1899.
   *
   * \if CppDoc
   *   \param timeStruct      Standard C time struct containing the desired time.
   *                          Note that the standard C time struct does not support
   *                          years prior to 1900.
   *   \param partialSeconds  The standard C time struct will only handle
   *                          integer seconds.  The Tdf Library does not have
   *                          this restriction.  This fractional seconds parameter
   *                          is added to the time stamp that is returned from
   *                          this function.
   * \elseif PyDoc
   *   \param timeStruct      Python datetime object to convert to a time stamp.
   * \endif
   *
   * \return  Returns the time stamp value needed in the Tdf file.
   *
   * \sa  TimeStampToTimeStruct()
   */
  TAI_EXPORT double TimeStructToTimeStamp( struct tm* timeStruct, double partialSeconds );
}

#endif     /* end #ifndef TAI_TDF_TIME_H */
/** @} */  // end of timeutilitygroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/
