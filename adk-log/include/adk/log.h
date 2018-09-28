/*
Copyright (c) 2018, The Linux Foundation. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:
    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
    * Redistributions in binary form must reproduce the above
      copyright notice, this list of conditions and the following
      disclaimer in the documentation and/or other materials provided
      with the distribution.
    * Neither the name of The Linux Foundation nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#ifndef INCLUDE_ADK_LOG_H_
#define INCLUDE_ADK_LOG_H_

/** @file
 * @addtogroup core_logging Core Logging Library
 * @{
 * @brief ADK Logging library
 *
 * This library provides a normalised front-end to a number of different logging
 * backends. To use, define a backend, include the header file, then call the
 * logging functions.
 *
 * Logging is enabled by default if the header file is included. Define
 * ADK_LOG_DISABLE to disable logging.
 *
 * Select a backend by assigning a backend to @ref ADK_LOG_BACKEND 
 * Some backends provide filename, function name, and line number information.
 * This can be disabled by defining ADK_LOG_SUPPRESS_LOCATION
 *
 * Available backends are:
 *
 * @ref ADK_LOG_BACKEND_STDOUT - Enables the stdout backend via fprintf(stdout, )
 *
 * @ref ADK_LOG_BACKEND_STDERR - Enables the stderr backend via fprintf(stderr, )
 * @note this backend will be selected by default if nothing else is set
 *
 * @ref ADK_LOG_BACKEND_SYSLOG - Enables the syslog backend via syslog(). It uses the
 * default LOG_USER facility.
 *
 * @ref ADK_LOG_BACKEND_SYSTEMD - Enables the systemd journal backend via
 * sd_journal_send()
 *  The ADK_LOG_BACKEND_SYSTEMD backend adds systemd journal fields
 *
 * (See man pages for: sd_journal_send(3), systemd.journal-fields)
 *
 * The macro automatically terminates the systemd parameters with a NULL. e.g.
 * @code
 * ADK_LOG(DEBUG, "MESSAGE=my number is %d", my_number,
 *               "MESSAGE_ID=%i", 1234,
 *               "MY_SPECIAL_MODULE=audio );
 * @endcode
 *
 *  To create a log entry:
 * @code
 * #define ADK_LOG_BACKEND_<choose a backend>
 * #include<adk/log/adk_log.h>
 * ...
 * ADK_LOG(adk_log_level::INFO, "An info message" );
 * ADK_LOG_ERROR("This is an error!");
 * @endcode
 */

// These must be defined before anything else
#define ADK_LOG_BACKEND_STDOUT    1 /**< @brief Log to standard out */
#define ADK_LOG_BACKEND_STDERR    2 /**< @brief Log to standard error (default) */
#define ADK_LOG_BACKEND_SYSLOG    3 /**< @brief Log to syslog */
#define ADK_LOG_BACKEND_SYSTEMD   4 /**< @brief Log to systemd/journald */

// Select a default backend if none is provided
/** @def ADK_LOG_BACKEND
 * @brief Define this to select a backend
 *
 * Backend options are: @ref ADK_LOG_BACKEND_STDOUT, @ref ADK_LOG_BACKEND_STDERR
 * @ref ADK_LOG_BACKEND_SYSLOG, @ref ADK_LOG_BACKEND_SYSTEMD
 */
#if !defined(ADK_LOG_BACKEND)
#define ADK_LOG_BACKEND ADK_LOG_BACKEND_STDERR
#endif  // no backend check


// Include the header file for the selected backend
#if ADK_LOG_BACKEND == ADK_LOG_BACKEND_STDOUT
#include <stdio.h>
#endif  // ADK_LOG_BACKEND_STDOUT

#if ADK_LOG_BACKEND == ADK_LOG_BACKEND_STDERR
#include <stdio.h>
#endif  // ADK_LOG_BACKEND_STDERR

#if ADK_LOG_BACKEND == ADK_LOG_BACKEND_SYSLOG
#include <sys/syslog.h>
#endif  // ADK_LOG_BACKEND_SYSLOG

#if ADK_LOG_BACKEND == ADK_LOG_BACKEND_SYSTEMD
#ifdef ADK_LOG_SUPPRESS_LOCATION
#define SD_JOURNAL_SUPPRESS_LOCATION
#endif  // ADK_LOG_SUPPRESS_LOCATION
#include <systemd/sd-journal.h>
#endif  // ADK_LOG_BACKEND_SYSTEMD


/**
 * @brief ADK log levels
 *
 * The ADK log library uses the standard Linux 8 levels of logging. See @ref
 * adk_log_level
 *
 */
enum adk_log_level {
  EMERG,   /**< System is unusable. A panic condition */
  ALERT,   /**< Action must be taken immediately.  A condition that should be
              corrected immediately, such as a corrupted system database */
  CRIT,    /**< Critical conditions, such as hard device errors. */
  ERROR,   /**< Error conditions. */
  WARNING, /**< Warning conditions. */
  NOTICE,  /**< Normal but significant conditions. Conditions that are not
              error conditions, but that may require special handling. */
  INFO,    /**< Informational messages. */
  DEBUG    /**< Debug-level messages. Messages that contain information
              normally of use only when debugging a program. */
};

