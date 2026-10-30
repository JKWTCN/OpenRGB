/*---------------------------------------------------------*\
| i2c_smbus_piix4_pawnio.h                                  |
|                                                           |
|   PawnIO PIIX4 SMBUS driver for Windows                   |
|                                                           |
|   Stephen Horvath (Steve-Tech)                21 Apr 2025 |
|   Based on original OpenRGB PIIX4 source code             |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <atomic>
#include <chrono>
#include <string>
#include <unordered_map>

#include "windows.h"

#include "i2c_smbus.h"

#define GLOBAL_SMBUS_MUTEX_NAME "Global\\Access_SMBUS.HTP.Method"

enum
{
    PAWNIO_SLEEPMODE_ALWAYSBUSY     = 0,
    PAWNIO_SLEEPMODE_SHORTBUSY      = 1,
    PAWNIO_SLEEPMODE_ALWAYSSLEEP    = 2,
    PAWNIO_SLEEPMODE_MAX
};

class i2c_smbus_pawnio : public i2c_smbus_interface
{
public:
    static std::unordered_map<std::string, int> using_handle;
    i2c_smbus_pawnio(HANDLE handle, std::string name, unsigned int index);
    ~i2c_smbus_pawnio();

    static HRESULT start_pawnio(std::string filename, PHANDLE phandle);

    /*-------------------------------------------------*\
    | Remember the bus port selected during detection  |
    | so RecoverBus() can re-select it after the       |
    | module has been reloaded.                        |
    \*-------------------------------------------------*/
    void        SetRecoveryPort(int port) { recovery_port = port; }

    /*-------------------------------------------------*\
    | Reload the PawnIO module to re-initialize the    |
    | SMBus controller (recovery path for a stuck      |
    | bus).  Never triggered automatically from        |
    | transfer failures - device detection probes      |
    | empty addresses and expects failures.           |
    \*-------------------------------------------------*/
    void        RecoverBus();

private:
    s32 pawnio_read(u8 addr, char read_write, u8 command, int size, i2c_smbus_data *data);
    s32 pawnio_write(u8 addr, char read_write, u8 command, int size, i2c_smbus_data *data);
    s32 i2c_smbus_xfer(u8 addr, char read_write, u8 command, int size, i2c_smbus_data* data);
    s32 i2c_xfer(u8 addr, char read_write, int* size, u8* data);

    HANDLE      global_smbus_access_handle;
    std::string name;
    HANDLE      handle;
    int         recovery_port;

    /*-------------------------------------------------*\
    | Shared SMBus mutex discipline                    |
    |                                                   |
    | lock_timeout_ms bounds how long a transfer       |
    | waits for the cross-process SMBus mutex before   |
    | skipping the frame (0 waits forever).  The      |
    | counters and throttle timestamp feed the       |
    | contention warnings.                            |
    \*-------------------------------------------------*/
    unsigned int                            lock_timeout_ms;
    std::atomic<unsigned long>              lock_timeouts;
    std::atomic<unsigned long>              lock_abandoned;
    std::chrono::steady_clock::time_point   lock_warn_after;
};
