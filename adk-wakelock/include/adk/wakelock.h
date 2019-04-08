/*
Copyright (c) 2019, The Linux Foundation. All rights reserved.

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

#ifndef INCLUDE_ADK_WAKELOCK_H_
#define INCLUDE_ADK_WAKELOCK_H_

/** @file
 * @addtogroup core_wakelock Wakelock Library
 * @{
 * @brief Wakelock library
 *
 * Header only wakelock library
 */

#include <syslog.h>
#include <fstream>

/* WakeLock macros*/
#define MAX_WAKE_LOCK_COMMAND_STRING 100
#define WAKELOCK_NO_TIMEOUT 0
#define WAKELOCK_RELEASE_AFTER_1_SEC 1000000000

static const std::string wakelock_filename = "/sys/power/wake_lock";

inline static void system_wake_lock_toggle(bool lock, std::string lock_name, int delay_ms) {
  if (lock_name.empty()) return;

  syslog(LOG_INFO, "Wakelock: %s, status:%s, timeout:%ums \n",
         lock_name.c_str(), lock ? "lock" : "unlock", delay_ms);

  long long delay = delay_ms * 1000000ll;
  std::ofstream wakelock_file;
  wakelock_file.open(wakelock_filename);

  if (lock) {
    if (delay != WAKELOCK_NO_TIMEOUT) {
      wakelock_file << lock_name << " " << delay << std::endl;
    } else {
      wakelock_file << lock_name << std::endl;
    }
  } else {
    // acquire lock permanently
    wakelock_file << lock_name << std::endl;
    // acquire lock using 1 sec timeout in order to release it.
    wakelock_file << lock_name << " " << WAKELOCK_RELEASE_AFTER_1_SEC
                  << std::endl;
  }

  if (wakelock_file.bad())
    syslog(LOG_INFO, "Failed to acquire %s %s \n", lock_name.c_str(),
           lock ? "lock" : "unlock");
  else
    syslog(LOG_INFO, "Success to acquire %s %s\n", lock_name.c_str(),
           lock ? "lock" : "unlock");

  wakelock_file.close();
}

/** @} */
#endif  // INCLUDE_ADK_WAKELOCK_H_