/** @brief ADK Log level */
#ifndef ADK_LOG_LEVEL
#define ADK_LOG_LEVEL adk_log_level::DEBUG
#endif  // ADK_LOG_LEVEL

/**
 * @def ADK_LOG(priority, message, ... )
 * @brief The main ADK log function/macro.
 *
 * The basic macro takes a priority argument, a format string and variable
 * arguments similar to printf()
 *
 * The macro automatically adds a newline to all strings.
 *
 * The systemd backend (ADK_LOG_BACKEND_SYSTEMD) uses sd_journal_send()
 which allows tagging of arguments.
 * The macro will automatically insert the MESSAGE= and PRIORITY= tags for the
 * first two arguments, but the user must supply tags for any further arguments.
 e.g.
 * @code
 * ADK_LOG_DEBUG( "error code:%d for %s", 456, "Foo",
 *                "MESSAGE_ID=%d", 1234,
 *                "MANAGER=button"); *
 * @endcode
 * will expand to:
 * @code
 * sd_journal_send( "PRIORITY=%i", 7,
 *                  "MESSAGE=error code:%d for %s", 456, "Foo",
                    "MESSAGE_ID=%d", 1234,
 *                  "MANAGER=button" , NULL);
 * @endcode
 */
#ifndef ADK_LOG_DISABLE  // Disable logging by defining ADK_LOGGING_DISABLE
#if ADK_LOG_BACKEND == ADK_LOG_BACKEND_STDOUT
#define ADK_LOG(_priority, _fmt, ...)                              \
  do {                                                             \
    if (_priority <= ADK_LOG_LEVEL) {                              \
      fprintf(stdout, "<%d>" _fmt "\n", _priority, ##__VA_ARGS__); \
    }                                                              \
  } while (0)
#elif ADK_LOG_BACKEND == ADK_LOG_BACKEND_STDERR
#define ADK_LOG(_priority, _fmt, ...)                              \
  do {                                                             \
    if (_priority <= ADK_LOG_LEVEL) {                              \
      fprintf(stderr, "<%d>" _fmt "\n", _priority, ##__VA_ARGS__); \
    }                                                              \
  } while (0)
#elif ADK_LOG_BACKEND == ADK_LOG_BACKEND_SYSLOG
#define ADK_LOG(_priority, _fmt, ...)         \
  do {                                        \
    if (_priority <= ADK_LOG_LEVEL) {         \
      syslog(_priority, _fmt, ##__VA_ARGS__); \
    }                                         \
  } while (0)
#elif ADK_LOG_BACKEND == ADK_LOG_BACKEND_SYSTEMD
#define ADK_LOG(_priority, _fmt, ...)                            \
  do {                                                           \
    if (_priority <= ADK_LOG_LEVEL) {                            \
      sd_journal_send("PRIORITY=%i", _priority, "MESSAGE=" _fmt, \
                      ##__VA_ARGS__, NULL);                      \
    }                                                            \
  } while (0)
#endif  //  backend check
#else   // !ADK_LOG_DISABLE
#define ADK_LOG(_priority, _fmt, ...) ()
#endif  // ADK_LOG_DISABLE

/** @brief Log an Emergency priority level message */
#define ADK_LOG_EMERG(_fmt, ...) \
  ADK_LOG(adk_log_level::EMERG, _fmt, ##__VA_ARGS__)

/** @brief Log an Alert priority level message */
#define ADK_LOG_ALERT(_fmt, ...) \
  ADK_LOG(adk_log_level::ALERT, _fmt, ##__VA_ARGS__)

/** @brief Log a Critical priority level message */
#define ADK_LOG_CRIT(_fmt, ...) \
  ADK_LOG(adk_log_level::CRIT, _fmt, ##__VA_ARGS__)

/** @brief Log an Error priority level message */
#define ADK_LOG_ERROR(_fmt, ...) \
  ADK_LOG(adk_log_level::ERROR, _fmt, ##__VA_ARGS__)

/** @brief Log a Warning priority level message */
#define ADK_LOG_WARNING(_fmt, ...) \
  ADK_LOG(adk_log_level::WARNING, _fmt, ##__VA_ARGS__)

/** @brief Log a Notice priority level message */
#define ADK_LOG_NOTICE(_fmt, ...) \
  ADK_LOG(adk_log_level::NOTICE, _fmt, ##__VA_ARGS__)

/** @brief Log an Information priority level message */
#define ADK_LOG_INFO(_fmt, ...) \
  ADK_LOG(adk_log_level::INFO, _fmt, ##__VA_ARGS__)

/** @brief Log a Debug priority level message */
#define ADK_LOG_DEBUG(_fmt, ...) \
  ADK_LOG(adk_log_level::DEBUG, _fmt, ##__VA_ARGS__)

/** @brief Used to suppress location information in some backends */
#ifdef DOXYGEN_DOCUMENTATION_BUILD
#define ADK_LOG_SUPPRESS_LOCATION
#endif  // DOXYGEN
/** @} */
#endif  // INCLUDE_ADK_LOG_H_
