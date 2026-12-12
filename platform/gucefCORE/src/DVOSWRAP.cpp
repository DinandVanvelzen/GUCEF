/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <fstream>
#include <sstream>

/* cpuid and xgetbv for GetCpuIsaFeatures(): compiler specific, each behind its guard with the 'no features' fallback */
#if defined( __x86_64__ ) || defined( __i386__ ) || defined( _M_X64 ) || defined( _M_IX86 )
  #if defined( _MSC_VER )
    #include <intrin.h>                 /* __cpuidex */
    #include <immintrin.h>              /* _xgetbv */
    #define GUCEF_CORE_CPUID_MSVC
  #elif defined( __GNUC__ ) || defined( __clang__ )
    #include <cpuid.h>                  /* __get_cpuid_max, __cpuid_count */
    #define GUCEF_CORE_CPUID_GNUC
  #endif
#endif

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"       /* build configuration */
#define GUCEFCORE_MACROS_H
#endif /* GUCEFCORE_MACROS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

  /* Do not use WIN32_LEAN_AND_MEAN because it will remove timeBeginPeriod() etc. */
  #undef  WIN32_LEAN_AND_MEAN
  #include <windows.h>                /* Windows API */
  #include <psapi.h>
  #include <powerbase.h>              /* needed for CPU stats */
  #undef min
  #undef max
  #define MAX_DIR_LENGTH MAX_PATH

  #ifndef GUCEF_CORE_MSWINUTILS_H
  #include "gucefCORE_mswinutils.h"
  #define GUCEF_CORE_MSWINUTILS_H
  #endif /* GUCEF_CORE_MSWINUTILS_H? */

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

  #include <sys/sysinfo.h>
  #include <sys/times.h>
  #include <sys/types.h>
  #include <sys/stat.h>
  #include <limits.h>                 /* Linux OS limits */
  #include <dlfcn.h>                  /* dynamic linking utilities */
  #include <dirent.h>
  #include <unistd.h>
  #define MAX_DIR_LENGTH PATH_MAX

#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

  #include <sys/types.h>
  #include <sys/stat.h>
  #include <sys/sysctl.h>
  #include <sys/resource.h>
  #include <sys/time.h>
  #include <mach/mach.h>                /* host_statistics(), task_info(), host_processor_info() */
  #include <mach/mach_time.h>
  #include <libproc.h>                  /* proc_pidinfo(), proc_pidpath(), proc_listallpids() */
  #include <limits.h>                   /* OS limits */
  #include <dlfcn.h>                    /* dynamic linking utilities */
  #include <dirent.h>
  #include <unistd.h>
  #include <time.h>
  #define MAX_DIR_LENGTH PATH_MAX

#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

  #include <emscripten.h>
  #include <emscripten/threading.h>
  #include <pthread.h>
  #include <unistd.h>
  #include <sys/time.h>

#endif

#ifndef GUCEF_CORE_DVSTRUTILS_H
#include "dvstrutils.h"               /* needed for str to int */
#define GUCEF_CORE_DVSTRUTILS_H
#endif /* GUCEF_CORE_DVSTRUTILS_H ? */

#include "DVOSWRAP.h"               /* O/S Wrapping function prototypes*/

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) && !defined( GUCEF_LOADER_BUILD_MODULE )  /* the bootstrap loader does not carry the clipboard */
  #include "osx/gucefCORE_MacClipboard.h"   /* the pasteboard behind StringToClipboard() and StringFromClipboard() */
#endif /* GUCEF_PLATFORM_MACOS && !GUCEF_LOADER_BUILD_MODULE ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) && !defined( GUCEF_LOADER_BUILD_MODULE )  /* the bootstrap loader does not carry the clipboard */
  #include "android/gucefCORE_AndroidClipboard.h"   /* the clipboard behind StringToClipboard() and StringFromClipboard() */
#endif /* GUCEF_PLATFORM_ANDROID && !GUCEF_LOADER_BUILD_MODULE ? */

#if defined( GUCEF_LINUX_BUILD ) && !defined( GUCEF_LOADER_BUILD_MODULE )  /* the bootstrap loader does not carry the X11 clipboard */
  #ifndef GUCEF_CORE_CX11CLIPBOARD_H
  #include "gucefCORE_CX11Clipboard.h"   /* the X11 clipboard behind StringToClipboard() and StringFromClipboard() */
  #define GUCEF_CORE_CX11CLIPBOARD_H
  #endif /* GUCEF_CORE_CX11CLIPBOARD_H ? */
#endif /* GUCEF_LINUX_BUILD && !GUCEF_LOADER_BUILD_MODULE ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
namespace GUCEF {
namespace CORE {
#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
 // defined elsewhere right now
#else
struct SProcessId
{
    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    pid_t pid;
    #else
    int foobar_NotSupported;
    #endif
};
#endif

/*--------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

class GUCEF_HIDDEN LinuxCpuFreqInfo
{
    private:

    float ReadFreqFromFile( const std::string& filePath )
    {GUCEF_TRACE;

        std::ifstream file( filePath.c_str() );
        if (file.is_open()) {
            int freqKHz = 0;
            file >> freqKHz;
            return freqKHz / 1000.0; // Convert kHz to MHz
        }
        return 0;
    }

    public:

    int coreId;
    float scalingMinFreq; // in MHz
    float scalingMaxFreq; // in MHz
    float scalingCurFreq; // in MHz
    float cpuinfoMinFreq; // in MHz
    float cpuinfoMaxFreq; // in MHz

    void ReadAllCpuFreqInfo( void )
    {GUCEF_TRACE;

        std::ostringstream basePath;
        basePath << "/sys/devices/system/cpu/cpu" << coreId << "/cpufreq/";

        scalingMinFreq = ReadFreqFromFile(basePath.str() + "scaling_min_freq");
        scalingMaxFreq = ReadFreqFromFile(basePath.str() + "scaling_max_freq");
        scalingCurFreq = ReadFreqFromFile(basePath.str() + "scaling_cur_freq");
        cpuinfoMinFreq = ReadFreqFromFile(basePath.str() + "cpuinfo_min_freq");
        cpuinfoMaxFreq = ReadFreqFromFile(basePath.str() + "cpuinfo_max_freq");
    }

    void ReadCurrentCpuFreq( void )
    {GUCEF_TRACE;

        std::ostringstream basePath;
        basePath << "/sys/devices/system/cpu/cpu" << coreId << "/cpufreq/";
        scalingMinFreq = ReadFreqFromFile(basePath.str() + "scaling_min_freq");
        scalingMaxFreq = ReadFreqFromFile(basePath.str() + "scaling_max_freq");
        scalingCurFreq = ReadFreqFromFile(basePath.str() + "scaling_cur_freq");
    }

    LinuxCpuFreqInfo( int idOfCore )
        : coreId( idOfCore )
        , scalingMinFreq(0)
        , scalingMaxFreq(0)
        , scalingCurFreq(0)
        , cpuinfoMinFreq(0)
        , cpuinfoMaxFreq(0)
    {GUCEF_TRACE;

        ReadAllCpuFreqInfo();
    }
};

/*--------------------------------------------------------------------------*/

class GUCEF_HIDDEN LinuxSysDevicesCpuFreqReader
{
    public:

    typedef GUCEF::vector< LinuxCpuFreqInfo, gucef_allocator< LinuxCpuFreqInfo > >   TLinuxCpuFreqInfoVector;

    TLinuxCpuFreqInfoVector cpuFreqInfos;

    void InitAllCpuFreqInfo( void )
    {GUCEF_TRACE;

        cpuFreqInfos.clear();

        int coreId = 0;
        while (true)
        {
            std::ostringstream path;
            path << "/sys/devices/system/cpu/cpu" << coreId;
            std::ifstream dir( path.str().c_str() );
            if ( !dir.good() )
                break; // No more CPUs

            LinuxCpuFreqInfo cpuFreqInfo( coreId );
            cpuFreqInfos.push_back( cpuFreqInfo );

            ++coreId;
        }
    }

    void RefreshCpuFreq( void )
    {
        TLinuxCpuFreqInfoVector::iterator i = cpuFreqInfos.begin();
        while ( i != cpuFreqInfos.end() )
        {
            LinuxCpuFreqInfo& coreInfo = (*i);
            coreInfo.ReadCurrentCpuFreq();
            ++i;
        }
    }

    LinuxSysDevicesCpuFreqReader( void )
        : cpuFreqInfos()
    {GUCEF_TRACE;

        InitAllCpuFreqInfo();
    }
};

/*--------------------------------------------------------------------------*/

class GUCEF_HIDDEN AllLinuxProcCpuInfo
{
    public:

    TLogicalCpuDescriptionVector allCpuInfo;

    bool InitFromOS( void )
    {GUCEF_TRACE;

        return GetLogicalCpuDescriptions( allCpuInfo );
    }

    AllLinuxProcCpuInfo( void )
        : allCpuInfo()
    {GUCEF_TRACE;

        InitFromOS();
    }
};

/*--------------------------------------------------------------------------*/

class GUCEF_HIDDEN LinuxCpuUsageBreakdown
{
    public:

    std::string cpu;
    unsigned long long user;
    unsigned long long nice;
    unsigned long long system;
    unsigned long long idle;
    unsigned long long iowait;
    unsigned long long irq;
    unsigned long long softirq;
    unsigned long long steal;
    unsigned long long guest;
    unsigned long long guest_nice;

    LinuxCpuUsageBreakdown()
        : user(0)
        , nice(0)
        , system(0)
        , idle(0)
        , iowait(0)
        , irq(0)
        , softirq(0)
        , steal(0)
        , guest(0)
        , guest_nice(0)
    {GUCEF_TRACE;
    }
};

/*--------------------------------------------------------------------------*/

class GUCEF_HIDDEN LinuxCpuUtilization
{
    public:

    typedef GUCEF::vector< LinuxCpuUsageBreakdown, gucef_allocator< LinuxCpuUsageBreakdown > >  TLinuxCpuUsageBreakdownVector;

    LinuxCpuUsageBreakdown globalCpuUsage;
    TLinuxCpuUsageBreakdownVector perCoreCpuUsage;

    static void ReadCpuUsage( LinuxCpuUsageBreakdown& globalUsage        ,
                              TLinuxCpuUsageBreakdownVector& cpuUsageVec )
    {GUCEF_TRACE;

        cpuUsageVec.clear();

        std::ifstream file("/proc/stat");
        std::string line;
        bool firstCpuLine = true;

        while ( std::getline( file, line ) )
        {
            if ( line.substr(0, 3) == "cpu" )
            {
                // Note that the first entry should be the overall CPU usage
                // All additional entries would be for the individual cores
                // As such we split those out explicitly to make it easier to consume

                std::istringstream ss(line);
                LinuxCpuUsageBreakdown usage;
                ss >> usage.cpu >> usage.user >> usage.nice >> usage.system >> usage.idle
                   >> usage.iowait >> usage.irq >> usage.softirq >> usage.steal
                   >> usage.guest >> usage.guest_nice;

                if ( firstCpuLine )
                {
                    globalUsage = usage;
                    firstCpuLine = false;
                }
                else
                {
                    cpuUsageVec.push_back( usage );
                }
            }
        }
    }

    static double CalculateCpuUtilization( const LinuxCpuUsageBreakdown& prev, const LinuxCpuUsageBreakdown& curr )
    {GUCEF_TRACE;

        unsigned long long prevIdle = prev.idle + prev.iowait;
        unsigned long long currIdle = curr.idle + curr.iowait;

        unsigned long long prevNonIdle = prev.user + prev.nice + prev.system + prev.irq + prev.softirq + prev.steal;
        unsigned long long currNonIdle = curr.user + curr.nice + curr.system + curr.irq + curr.softirq + curr.steal;

        unsigned long long prevTotal = prevIdle + prevNonIdle;
        unsigned long long currTotal = currIdle + currNonIdle;

        unsigned long long totalDiff = currTotal - prevTotal;
        unsigned long long idleDiff = currIdle - prevIdle;

        return (totalDiff - idleDiff) * 100.0 / totalDiff;
    }

    void Refresh( void )
    {GUCEF_TRACE;

        ReadCpuUsage( globalCpuUsage, perCoreCpuUsage );
    }

    LinuxCpuUtilization( void )
    {GUCEF_TRACE;

        Refresh();
    }
};

/*--------------------------------------------------------------------------*/

class GUCEF_HIDDEN CLinuxProcStatusParser
{
    public:

    // Data members for known values in the status file
    CString name;                          // Name of the process
    Int32 pid;                             // Process ID
    Int32 ppid;                            // Parent process ID
    Int32 tracerPid;                       // PID of the process tracing this process (0 if not being traced)
    Int32 uid;                             // User ID of the process owner
    Int32 gid;                             // Group ID of the process owner
    Int32 fdSize;                          // Number of file descriptor slots currently allocated
    Int32 threads;                         // Number of threads in the process
    Int32 voluntaryCtxtSwitches;           // Number of voluntary context switches
    Int32 nonvoluntaryCtxtSwitches;        // Number of non-voluntary context switches
    UInt64 vmPeak;                         // Peak virtual memory size in bytes
    UInt64 vmSize;                         // Virtual memory size in bytes
    UInt64 vmLck;                          // Locked memory size in bytes
    UInt64 vmPin;                          // Pinned memory size in bytes
    UInt64 vmHWM;                          // Peak resident set size ("high water mark") in bytes
    UInt64 vmRSS;                          // Resident set size in bytes
    UInt64 rssAnon;                        // Anonymous resident set size in bytes
    UInt64 rssFile;                        // File resident set size in bytes
    UInt64 rssShmem;                       // Shared memory resident set size in bytes
    UInt64 vmData;                         // Data segment size in bytes
    UInt64 vmStk;                          // Stack size in bytes
    UInt64 vmExe;                          // Text (code) segment size in bytes
    UInt64 vmLib;                          // Shared library code size in bytes
    UInt64 vmPTE;                          // Page table entries size in bytes
    UInt64 vmPMD;                          // Page middle directory size in bytes
    UInt64 vmSwap;                         // Swapped-out virtual memory size in bytes
    CString::StringMap otherValues;        // Catch-all bucket for other values

    private:

    UInt64 NormalizeUnit( const UInt64 value, const CString& unit )
    {GUCEF_TRACE;

        if ( unit == "kB" )
        {
            return value * 1024; // Convert kB to bytes
        }

        // No conversion needed?
        return value;
    }

    CString NormalizeUnit( const CString& value, const CString& unit )
    {GUCEF_TRACE;

        if ( unit == "kB" )
        {
            return ToString( StringToInt64( value, 0 ) * 1024 ); // Convert kB to bytes
        }

        // No conversion needed?
        if ( !unit.IsNULLOrEmpty() )
            return value + " " + unit;
        else
            return value;
    }

    bool ParseFile( const CString& filePath )
    {GUCEF_TRACE;

        std::ifstream statusFile( filePath.C_String() );
        if ( !statusFile.is_open() )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "CLinuxProcStatusParser: Cannot open file: " + filePath );
            return false;
        }

        otherValues.clear();

        size_t parsedValues = 0;
        std::string line;
        while ( std::getline( statusFile, line ) )
        {
            std::istringstream lineStream( line );
            std::string key;
            std::string value;
            std::string unit;

            // Split the line into key, value, and unit
            if ( std::getline( lineStream, key, ':' ) )
            {
                lineStream >> value;

                // Also parse out the 'unit' if the line item has one
                // it will depend on the param type below whether its actually a unit or not
                // the NormalizeUnit function will sort that out.
                lineStream >> unit;

                // Parse known values
                if (key == "Name") {
                    name = value.c_str(); ++parsedValues;
                } else if (key == "Pid") {
                    pid = StringToInt32( value, 0 ); ++parsedValues;
                } else if (key == "PPid") {
                    ppid = StringToInt32( value, 0 ); ++parsedValues;
                } else if (key == "TracerPid") {
                    tracerPid = StringToInt32( value ); ++parsedValues;
                } else if (key == "Uid") {
                    uid = StringToInt32( value ); ++parsedValues;
                } else if (key == "Gid") {
                    gid = StringToInt32( value ); ++parsedValues;
                } else if (key == "FDSize") {
                    fdSize = StringToInt32( value, 0 ); ++parsedValues;
                } else if (key == "Threads") {
                    threads = StringToInt32( value, 0 ); ++parsedValues;
                } else if (key == "VmPeak") {
                    vmPeak = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmSize") {
                    vmSize = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmLck") {
                    vmLck = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmPin") {
                    vmPin = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmHWM") {
                    vmHWM = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmRSS") {
                    vmRSS = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "RssAnon") {
                    rssAnon = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "RssFile") {
                    rssFile = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "RssShmem") {
                    rssShmem = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmData") {
                    vmData = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmStk") {
                    vmStk = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmExe") {
                    vmExe = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmLib") {
                    vmLib = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmPTE") {
                    vmPTE = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmPMD") {
                    vmPMD = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "VmSwap") {
                    vmSwap = NormalizeUnit( StringToUInt64( value, 0 ), unit ); ++parsedValues;
                } else if (key == "voluntary_ctxt_switches") {
                    voluntaryCtxtSwitches = StringToInt32( value, 0 ); ++parsedValues;
                } else if (key == "nonvoluntary_ctxt_switches") {
                    nonvoluntaryCtxtSwitches = StringToInt32( value, 0 ); ++parsedValues;
                }
                else
                {
                    otherValues[ key ] = NormalizeUnit( value, unit );
                }
            }
        }
        parsedValues += otherValues.size();

        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "CLinuxProcStatusParser: Parsed " + ToString( parsedValues ) + " values from file: " + filePath );
        return true;
    }

    public:

    bool Parse( pid_t pid )
    {GUCEF_TRACE;

        std::ostringstream procStatusPath;
        procStatusPath << "/proc/" << pid << "/status";
        return ParseFile( procStatusPath.str() );
    }

    void Clear( void )
    {GUCEF_TRACE;

        otherValues.clear();
        name.Clear();
        pid = 0;
        ppid = 0;
        tracerPid = 0;
        uid = 0;
        gid = 0;
        fdSize = 0;
        threads = 0;
        voluntaryCtxtSwitches = 0;
        nonvoluntaryCtxtSwitches = 0;
        vmPeak = 0;
        vmSize = 0;
        vmLck = 0;
        vmPin = 0;
        vmHWM = 0;
        vmRSS = 0;
        rssAnon = 0;
        rssFile = 0;
        rssShmem = 0;
        vmData = 0;
        vmStk = 0;
        vmExe = 0;
        vmLib = 0;
        vmPTE = 0;
        vmPMD = 0;
        vmSwap = 0;
    }

    CLinuxProcStatusParser( pid_t pid )
        : name(), pid(0), ppid(0), tracerPid(0), uid(0), gid(0), fdSize(0), threads(0),
          voluntaryCtxtSwitches(0), nonvoluntaryCtxtSwitches(0), vmPeak(0), vmSize(0), vmLck(0),
          vmPin(0), vmHWM(0), vmRSS(0), rssAnon(0), rssFile(0), rssShmem(0), vmData(0), vmStk(0),
          vmExe(0), vmLib(0), vmPTE(0), vmPMD(0), vmSwap(0)
    {GUCEF_TRACE;

        Parse( pid );
    }

    CLinuxProcStatusParser( void )
        : name(), pid(0), ppid(0), tracerPid(0), uid(0), gid(0), fdSize(0), threads(0),
          voluntaryCtxtSwitches(0), nonvoluntaryCtxtSwitches(0), vmPeak(0), vmSize(0), vmLck(0),
          vmPin(0), vmHWM(0), vmRSS(0), rssAnon(0), rssFile(0), rssShmem(0), vmData(0), vmStk(0),
          vmExe(0), vmLib(0), vmPTE(0), vmPMD(0), vmSwap(0)
    {GUCEF_TRACE;

    }

    CString
    GetOtherValue( const CString& key ) const
    {GUCEF_TRACE;

        CString::StringMap::const_iterator it = otherValues.find( key );
        if ( it != otherValues.end() )
        {
            return it->second;
        }
        return CString::Empty;
    }
};

/*--------------------------------------------------------------------------*/

class GUCEF_HIDDEN CLinuxProcStatmParser
{
    public:

    // Data members for values in the statm file
    unsigned long size;     // Total program size
    unsigned long resident; // Resident set size
    unsigned long shared;   // Shared pages
    unsigned long text;     // Text (code)
    unsigned long lib;      // Library (unused in Linux 2.6)
    unsigned long data;     // Data + stack
    unsigned long dirty;    // Dirty pages (unused in Linux 2.6)

    private:

    bool ParseFile( const CString& filePath )
    {GUCEF_TRACE;

        std::ifstream statmFile( filePath.C_String() );
        if ( !statmFile.is_open() )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "CLinuxProcStatmParser: Cannot open file: " + filePath );
            return false;
        }

        statmFile >> size >> resident >> shared >> text >> lib >> data >> dirty;
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "CLinuxProcStatmParser: Successfully parsed file: " + filePath );
        return true;
    }

    public:

    void Clear( void )
    {
        size = 0;
        resident = 0;
        shared = 0;
        text = 0;
        lib = 0;
        data = 0;
        dirty = 0;
    }

    bool Parse( pid_t pid )
    {GUCEF_TRACE;

        std::ostringstream procStatmPath;
        procStatmPath << "/proc/" << pid << "/statm";
        return ParseFile( procStatmPath.str() );
    }

    CLinuxProcStatmParser( pid_t pid )
        : size(0), resident(0), shared(0), text(0), lib(0), data(0), dirty(0)
    {GUCEF_TRACE;

        Parse( pid );
    }

    CLinuxProcStatmParser( void )
        : size(0), resident(0), shared(0), text(0), lib(0), data(0), dirty(0)
    {GUCEF_TRACE;
    }
};

/*--------------------------------------------------------------------------*/

class GUCEF_HIDDEN LinuxProcStatParser
{
    public:

    pid_t pid;                          // Process ID
    std::string comm;                   // Filename of the executable, in parentheses
    char state;                         // State (R: running, S: sleeping, D: disk sleep, Z: zombie, T: stopped, t: tracing stop, W: paging, X: dead, x: dead, K: wakekill, W: waking, P: parked)
    pid_t ppid;                         // Parent process ID
    pid_t pgrp;                         // Process group ID
    pid_t session;                      // Session ID
    int tty_nr;                         // Controlling terminal of the process
    pid_t tpgid;                        // ID of the foreground process group of the controlling terminal
    unsigned int flags;                 // Kernel flags word of the process
    unsigned long minflt;               // Number of minor faults the process has made which have not required loading a memory page from disk
    unsigned long cminflt;              // Number of minor faults the process and its children have made
    unsigned long majflt;               // Number of major faults the process has made which have required loading a memory page from disk
    unsigned long cmajflt;              // Number of major faults the process and its children have made
    unsigned long utime;                // Amount of time the process has been scheduled in user mode, measured in clock ticks
    unsigned long stime;                // Amount of time the process has been scheduled in kernel mode, measured in clock ticks
    long cutime;                        // Amount of time the process's children have been scheduled in user mode, measured in clock ticks
    long cstime;                        // Amount of time the process's children have been scheduled in kernel mode, measured in clock ticks
    long priority;                      // Priority value (nice value + 20)
    long nice;                          // Nice value (range: -20 to 19)
    long num_threads;                   // Number of threads in the process
    long itrealvalue;                   // Obsolete, always 0
    unsigned long long starttime;       // Time the process started after system boot, measured in clock ticks
    unsigned long vsize;                // Virtual memory size in bytes
    long rss;                           // Resident Set Size: number of pages the process has in real memory
    unsigned long rsslim;               // Current soft limit in bytes on the RSS of the process
    unsigned long startcode;            // Address above which program text can run
    unsigned long endcode;              // Address below which program text can run
    unsigned long startstack;           // Address of the start of the stack
    unsigned long kstkesp;              // Current value of ESP (stack pointer)
    unsigned long kstkeip;              // Current value of EIP (instruction pointer)
    unsigned long signal;               // Bitmap of pending signals
    unsigned long blocked;              // Bitmap of blocked signals
    unsigned long sigignore;            // Bitmap of ignored signals
    unsigned long sigcatch;             // Bitmap of caught signals
    unsigned long wchan;                // "Channel" in which the process is waiting
    unsigned long nswap;                // Number of pages swapped (not maintained)
    unsigned long cnswap;               // Cumulative nswap for child processes (not maintained)
    int exit_signal;                    // Signal to be sent to parent when the process dies
    int processor;                      // CPU number last executed on
    unsigned int rt_priority;           // Real-time scheduling priority
    unsigned int policy;                // Scheduling policy
    unsigned long long delayacct_blkio_ticks; // Aggregated block I/O delays, measured in clock ticks
    unsigned long guest_time;           // Guest time of the process (time spent running a virtual CPU for a guest operating system), measured in clock ticks
    long cguest_time;                   // Guest time of the process's children, measured in clock ticks
    unsigned long start_data;           // Address above which program data+bss is placed
    unsigned long end_data;             // Address below which program data+bss is placed
    unsigned long start_brk;            // Address above which program heap can be expanded with brk()
    unsigned long arg_start;            // Address above which program command-line arguments (argv) are placed
    unsigned long arg_end;              // Address below which program command-line arguments (argv) are placed
    unsigned long env_start;            // Address above which program environment is placed
    unsigned long env_end;              // Address below which program environment is placed
    int exit_code;                      // The thread's exit status

    private:

    bool ParseFile( const CString& filePath )
    {GUCEF_TRACE;

        std::ifstream statFile( filePath.C_String() );
        if ( !statFile.is_open() )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "LinuxProcStatParser: Cannot open file: " + filePath );
            return false;
        }

        std::string line;
        std::getline(statFile, line);
        std::istringstream iss(line);

        iss >> pid >> comm >> state >> ppid >> pgrp >> session >> tty_nr >> tpgid >> flags >> minflt >> cminflt >> majflt >> cmajflt
            >> utime >> stime >> cutime >> cstime >> priority >> nice >> num_threads >> itrealvalue >> starttime >> vsize >> rss >> rsslim
            >> startcode >> endcode >> startstack >> kstkesp >> kstkeip >> signal >> blocked >> sigignore >> sigcatch >> wchan >> nswap
            >> cnswap >> exit_signal >> processor >> rt_priority >> policy >> delayacct_blkio_ticks >> guest_time >> cguest_time >> start_data
            >> end_data >> start_brk >> arg_start >> arg_end >> env_start >> env_end >> exit_code;


        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "LinuxProcStatParser: Successfully parsed file: " + filePath );
        return true;
    }

    public:

    bool Parse( pid_t pid )
    {GUCEF_TRACE;

        std::ostringstream procStatPath;
        procStatPath << "/proc/" << pid << "/stat";
        return ParseFile( procStatPath.str() );
    }

    LinuxProcStatParser( pid_t pid )
        : pid(pid), comm(), state(0), ppid(0), pgrp(0), session(0), tty_nr(0), tpgid(0), flags(0), minflt(0), cminflt(0), majflt(0), cmajflt(0),
          utime(0), stime(0), cutime(0), cstime(0), priority(0), nice(0), num_threads(0), itrealvalue(0), starttime(0), vsize(0), rss(0), rsslim(0),
          startcode(0), endcode(0), startstack(0), kstkesp(0), kstkeip(0), signal(0), blocked(0), sigignore(0), sigcatch(0), wchan(0), nswap(0),
          cnswap(0), exit_signal(0), processor(0), rt_priority(0), policy(0), delayacct_blkio_ticks(0), guest_time(0), cguest_time(0), start_data(0),
          end_data(0), start_brk(0), arg_start(0), arg_end(0), env_start(0), env_end(0), exit_code(0)
    {GUCEF_TRACE;

        Parse( pid );
    }

    LinuxProcStatParser( void )
        : pid(0), comm(), state(0), ppid(0), pgrp(0), session(0), tty_nr(0), tpgid(0), flags(0), minflt(0), cminflt(0), majflt(0), cmajflt(0),
          utime(0), stime(0), cutime(0), cstime(0), priority(0), nice(0), num_threads(0), itrealvalue(0), starttime(0), vsize(0), rss(0), rsslim(0),
          startcode(0), endcode(0), startstack(0), kstkesp(0), kstkeip(0), signal(0), blocked(0), sigignore(0), sigcatch(0), wchan(0), nswap(0),
          cnswap(0), exit_signal(0), processor(0), rt_priority(0), policy(0), delayacct_blkio_ticks(0), guest_time(0), cguest_time(0), start_data(0),
          end_data(0), start_brk(0), arg_start(0), arg_end(0), env_start(0), env_end(0), exit_code(0)
    {GUCEF_TRACE;

    }
};

/*--------------------------------------------------------------------------*/


#endif

/*--------------------------------------------------------------------------*/
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

int
GetWin32ProcThreadCount( DWORD pid )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    ULONG neededBufferSize = 0;
    NTSTATUS ntStatus = TryNtQuerySystemInformation( SystemProcessInformation ,
                                                     buffer.GetBufferPtr()    ,
                                                     buffer.GetBufferSize()   ,
                                                     &neededBufferSize        );
    if ( STATUS_INFO_LENGTH_MISMATCH == ntStatus )
    {
        // This is expected, we need to allocate sufficient space in the buffer and try again
        if ( buffer.SetBufferSize( neededBufferSize, false, true ) )
        {
            ntStatus = TryNtQuerySystemInformation( SystemProcessInformation ,
                                                    buffer.GetBufferPtr()    ,
                                                    buffer.GetBufferSize()   ,
                                                    &neededBufferSize        );
        }
        else
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "GetWin32ProcThreadCount: failed to allocate buffer of size " + ToString( (UInt64) neededBufferSize ) );
            return -1;
        }
    }

    if ( WIN32_NT_SUCCESS( ntStatus ) )
    {
        // Successfully retrieved the global process information
        // We will now iterate through the list of processes to find the one we are looking for
        PSYSTEM_PROCESS_INFORMATION processInfo = (PSYSTEM_PROCESS_INFORMATION) buffer.GetBufferPtr();
        while ( processInfo->NextEntryOffset != 0 )
        {
            // In reality process id and thread id is of type HANDLE.
            // this is handled in the special PspCidTable.
            // the win32 layer for some reason defines it as DWORD, but all native api use it as HANDLE
            DWORD entryPid = (DWORD)(ULONG)(ULONG_PTR) processInfo->UniqueProcessId;
            if ( entryPid == pid )
            {
                // We found the process we are looking for among the list of processes
                return processInfo->NumberOfThreads;
            }
            processInfo = (PSYSTEM_PROCESS_INFORMATION) ( (PBYTE)processInfo + processInfo->NextEntryOffset );
        }
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "GetWin32ProcThreadCount: No entry for PID " + ToString( (UInt64) pid ) );
    }
    else
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "GetWin32ProcThreadCount: call to TryNtQuerySystemInformation failed with NTSTATUS " + ToString( ntStatus ) );
    }

    // Could not obtain the information
    return -1;
}

#endif

/*--------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

/*
 *  Darwin helpers. The process information comes from proc_pidinfo() and proc_pid_rusage() which work for any
 *  process of the same user (and any process for root), the machine wide information from the Mach host interface.
 */

static bool
GetMacProcTaskInfo( pid_t pid, struct proc_taskinfo& taskInfo )
{GUCEF_TRACE;

    memset( &taskInfo, 0, sizeof(taskInfo) );
    const int bytesFilled = ::proc_pidinfo( pid, PROC_PIDTASKINFO, 0, &taskInfo, (int) sizeof(taskInfo) );
    return bytesFilled == (int) sizeof(taskInfo);
}

/*--------------------------------------------------------------------------*/

/** Converts Mach absolute time units, which is what the process times are in, to nanoseconds */
static UInt64
MachAbsoluteTimeToNs( UInt64 machTime )
{GUCEF_TRACE;

    static mach_timebase_info_data_t timebase = { 0, 0 };
    if ( 0 == timebase.denom )
    {
        mach_timebase_info_data_t info;
        if ( KERN_SUCCESS != ::mach_timebase_info( &info ) || 0 == info.denom )
        {
            info.numer = 1;
            info.denom = 1;
        }
        timebase = info;
    }
    return ( machTime / timebase.denom ) * timebase.numer + ( ( machTime % timebase.denom ) * timebase.numer ) / timebase.denom;
}

/*--------------------------------------------------------------------------*/

/** The time all logical cpu's together have had so far (busy and idle), in nanoseconds */
static bool
GetMacGlobalCpuTimeInNs( UInt64* globalCpuTimeInNs )
{GUCEF_TRACE;

    host_cpu_load_info_data_t cpuLoad;
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;
    if ( KERN_SUCCESS != ::host_statistics( ::mach_host_self(), HOST_CPU_LOAD_INFO, (host_info_t) &cpuLoad, &count ) )
        return false;

    UInt64 totalTicks = 0;
    for ( int i=0; i<CPU_STATE_MAX; ++i )
        totalTicks += cpuLoad.cpu_ticks[ i ];

    long ticksPerSecond = ::sysconf( _SC_CLK_TCK );
    if ( ticksPerSecond <= 0 )
        ticksPerSecond = 100;
    *globalCpuTimeInNs = ( totalTicks * 1000000000ULL ) / (UInt64) ticksPerSecond;
    return true;
}

/*--------------------------------------------------------------------------*/

/** CPU time of a process: user and kernel mode, in nanoseconds */
static bool
GetMacProcCpuTimes( pid_t pid, UInt64* userTimeInNs, UInt64* kernelTimeInNs )
{GUCEF_TRACE;

    struct proc_taskinfo taskInfo;
    if ( !GetMacProcTaskInfo( pid, taskInfo ) )
        return false;
    *userTimeInNs = MachAbsoluteTimeToNs( taskInfo.pti_total_user );
    *kernelTimeInNs = MachAbsoluteTimeToNs( taskInfo.pti_total_system );
    return true;
}

/*--------------------------------------------------------------------------*/

static bool
GetMacProcUptimeAndThreads( pid_t pid, UInt64* uptimeInMs, UInt32* nrOfThreads )
{GUCEF_TRACE;

    struct proc_bsdinfo bsdInfo;
    memset( &bsdInfo, 0, sizeof(bsdInfo) );
    if ( (int) sizeof(bsdInfo) != ::proc_pidinfo( pid, PROC_PIDTBSDINFO, 0, &bsdInfo, (int) sizeof(bsdInfo) ) )
        return false;

    struct timeval now;
    ::gettimeofday( &now, GUCEF_NULL );
    const Int64 startInMs = (Int64) bsdInfo.pbi_start_tvsec * 1000 + (Int64) bsdInfo.pbi_start_tvusec / 1000;
    const Int64 nowInMs = (Int64) now.tv_sec * 1000 + (Int64) now.tv_usec / 1000;
    *uptimeInMs = nowInMs > startInMs ? (UInt64) ( nowInMs - startInMs ) : 0;

    struct proc_taskinfo taskInfo;
    if ( GetMacProcTaskInfo( pid, taskInfo ) )
        *nrOfThreads = (UInt32) taskInfo.pti_threadnum;
    return true;
}

#endif /* macOS ? */

/*--------------------------------------------------------------------------*/

struct SCpuDataPoint
{
    TCpuStats cpuStats;
    UInt32 logicalCpuCount; // we keep a copy here in the private stucture for fast and safe access. Someone could alter the one in cpuStats

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    PPROCESSOR_POWER_INFORMATION cpuPowerInfo;
    SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION* cpuPerfInfo;
    SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION* prevCpuPerfInfo;
    FILETIME globalUserTime;
    FILETIME globalKernelTime;
    FILETIME globalIdleTime;
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
    AllLinuxProcCpuInfo* infoFromProcCpu;
    LinuxSysDevicesCpuFreqReader* infoFromSysDevCpuFreq;
    LinuxCpuUtilization* infoFromProcStat;
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    natural_t* prevCoreCpuTicks;    /* CPU_STATE_MAX ticks for every logical cpu, of the previous sample */
    UInt32 prevCoreCpuTickCount;    /* the number of logical cpu's in prevCoreCpuTicks: 0 as long as there is no previous sample */
    #else

    #endif
};

struct SProcCpuDataPoint
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    DWORD pid;
    HANDLE hProcess;
    FILETIME procUserTime;
    FILETIME procKernelTime;
    FILETIME globalUserTime;
    FILETIME globalKernelTime;
    FILETIME globalIdleTime;
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
    pid_t pid;
    UInt64 procUserModeJiffies;
    UInt64 procKernelModeJiffies;
    UInt64 globalJiffies;
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    pid_t pid;
    UInt64 procUserTimeInNs;
    UInt64 procKernelTimeInNs;
    UInt64 globalCpuTimeInNs;
    #else
    int foobar_NotSupported;
    #endif
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void*
LoadModuleDynamicly( const char* filename )
{GUCEF_TRACE;

    // redirect to the C++ version
    CString fName( filename );
    return LoadModuleDynamicly( fName );
}

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_C void*
GetModulePointer( const char* moduleName )
{GUCEF_TRACE;

    // redirect to the C++ version
    CString mName( moduleName );
    return GetModulePointer( mName );
}

/*--------------------------------------------------------------------------*/

TAnyPointer
GetFunctionAddress( void* sohandle           ,
                    const char* functionname ,
                    UInt32 parambytes        )
{GUCEF_TRACE;

    TAnyPointer fptr;
    if GUCEF_PREDICT_FALSE( GUCEF_NULL == sohandle || GUCEF_NULL == functionname )
    {
        fptr.funcPtr = 0;
        return fptr;
    }

    // redirect to the C++ version
    CString funcName( functionname );
    return GetFunctionAddress( sohandle, funcName, parambytes );
}

/*--------------------------------------------------------------------------*/

#ifdef GUCEF_MSWIN_BUILD

static HWND
GetCurrentHWND( void )
{
        const char* hwndstr;
        HWND whandle = GUCEF_NULL;

        #ifdef SDL_SUPPORT

        /*
         *      If SDL is supported we will try to get the HWND from SDL
         */
        SDL_SysWMinfo winfo;
        SDL_GetWMInfo( &winfo );
        whandle = winfo.window;

        if ( !whandle ) {

        #endif

        #pragma warning( disable: 4047 ) // 'HWND' differs in levels of indirection from 'Int32'

        /*
         *      Try to get the HWND from the process environment settings
         */
        hwndstr = GUCEFGetEnv( "HWND" );
        if ( hwndstr != GUCEF_NULL )
        {

                #ifdef GUCEF_64BIT
                whandle = (HWND) StringToInt64( hwndstr );
                #else
                whandle = (HWND) Str_To_Int( hwndstr );
                #endif
        }
        else
        {
                /*
                 *      If all previous attempts failed then try to use the previous
                 *      clipboard owner (if there is one).
                 */
                whandle = GetClipboardOwner();
        }

        #ifdef SDL_SUPPORT
        }
        #endif

        return whandle;
}

#endif /* GUCEF_MSWIN_BUILD ? */

/*--------------------------------------------------------------------------*/

OSWRAP_BOOLINT
StringToClipboard( const char *str )
{
    #ifdef GUCEF_MSWIN_BUILD

    if ( str )
    {
        UInt32 strlength = (UInt32) strlen( str );

        HWND whandle = GetCurrentHWND();
        UInt32 success = OSWRAP_FALSE;
        HGLOBAL hglbcopy;
        LPTSTR lptstrcopy;

        /*
         *      Open the clipboard with the current task as the owner
         */
        if ( !OpenClipboard( whandle ) ) return OSWRAP_FALSE;

        /*
         *      Try to empty the clipboard so that we can get ownership of the
         *      clipboard which is needed for placing data on it.
         */
        EmptyClipboard();

        /*
         *      Allocate global MS windows managed memory for the text
         */
        hglbcopy = GlobalAlloc( GMEM_MOVEABLE                 ,
                                (strlength+1) * sizeof(TCHAR) );
        if ( hglbcopy == GUCEF_NULL )
        {
                CloseClipboard();
                return OSWRAP_FALSE;
        }

        /*
         *      Now we have to lock the memory we just allocated so that
         *      windows keeps it's paws off of it. After that we can copy
         *      our text into the global memory buffer
         */
        lptstrcopy = (LPTSTR) GlobalLock( hglbcopy );
        memcpy( lptstrcopy, str, strlength+1 );
        GlobalUnlock( hglbcopy );

        /*
         *      We now attempt to set the string in the clipboard.
         *      This will fail if the handle we used in OpenClipboard() is
         *      NULL or incorrect.
         */
        if ( SetClipboardData( CF_TEXT, hglbcopy ) )
        {
            success = OSWRAP_TRUE;
        }
        else
        {
            success = OSWRAP_FALSE;
        }

        /*
         *      Close the clipboard so that other tasks have access again
         */
        CloseClipboard();

        return success;
    }
    return OSWRAP_FALSE;

    #elif defined( GUCEF_LINUX_BUILD ) && !defined( GUCEF_LOADER_BUILD_MODULE )

    if ( GUCEF_NULL == str )
        return OSWRAP_FALSE;
    return CX11Clipboard::Instance()->SetUtf8Text( str, (UInt32) strlen( str ) ) ? OSWRAP_TRUE : OSWRAP_FALSE;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) && !defined( GUCEF_LOADER_BUILD_MODULE )

    if ( GUCEF_NULL == str )
        return OSWRAP_FALSE;
    return MacClipboardSetUtf8( str, (UInt32) strlen( str ) ) ? OSWRAP_TRUE : OSWRAP_FALSE;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) && !defined( GUCEF_LOADER_BUILD_MODULE )

    if ( GUCEF_NULL == str )
        return OSWRAP_FALSE;
    return AndroidClipboardSetUtf8( str, (UInt32) strlen( str ) ) ? OSWRAP_TRUE : OSWRAP_FALSE;

    #else /* GUCEF_MSWIN_BUILD */

    return OSWRAP_FALSE;

    #endif /* OS WRAPPING */
}

/*--------------------------------------------------------------------------*/

/**
 *      Function that attempts to retrieve a string from the O/S clipboard
 *      If this functionality is not implemented for you O/S or if it fails then
 *      OSWRAP_FALSE will be returned. Otherwise OSWRAP_TRUE will be returned.
 *      It is assumed that dest has points to size number of allocated bytes.
 *      The actual number of bytes written into the destination buffer is
 *      written into wbytes. If you wish to retrieve all text on the clipboard
 *      you might want to continue calling this function as long as wbytes
 *      equals size. Do note that any other proccess can empty the clipboard
 *      in between calls.
 */
OSWRAP_BOOLINT
StringFromClipboard( char *dest     ,
                     UInt32 size    ,
                     UInt32 *wbytes )
{
        #ifdef GUCEF_MSWIN_BUILD

        HWND whandle = GetCurrentHWND();
        HGLOBAL hglb;
        UInt32 success = OSWRAP_FALSE;

        #ifdef SDL_SUPPORT

        SDL_SysWMinfo winfo;

        #endif /* SDL_SUPPORT */

        if ( IsClipboardFormatAvailable( CF_TEXT ) )
        {
                /*
                 *      Open the clipboard with the current task as the owner
                 */
                if ( !OpenClipboard( whandle ) ) return OSWRAP_FALSE;

                /*
                 *      Get a pointer to the data using the global handle we will
                 *      obtain if possible. Then copy the data pointed to by the handle
                 *      into the buffer provided by the user
                 */
                hglb = GetClipboardData( CF_TEXT );
                if ( hglb != GUCEF_NULL )
                {
                        LPTSTR lptstr = (LPTSTR) GlobalLock( hglb );
                        if ( lptstr != GUCEF_NULL )
                        {
                                UInt32 offset = *wbytes;
                                UInt32 dsize = (UInt32) strlen( lptstr );
                                if ( dsize > offset )
                                {
                                        dsize -= offset;
                                        if ( dsize > size-1 ) dsize = size-1;
                                        strncpy( dest, lptstr+offset, dsize );
                                        *wbytes += dsize;

                                        success = OSWRAP_TRUE;
                                }
                                GlobalUnlock( hglb );
                        }
                        else
                        {
                                *wbytes = 0;
                        }
                }

                /*
                 *      Close the clipboard so that other tasks have access again
                 */
                CloseClipboard();

                return success;
        }
        return OSWRAP_FALSE;

        #elif defined( GUCEF_LINUX_BUILD ) && !defined( GUCEF_LOADER_BUILD_MODULE )

        // Same semantics as above: *wbytes is the offset on entry, at most size-1 bytes are copied, dest is terminated
        if ( GUCEF_NULL == dest || GUCEF_NULL == wbytes || size < 2 )
            return OSWRAP_FALSE;

        CDynamicBuffer text;
        if ( !CX11Clipboard::Instance()->GetUtf8Text( text ) )
            return OSWRAP_FALSE;

        UInt32 offset = *wbytes;
        UInt32 textSize = text.GetDataSize();
        if ( textSize <= offset )
            return OSWRAP_FALSE;

        UInt32 copySize = textSize - offset;
        if ( copySize > size-1 )
            copySize = size-1;
        memcpy( dest, static_cast< const char* >( text.GetConstBufferPtr() ) + offset, copySize );
        dest[ copySize ] = '\0';
        *wbytes += copySize;
        return OSWRAP_TRUE;

        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) && !defined( GUCEF_LOADER_BUILD_MODULE )

        // Same semantics as above: *wbytes is the offset on entry, at most size-1 bytes are copied, dest is terminated
        if ( GUCEF_NULL == dest || GUCEF_NULL == wbytes || size < 2 )
            return OSWRAP_FALSE;

        UInt32 written = 0;
        if ( !MacClipboardGetUtf8( dest, size, *wbytes, written ) )
            return OSWRAP_FALSE;
        *wbytes += written;
        return OSWRAP_TRUE;

        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) && !defined( GUCEF_LOADER_BUILD_MODULE )

        // Same semantics as above: *wbytes is the offset on entry, at most size-1 bytes are copied, dest is terminated
        if ( GUCEF_NULL == dest || GUCEF_NULL == wbytes || size < 2 )
            return OSWRAP_FALSE;

        UInt32 written = 0;
        if ( !AndroidClipboardGetUtf8( dest, size, *wbytes, written ) )
            return OSWRAP_FALSE;
        *wbytes += written;
        return OSWRAP_TRUE;

        #else /* GUCEF_MSWIN_BUILD */

        return OSWRAP_FALSE;

        #endif /* OS WRAPPING */
}

/*--------------------------------------------------------------------------*/

OSWRAP_BOOLINT
GUCEFSetEnv( const char* key   ,
             const char* value )
{GUCEF_TRACE;

    #ifdef GUCEF_MSWIN_BUILD

    UInt32 retval;
    char* envstr = (char*) malloc( strlen( key ) + strlen( value )+2 );
    sprintf( envstr, "%s=%s", key, value );
    retval = _putenv( envstr );
    free( envstr );
    return retval == 0;

    #else

    // Emscripten has an environment as well, in node it can be the one of the host
    return setenv( key, value, 1 ) == 0;

    #endif
}

/*--------------------------------------------------------------------------*/

const char*
GUCEFGetEnv( const char* key )
{GUCEF_TRACE;

    return getenv( key );
}

/*--------------------------------------------------------------------------*/

UInt32
GUCEFGetTickCount( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    return GetTickCount();

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    #if 1
    struct timespec now;
    clock_gettime( CLOCK_MONOTONIC, &now );
    return (UInt32) ( now.tv_sec*1000000000LL + now.tv_nsec );
    #else
    struct tms timeStorage;
    return (UInt32) times( &timeStorage );
    #endif

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    /* milliseconds on the monotonic clock, as GetTickCount() on Windows */
    struct timespec now;
    clock_gettime( CLOCK_MONOTONIC, &now );
    return (UInt32) ( ( (UInt64) now.tv_sec * 1000ULL ) + ( (UInt64) now.tv_nsec / 1000000ULL ) );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    return static_cast<UInt32>(emscripten_get_now());

    #else
    #error unsupported platform
    #endif
}

/*--------------------------------------------------------------------------*/

void
ShowErrorMessage( const char* message     ,
                  const char* description )
{GUCEF_TRACE;

    #ifdef GUCEF_MSWIN_BUILD
    if ( !IsRunningAsService() )
    {
        MessageBox( GetCurrentHWND()                    ,
                    description                         ,
                    message                             ,
                    MB_OK | MB_ICONERROR | MB_TASKMODAL );
    }
    else
    {
        fprintf( stderr, "%s : %s\n", message, description );
    }
    #else
    fprintf( stderr, "%s : %s\n", message, description );
    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
GetCPUCountPerPackage( void )
{GUCEF_TRACE;

    /* Number of Logical Cores per Physical Processor */
    UInt32 coreCount = 1;


//::GetLogicalProcessorInformationEx


    /* Initialize to 1 to support older processors. */
    #if ( ( GUCEF_COMPILER == GUCEF_COMPILER_MSVC ) && ( GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_X86 ) )
    _asm
    {
        mov		eax, 1
        cpuid
        /* Test for HTT bit */
        test	edx, 0x10000000
        jz		Unp
        /* Multi-core or Hyperthreading supported...
        // Read the "# of Logical Processors per Physical Processor" field: */
        mov		eax, ebx
        and		eax, 0x00FF0000 /* Mask the "logical core counter" byte */
        shr		eax, 16 // Shift byte to be least-significant
        mov		coreCount, eax
        /* Uniprocessor (i.e. Pentium III or any AMD CPU excluding their new
        dual-core A64)  */
        Unp:
        /* coreCount will contain 1. */
    }
    #endif

    return coreCount;
}

/*--------------------------------------------------------------------------*/

UInt32
GetPhysicalCPUCount( void )
{GUCEF_TRACE;

    return GetLogicalCPUCount() / GetCPUCountPerPackage();
}

/*--------------------------------------------------------------------------*/

UInt32
GetLogicalCPUCount( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    SYSTEM_INFO systemInfo;
    ::GetSystemInfo( &systemInfo );
    return systemInfo.dwNumberOfProcessors;
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    return (UInt32) ::sysconf( _SC_NPROCESSORS_ONLN );
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    return emscripten_num_logical_cores();
    #else
    return 1;
    #endif
}

/*--------------------------------------------------------------------------*/

#if defined( GUCEF_CORE_CPUID_MSVC ) || defined( GUCEF_CORE_CPUID_GNUC )

/** cpuid of 'leaf' / 'subleaf' into eax, ebx, ecx, edx; zeros when the leaf is above the highest one of its range */
static void
CpuIdQuery( UInt32 leaf, UInt32 subleaf, UInt32 regs[ 4 ] )
{
    regs[ 0 ] = regs[ 1 ] = regs[ 2 ] = regs[ 3 ] = 0;

    #if defined( GUCEF_CORE_CPUID_MSVC )

    int info[ 4 ] = { 0, 0, 0, 0 };
    __cpuidex( info, (int) ( leaf & 0x80000000 ), 0 );
    if ( (UInt32) info[ 0 ] < leaf )
        return;
    __cpuidex( info, (int) leaf, (int) subleaf );
    regs[ 0 ] = (UInt32) info[ 0 ]; regs[ 1 ] = (UInt32) info[ 1 ]; regs[ 2 ] = (UInt32) info[ 2 ]; regs[ 3 ] = (UInt32) info[ 3 ];

    #else

    if ( __get_cpuid_max( leaf & 0x80000000, GUCEF_NULL ) < leaf )
        return;
    unsigned int a = 0, b = 0, c = 0, d = 0;
    __cpuid_count( leaf, subleaf, a, b, c, d );
    regs[ 0 ] = a; regs[ 1 ] = b; regs[ 2 ] = c; regs[ 3 ] = d;

    #endif
}

/*--------------------------------------------------------------------------*/

/** XCR0, the register state the operating system saves; only call when cpuid reports OSXSAVE */
static UInt64
CpuReadXcr0( void )
{
    #if defined( GUCEF_CORE_CPUID_MSVC )
    return (UInt64) _xgetbv( 0 );
    #else
    UInt32 eax = 0, edx = 0;
    __asm__ __volatile__( "xgetbv" : "=a" ( eax ), "=d" ( edx ) : "c" ( 0 ) );
    return ( (UInt64) edx << 32 ) | eax;
    #endif
}

#endif /* GUCEF_CORE_CPUID_MSVC || GUCEF_CORE_CPUID_GNUC ? */

/*--------------------------------------------------------------------------*/

UInt64
GetCpuIsaFeatures( void )
{
    UInt64 features = 0;

    #if defined( GUCEF_CORE_CPUID_MSVC ) || defined( GUCEF_CORE_CPUID_GNUC )

    UInt32 leaf1[ 4 ];
    UInt32 leaf7[ 4 ];
    UInt32 extended1[ 4 ];
    CpuIdQuery( 1, 0, leaf1 );
    CpuIdQuery( 7, 0, leaf7 );
    CpuIdQuery( 0x80000001, 0, extended1 );
    const UInt32 ecx1 = leaf1[ 2 ];
    const UInt32 edx1 = leaf1[ 3 ];
    const UInt32 ebx7 = leaf7[ 1 ];

    if ( 0 != ( edx1 & ( 1u << 26 ) ) ) features |= GUCEF_CPU_ISA_SSE2;
    if ( 0 != ( ecx1 & ( 1u << 0 ) ) )  features |= GUCEF_CPU_ISA_SSE3;
    if ( 0 != ( ecx1 & ( 1u << 9 ) ) )  features |= GUCEF_CPU_ISA_SSSE3;
    if ( 0 != ( ecx1 & ( 1u << 19 ) ) ) features |= GUCEF_CPU_ISA_SSE41;
    if ( 0 != ( ecx1 & ( 1u << 20 ) ) ) features |= GUCEF_CPU_ISA_SSE42;
    if ( 0 != ( ecx1 & ( 1u << 23 ) ) ) features |= GUCEF_CPU_ISA_POPCNT;
    if ( 0 != ( ebx7 & ( 1u << 3 ) ) )  features |= GUCEF_CPU_ISA_BMI1;
    if ( 0 != ( ebx7 & ( 1u << 8 ) ) )  features |= GUCEF_CPU_ISA_BMI2;
    if ( 0 != ( extended1[ 2 ] & ( 1u << 5 ) ) ) features |= GUCEF_CPU_ISA_LZCNT;

    // The AVX family needs the operating system to save the YMM state (XCR0 bits 1 and 2), AVX-512 also the
    // opmask and ZMM state (XCR0 bits 5 to 7)
    const bool osXsave = 0 != ( ecx1 & ( 1u << 27 ) );
    const UInt64 xcr0 = osXsave ? CpuReadXcr0() : 0;
    const bool osAvx = 0x06 == ( xcr0 & 0x06 );
    const bool osAvx512 = osAvx && 0xE0 == ( xcr0 & 0xE0 );
    if ( osAvx && 0 != ( ecx1 & ( 1u << 28 ) ) )
    {
        features |= GUCEF_CPU_ISA_AVX;
        if ( 0 != ( ebx7 & ( 1u << 5 ) ) )  features |= GUCEF_CPU_ISA_AVX2;
        if ( 0 != ( ecx1 & ( 1u << 12 ) ) ) features |= GUCEF_CPU_ISA_FMA3;
        if ( 0 != ( ecx1 & ( 1u << 29 ) ) ) features |= GUCEF_CPU_ISA_F16C;
        if ( osAvx512 && 0 != ( ebx7 & ( 1u << 16 ) ) ) features |= GUCEF_CPU_ISA_AVX512F;
    }

    #elif defined( __aarch64__ ) || defined( _M_ARM64 )

    // NEON (Advanced SIMD) is architectural on AArch64; the optional extensions are detected by a later package
    features |= GUCEF_CPU_ISA_NEON;

    #elif defined( __ARM_NEON ) || defined( __ARM_NEON__ )

    // ARMv7 builds that target NEON only run on CPUs with NEON
    features |= GUCEF_CPU_ISA_NEON;

    #elif defined( __wasm_simd128__ )

    features |= GUCEF_CPU_ISA_WASM_SIMD128;

    #endif

    return features;
}

/*--------------------------------------------------------------------------*/

const char*
GetCpuIsaFeatureName( UInt64 singleFeature )
{
    switch ( singleFeature )
    {
        case GUCEF_CPU_ISA_SSE2: return "SSE2";
        case GUCEF_CPU_ISA_SSE3: return "SSE3";
        case GUCEF_CPU_ISA_SSSE3: return "SSSE3";
        case GUCEF_CPU_ISA_SSE41: return "SSE4.1";
        case GUCEF_CPU_ISA_SSE42: return "SSE4.2";
        case GUCEF_CPU_ISA_POPCNT: return "POPCNT";
        case GUCEF_CPU_ISA_AVX: return "AVX";
        case GUCEF_CPU_ISA_AVX2: return "AVX2";
        case GUCEF_CPU_ISA_FMA3: return "FMA3";
        case GUCEF_CPU_ISA_F16C: return "F16C";
        case GUCEF_CPU_ISA_BMI1: return "BMI1";
        case GUCEF_CPU_ISA_BMI2: return "BMI2";
        case GUCEF_CPU_ISA_LZCNT: return "LZCNT";
        case GUCEF_CPU_ISA_AVX512F: return "AVX512F";
        case GUCEF_CPU_ISA_NEON: return "NEON";
        case GUCEF_CPU_ISA_ARM_FP16: return "ARM_FP16";
        case GUCEF_CPU_ISA_ARM_DOTPROD: return "ARM_DOTPROD";
        case GUCEF_CPU_ISA_SVE: return "SVE";
        case GUCEF_CPU_ISA_WASM_SIMD128: return "WASM_SIMD128";
        default: return GUCEF_NULL;
    }
}

/*--------------------------------------------------------------------------*/

OSWRAP_BOOLINT
GetProcessList( TProcessId** processList ,
                UInt32* processCount     )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL == processCount || GUCEF_NULL == processList )
        return OSWRAP_FALSE;

    // Just call the C++ implementation and convert the result for C
    *processList = GUCEF_NULL;
    *processCount = 0;
    TProcessIdVector procIds;
    if ( GetProcessList( procIds ) )
    {
        // never ask for 0 bytes: that may give a null pointer which is indistinguishable from failure
        const size_t count = procIds.size();
        *processList = (TProcessId*) calloc( count > 0 ? count : 1, sizeof(TProcessId) );
        if ( GUCEF_NULL != *processList )
        {
            for ( size_t i=0; i<count; ++i )
                (*processList)[ i ] = procIds[ i ];
            *processCount = (UInt32) count;
            return OSWRAP_TRUE;
        }
    }

    #endif

    return OSWRAP_FALSE;
}

/*--------------------------------------------------------------------------*/

void
FreeProcessList( TProcessId* processList )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL != processList )
        free( processList );

    #endif
}

/*--------------------------------------------------------------------------*/

TProcessId
GetProcessIdAtIndex( TProcessId* processList ,
                     UInt32 index            )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL != processList )
        return processList[ index ];

    #endif

    return 0;
}

/*--------------------------------------------------------------------------*/

OSWRAP_BOOLINT
CheckOnProcessAliveStatus( TProcessId pid, OSWRAP_BOOLINT* status )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL != status )
    {
        // Just call the C++ implementation
        bool isAlive = false;
        if ( CheckOnProcessAliveStatus( pid, isAlive ) )
        {
            *status = isAlive ? OSWRAP_TRUE : OSWRAP_FALSE;
            return OSWRAP_TRUE;
        }
    }

    #endif

    return OSWRAP_FALSE;
}

/*--------------------------------------------------------------------------*/

UInt32
GetProcessMemoryUsage( TProcessId pid                          ,
                       TProcessMemoryUsageInfo* memUseInfo     ,
                       TProcessMemoryUsageInfo* prevMemUseInfo )
{GUCEF_TRACE;

    if ( GUCEF_NULL == memUseInfo )
        return OSWRAP_FALSE;

    memset( memUseInfo, 0, sizeof(TProcessMemoryUsageInfo) );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE hProcess = ::OpenProcess(  PROCESS_QUERY_INFORMATION | PROCESS_VM_READ,
                                      FALSE,
                                      pid );
    if ( GUCEF_NULL == hProcess )
        return OSWRAP_FALSE;

    PROCESS_MEMORY_COUNTERS pmc;
    if ( ::GetProcessMemoryInfo( hProcess, &pmc, sizeof(pmc) ) )
    {
        memUseInfo->pageFaultCount = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.PageFaultCount;
        memUseInfo->pageFileUsageInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.PagefileUsage;
        memUseInfo->peakPageFileUsageInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.PeakPagefileUsage;
        memUseInfo->peakWorkingSetSizeInBytes  = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.PeakWorkingSetSize;
        //memUseInfo->quotaNonPagedPoolUsageInBytes  = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.QuotaNonPagedPoolUsage;
        //memUseInfo->quotaPagedPoolUsageInBytes  = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.QuotaPagedPoolUsage;
        //memUseInfo->quotaPeakNonPagedPoolUsageInBytes  = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.QuotaPeakNonPagedPoolUsage;
        //memUseInfo->quotaPeakPagedPoolUsageInBytes  = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.QuotaPeakPagedPoolUsage;
        memUseInfo->workingSetSizeInBytes  = (TProcessMemoryUsageInfo::TProcMemStatInt) pmc.WorkingSetSize;

        ::CloseHandle( hProcess );
        return OSWRAP_TRUE;
    }

    ::CloseHandle( hProcess );
    return OSWRAP_FALSE;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // pageFaultCountInBytes is available from stat
    //          /proc/<pid>/stat
    LinuxProcStatParser procStatParser;
    if ( procStatParser.Parse( pid ) )
    {
        memUseInfo->pageFaultCount = (TProcessMemoryUsageInfo::TProcMemStatInt) ( procStatParser.minflt + procStatParser.majflt );
    }
    else
    {
        memUseInfo->pageFaultCount = 0;
    }

    // Try to get the other stats from /proc/<pid>/status
    CLinuxProcStatusParser procStatusParser;
    if ( procStatusParser.Parse( pid ) )
    {
        memUseInfo->pageFileUsageInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) procStatusParser.vmSwap;
        memUseInfo->peakWorkingSetSizeInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) procStatusParser.vmHWM;
        memUseInfo->workingSetSizeInBytes  = (TProcessMemoryUsageInfo::TProcMemStatInt) procStatusParser.vmRSS;

        // peakPageFileUsageInBytes is not available
        // we will have no monitor it ourselves through retention of the last vmSwap value and repeated invocation of this function
        // Note that this is merely an approximation over time but its the best we can do on Linux
        if ( GUCEF_NULL != prevMemUseInfo )
        {
            if ( procStatusParser.vmSwap > prevMemUseInfo->peakPageFileUsageInBytes )
                memUseInfo->peakPageFileUsageInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) procStatusParser.vmSwap;
            else
                memUseInfo->peakPageFileUsageInBytes = prevMemUseInfo->peakPageFileUsageInBytes;
        }
        return OSWRAP_TRUE;
    }
    else
    {
        // Try to use /proc/<pid>/statm instead. Note that it doesn't have the same level of detail
        // we will be missing some stats
        CLinuxProcStatmParser procStatmParser;
        if ( procStatmParser.Parse( pid ) )
        {
            long sizeOfPageInBytes = ::sysconf( _SC_PAGESIZE );

            if ( 0 != procStatmParser.dirty ) // <- always 0 in later Linux versions, will only work on old Linux kernels
                memUseInfo->pageFaultCount = (TProcessMemoryUsageInfo::TProcMemStatInt) procStatmParser.dirty * sizeOfPageInBytes;
            memUseInfo->pageFileUsageInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) procStatmParser.shared * sizeOfPageInBytes;
            memUseInfo->workingSetSizeInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) procStatmParser.resident * sizeOfPageInBytes;

            return OSWRAP_TRUE;
        }

        return OSWRAP_FALSE;
    }

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // The resident size and the page faults come from the task info of the process, what the process has
    // 'on paper' (its footprint, which includes the memory that was compressed or swapped out) from its resource usage
    struct proc_taskinfo taskInfo;
    if ( !GetMacProcTaskInfo( pid, taskInfo ) )
        return OSWRAP_FALSE;

    memUseInfo->workingSetSizeInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) taskInfo.pti_resident_size;
    memUseInfo->pageFaultCount = (TProcessMemoryUsageInfo::TProcMemStatInt) taskInfo.pti_faults;

    // the part of the footprint that is not resident is what lives in the compressor or in swap: the closest there is to a page file usage
    rusage_info_v4 resourceUsage;
    memset( &resourceUsage, 0, sizeof(resourceUsage) );
    if ( 0 == ::proc_pid_rusage( pid, RUSAGE_INFO_V4, (rusage_info_t*) &resourceUsage ) )
    {
        if ( resourceUsage.ri_phys_footprint > taskInfo.pti_resident_size )
            memUseInfo->pageFileUsageInBytes = (TProcessMemoryUsageInfo::TProcMemStatInt) ( resourceUsage.ri_phys_footprint - taskInfo.pti_resident_size );
    }

    // There is no peak working set or peak page file usage to ask for per process: we keep track of them
    // using the previous invocation's information, as we do on Linux. This is an approximation over time.
    memUseInfo->peakWorkingSetSizeInBytes = memUseInfo->workingSetSizeInBytes;
    memUseInfo->peakPageFileUsageInBytes = memUseInfo->pageFileUsageInBytes;
    if ( GUCEF_NULL != prevMemUseInfo )
    {
        if ( prevMemUseInfo->peakWorkingSetSizeInBytes > memUseInfo->peakWorkingSetSizeInBytes )
            memUseInfo->peakWorkingSetSizeInBytes = prevMemUseInfo->peakWorkingSetSizeInBytes;
        if ( prevMemUseInfo->peakPageFileUsageInBytes > memUseInfo->peakPageFileUsageInBytes )
            memUseInfo->peakPageFileUsageInBytes = prevMemUseInfo->peakPageFileUsageInBytes;
    }
    return OSWRAP_TRUE;

    #else

    return OSWRAP_FALSE;

    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
GetGlobalMemoryUsage( TGlobalMemoryUsageInfo* memUseInfo )
{GUCEF_TRACE;

    if ( GUCEF_NULL == memUseInfo )
        return OSWRAP_FALSE;

    memset( memUseInfo, 0, sizeof(TGlobalMemoryUsageInfo) );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ::MEMORYSTATUSEX statex;
    statex.dwLength = sizeof(statex);
    if ( 0 != ::GlobalMemoryStatusEx( &statex ) )
    {
        memUseInfo->memoryLoadPercentage = (UInt8) statex.dwMemoryLoad;
        memUseInfo->totalPhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) statex.ullTotalPhys;
        memUseInfo->availablePhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) statex.ullAvailPhys;
        memUseInfo->totalPageFileSizeInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) statex.ullTotalPageFile;
        memUseInfo->availablePageFileSizeInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) statex.ullAvailPageFile;
        memUseInfo->totalVirtualMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) statex.ullTotalVirtual;
        memUseInfo->availableVirtualMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) statex.ullAvailVirtual;
        memUseInfo->availExtendedVirtualMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) statex.ullAvailExtendedVirtual;

        return OSWRAP_TRUE;
    }
    else
    {
        return OSWRAP_FALSE;
    }

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // VERBIAGE WARNING:
    //
    // Note that Linux considers memory that is used, but can be made available, as 'Available'
    // Free memory is memory that is not used for any purpose at all including sneaky caching
    // Hence from an application perspective, trying to guard against 'running out of memory' the
    // value you care about on Linux is 'available' memory.
    // The excess bytes of free > available is what Linux uses for things like system managed buffers and disk caches

    #if 1

    struct sysinfo info;
    if ( -1 != ::sysinfo( &info ) )
    {
        memUseInfo->totalPhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( info.totalram * info.mem_unit );
        memUseInfo->availablePhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( ( info.freeram + info.bufferram + info.sharedram ) * info.mem_unit );
        memUseInfo->memoryLoadPercentage = (UInt8) ( 100 - ( memUseInfo->availablePhysicalMemoryInBytes / ( 0.01 * memUseInfo->totalPhysicalMemoryInBytes ) ) );
        memUseInfo->totalPageFileSizeInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( info.totalswap * info.mem_unit );
        memUseInfo->availablePageFileSizeInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( info.freeswap * info.mem_unit );
        memUseInfo->totalVirtualMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( (info.totalram + info.totalswap) * info.mem_unit );
        memUseInfo->availableVirtualMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( info.freeram * info.mem_unit );
        memUseInfo->availExtendedVirtualMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( (info.freeram + info.freeswap) * info.mem_unit );

        return OSWRAP_TRUE;
    }
    return OSWRAP_FALSE;

    #else

    CString memInfo;
    if ( LoadTextFileAsString( "/proc/meminfo", memInfo, true, "\n" ) )
    {
        memInfo = memInfo.CompactRepeatingChar( ' ' );
        memInfo = memInfo.ReplaceSubstr( " kB", CString::Empty );
        CString::StringVector memInfoItems = memInfo.ParseElements( '\n', false );

        TGlobalMemoryUsageInfo::TMemStatInt usedVirtualMemoryInBytes = 0;
        CString::StringVector::iterator i = memInfoItems.begin();
        while ( i != memInfoItems.end() )
        {
            // Note: these values are not in kB but in KiB contrary to what the manual and the file says
            //       hence factor 1024 applies not 1000

            const CString& memInfoEntry = (*i);
            if ( 0 == memInfoEntry.HasSubstr( "MemTotal:", 0, true ) )
            {
                CString nrStr = memInfoEntry.SubstrToIndex( 10, false );
                memUseInfo->totalPhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( StringToUInt64( nrStr, 0 ) * 1024 );
            }
            else  /*  We dont currently have a place to store free vs available
            if ( 0 == memInfoEntry.HasSubstr( "MemFree:", 0, true ) )
            {
                CString nrStr = memInfoEntry.SubstrToIndex( 9, false );
                memUseInfo->freePhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( StringToUInt64( nrStr, 0 ) * 1024 );
            }
            else  */
            if ( 0 == memInfoEntry.HasSubstr( "MemAvailable:", 0, true ) )
            {
                // MemAvailable = MemFree + Buffers + Cached
                CString nrStr = memInfoEntry.SubstrToIndex( 14, false );
                memUseInfo->availablePhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( StringToUInt64( nrStr, 0 ) * 1024 );
            }
            else
            if ( 0 == memInfoEntry.HasSubstr( "SwapTotal:", 0, true ) )
            {
                CString nrStr = memInfoEntry.SubstrToIndex( 11, false );
                memUseInfo->totalPageFileSizeInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( StringToUInt64( nrStr, 0 ) * 1024 );
            }
            else
            if ( 0 == memInfoEntry.HasSubstr( "SwapFree:", 0, true ) )
            {
                CString nrStr = memInfoEntry.SubstrToIndex( 10, false );
                memUseInfo->availablePageFileSizeInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( StringToUInt64( nrStr, 0 ) * 1024 );
            }
            else
            if ( 0 == memInfoEntry.HasSubstr( "VmallocTotal:", 0, true ) )
            {
                CString nrStr = memInfoEntry.SubstrToIndex( 14, false );
                memUseInfo->totalVirtualMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( StringToUInt64( nrStr, 0 ) * 1024 );
            }
            else
            if ( 0 == memInfoEntry.HasSubstr( "VmallocUsed:", 0, true ) )
            {
                CString nrStr = memInfoEntry.SubstrToIndex( 13, false );
                usedVirtualMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) ( StringToUInt64( nrStr, 0 ) * 1024 );
            }

            ++i;
        }

        if ( memUseInfo->totalVirtualMemoryInBytes > usedVirtualMemoryInBytes )
            memUseInfo->availableVirtualMemoryInBytes = memUseInfo->totalVirtualMemoryInBytes - usedVirtualMemoryInBytes;
        memUseInfo->memoryLoadPercentage = (UInt8) ( 100 - ( memUseInfo->availablePhysicalMemoryInBytes / ( 0.01 * memUseInfo->totalPhysicalMemoryInBytes ) ) );

        return OSWRAP_TRUE;
    }

    return OSWRAP_FALSE;

    #endif // alternate implementation

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // 'Available' is what an application can get without the system having to page anything out: the free memory
    // plus what the system holds for caching only and can hand out again right away (see the Linux verbiage above)
    UInt64 totalPhysicalMemory = 0;
    size_t sizeOfValue = sizeof( totalPhysicalMemory );
    if ( 0 != ::sysctlbyname( "hw.memsize", &totalPhysicalMemory, &sizeOfValue, GUCEF_NULL, 0 ) || 0 == totalPhysicalMemory )
        return OSWRAP_FALSE;

    vm_statistics64_data_t vmStats;
    mach_msg_type_number_t vmStatsCount = HOST_VM_INFO64_COUNT;
    if ( KERN_SUCCESS != ::host_statistics64( ::mach_host_self(), HOST_VM_INFO64, (host_info64_t) &vmStats, &vmStatsCount ) )
        return OSWRAP_FALSE;

    vm_size_t pageSize = 0;
    if ( KERN_SUCCESS != ::host_page_size( ::mach_host_self(), &pageSize ) || 0 == pageSize )
        pageSize = (vm_size_t) ::sysconf( _SC_PAGESIZE );

    const UInt64 availablePages = (UInt64) vmStats.free_count + (UInt64) vmStats.inactive_count + (UInt64) vmStats.speculative_count + (UInt64) vmStats.purgeable_count;
    memUseInfo->totalPhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) totalPhysicalMemory;
    memUseInfo->availablePhysicalMemoryInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) GUCEF_SMALLEST( availablePages * (UInt64) pageSize, totalPhysicalMemory );
    memUseInfo->memoryLoadPercentage = (UInt8) ( 100 - ( memUseInfo->availablePhysicalMemoryInBytes / ( 0.01 * memUseInfo->totalPhysicalMemoryInBytes ) ) );

    // swap is the page file of this platform
    struct xsw_usage swapUsage;
    sizeOfValue = sizeof( swapUsage );
    memset( &swapUsage, 0, sizeof( swapUsage ) );
    if ( 0 == ::sysctlbyname( "vm.swapusage", &swapUsage, &sizeOfValue, GUCEF_NULL, 0 ) )
    {
        memUseInfo->totalPageFileSizeInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) swapUsage.xsu_total;
        memUseInfo->availablePageFileSizeInBytes = (TGlobalMemoryUsageInfo::TMemStatInt) swapUsage.xsu_avail;
    }

    memUseInfo->totalVirtualMemoryInBytes = memUseInfo->totalPhysicalMemoryInBytes + memUseInfo->totalPageFileSizeInBytes;
    memUseInfo->availableVirtualMemoryInBytes = memUseInfo->availablePhysicalMemoryInBytes;
    memUseInfo->availExtendedVirtualMemoryInBytes = memUseInfo->availablePhysicalMemoryInBytes + memUseInfo->availablePageFileSizeInBytes;
    return OSWRAP_TRUE;

    #else

    return OSWRAP_FALSE;

    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
GetExeNameForProcessId( TProcessId pid         ,
                        char* outNameBuffer    ,
                        UInt32 nameBufferSize  ,
                        UInt32* usedBufferSize )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL == outNameBuffer || GUCEF_NULL == usedBufferSize )
        return OSWRAP_FALSE;

    // Just call the C++ implementation
    CString outStr;
    if ( GetExeNameForProcessId( pid, outStr ) )
    {
        size_t nrOfBytes = (size_t) GUCEF_SMALLEST( nameBufferSize, outStr.ByteSize() );
        char* srcStr = outStr.C_String();
        if ( GUCEF_NULL != srcStr && nrOfBytes > 0 )
        {
            memcpy( outNameBuffer, srcStr, nrOfBytes );
            srcStr[ nrOfBytes-1 ] = '\0'; // Guarantee a null terminator
        }

        *usedBufferSize = 0;
        return OSWRAP_TRUE;
    }

    #endif

    return OSWRAP_FALSE;
}

/*--------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

Int64
GetFiletimeDelta( LPFILETIME a, LPFILETIME b )
{GUCEF_TRACE;

    ULARGE_INTEGER converterStructA;
    converterStructA.HighPart = a->dwHighDateTime;
    converterStructA.LowPart = a->dwLowDateTime;

    ULARGE_INTEGER converterStructB;
    converterStructB.HighPart = b->dwHighDateTime;
    converterStructB.LowPart = b->dwLowDateTime;

    return converterStructA.QuadPart - converterStructB.QuadPart;
}

/*--------------------------------------------------------------------------*/

Int64
GetFiletimeAsUInt64( LPFILETIME a )
{GUCEF_TRACE;

    ULARGE_INTEGER converterStructA;
    converterStructA.HighPart = a->dwHighDateTime;
    converterStructA.LowPart = a->dwLowDateTime;
    return converterStructA.QuadPart;
}

/*--------------------------------------------------------------------------*/

Int64
GetDurationSinceFiletimeInMs( LPFILETIME since )
{GUCEF_TRACE;

    if ( GUCEF_NULL == since )
        return 0;

    FILETIME systemNowTime;
    ::GetSystemTimeAsFileTime( &systemNowTime );

    Int64 timeDeltaInHundredNanoSecs = GetFiletimeDelta( &systemNowTime, since );

    // 100 nanoseconds is 0.0001 ms
    // so we need to divide by 10000
    return (Int64) ( timeDeltaInHundredNanoSecs / 10000 );
}

#endif

/*--------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

bool
GetProcUptimeAndThreads( pid_t pid, UInt64* uptimeInMs, UInt32* nrOfThreads )
{GUCEF_TRACE;

    if ( GUCEF_NULL == uptimeInMs || GUCEF_NULL == nrOfThreads )
        return false;
    *uptimeInMs = 0;
    *nrOfThreads = 0;

    LinuxProcStatParser statParser;
    if ( statParser.Parse( pid ) )
    {
        *nrOfThreads = static_cast< UInt32 >( statParser.num_threads );

        // R  Running
        // S  Sleeping in an interruptible wait
        // D  Waiting in uninterruptible disk sleep
        // Z  Zombie
        // T  Stopped (on a signal) or (before Linux 2.6.33)
        //    trace stopped
        // t  Tracing stop (Linux 2.6.33 onward)
        // W  Paging (only before Linux 2.6.0)
        // X  Dead (from Linux 2.6.0 onward)
        // x  Dead (Linux 2.6.33 to 3.13 only)
        // K  Wakekill (Linux 2.6.33 to 3.13 only)
        // W  Waking (Linux 2.6.33 to 3.13 only)
        // P  Parked (Linux 3.9 to 3.13 only)
        switch ( statParser.state )
        {
            case 'Z':
            case 'X':
            case 'x':
            {
                // Since the proc is dead the uptime should be 0
                return true;
            }
        }

        // The proc appears by all indications still alive
        // we now get the actual uptime
        char procStatPath[ 24 ];
        sprintf( procStatPath, "/proc/%d", pid );
        struct stat statBuffer;
        if ( 0 != ::stat( procStatPath, &statBuffer ) )
        {
            // Proc probaby died while executing this code
            return false;
        }

        time_t nowTime = ::time( GUCEF_NULL );
        *uptimeInMs = ( ( nowTime - statBuffer.st_mtim.tv_sec ) * 1000 ) + ( statBuffer.st_mtim.tv_nsec / 100000000 );
        return true;
    }

    return false;
}

/*--------------------------------------------------------------------------*/

/*

Table 1-3: Contents of the stat files (as of 2.6.22-rc3)

 Field          Content
  pid           process id
  tcomm         filename of the executable
  state         state (R is running, S is sleeping, D is sleeping in an
                uninterruptible wait, Z is zombie, T is traced or stopped)
  ppid          process id of the parent process
  pgrp          pgrp of the process
  sid           session id
  tty_nr        tty the process uses
  tty_pgrp      pgrp of the tty
  flags         task flags
  min_flt       number of minor faults
  cmin_flt      number of minor faults with child's
  maj_flt       number of major faults
  cmaj_flt      number of major faults with child's
  utime         user mode jiffies
  stime         kernel mode jiffies
  cutime        user mode jiffies with child's
  cstime        kernel mode jiffies with child's
*/

bool
GetProcJiffies( pid_t pid, UInt64* userModeJiffies, UInt64* kernelModeJiffies )
{GUCEF_TRACE;

    if ( GUCEF_NULL == userModeJiffies || GUCEF_NULL == kernelModeJiffies )
        return false;

    LinuxProcStatParser statParser;
    if ( statParser.Parse( pid ) )
    {
        *userModeJiffies = static_cast< UInt64 >( statParser.utime );
        *kernelModeJiffies = static_cast< UInt64 >( statParser.stime );
        return true;
    }
    return false;
}

/*--------------------------------------------------------------------------*/

bool
GetGlobalJiffies( UInt64* totalJiffies )
{GUCEF_TRACE;

    if ( GUCEF_NULL == totalJiffies )
        return false;

    FILE* fp = GUCEF_NULL;
    if ( ( fp = ::fopen( "/proc/stat", "r" ) ) == GUCEF_NULL )
        return false;

    char cpuLine[ 1024 ];
    int eRead = ::fscanf( fp, "%*s %[^\n]", cpuLine );
    if ( eRead != 1 )
    {
        fclose( fp );
        return false;
    }
    fclose( fp );

    Int64 allJiffies = 0;
    Int64 moreJiffies = 0;
    const char* cpuLineOffset = cpuLine;
    while ( *cpuLineOffset != '\0' && ::sscanf( cpuLineOffset, "%ld", &moreJiffies ) == 1 )
    {
        allJiffies += moreJiffies;

        ++cpuLineOffset;
        while ( *cpuLineOffset != '\0' && *cpuLineOffset != ' ' )
            ++cpuLineOffset;
    }
    *totalJiffies = (UInt64) allJiffies;
    return true;
}

#endif

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_C TProcCpuDataPoint*
CreateProcCpuDataPoint( TProcessId pid )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( 0 == pid )
        return GUCEF_NULL;

    TProcCpuDataPoint* dataPoint = (TProcCpuDataPoint*) malloc( sizeof( TProcCpuDataPoint ) );
    if ( GUCEF_NULL == dataPoint )
        return GUCEF_NULL;

    memset( dataPoint, 0, sizeof( TProcCpuDataPoint ) );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    dataPoint->pid = pid;
    dataPoint->hProcess = ::OpenProcess( PROCESS_QUERY_INFORMATION,
                                         FALSE,
                                         pid );
    if ( GUCEF_NULL != dataPoint->hProcess )
    {
        FILETIME dummy;
        ::GetProcessTimes( dataPoint->hProcess, &dummy, &dummy, &dataPoint->procKernelTime, &dataPoint->procUserTime );
        ::GetSystemTimes( &dataPoint->globalIdleTime, &dataPoint->globalKernelTime, &dataPoint->globalUserTime );
    }
    else
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "CreateProcCpuDataPoint: Failed to open process handle for pid " + ToString( pid ) );
    }

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
    dataPoint->pid = pid;
    GetGlobalJiffies( &dataPoint->globalJiffies );
    GetProcJiffies( pid, &dataPoint->procUserModeJiffies, &dataPoint->procKernelModeJiffies );
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    dataPoint->pid = pid;
    GetMacGlobalCpuTimeInNs( &dataPoint->globalCpuTimeInNs );
    GetMacProcCpuTimes( pid, &dataPoint->procUserTimeInNs, &dataPoint->procKernelTimeInNs );
    #endif

    return dataPoint;

    #else

    return GUCEF_NULL;

    #endif
}

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_C TProcCpuDataPoint*
CopyProcCpuDataPoint( TProcCpuDataPoint* srcCpuDataDataPoint ,
                      TProcessId newProcId                   )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL == srcCpuDataDataPoint )
        return GUCEF_NULL;

    TProcCpuDataPoint* dataPoint = (TProcCpuDataPoint*) malloc( sizeof( TProcCpuDataPoint ) );
    if ( GUCEF_NULL == dataPoint )
        return GUCEF_NULL;
    memset( dataPoint, 0, sizeof( TProcCpuDataPoint ) );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( 0 == newProcId )
        dataPoint->pid = srcCpuDataDataPoint->pid;
    else
        dataPoint->pid = newProcId;

    dataPoint->hProcess = ::OpenProcess( PROCESS_QUERY_INFORMATION,
                                         FALSE,
                                         dataPoint->pid );
    if ( GUCEF_NULL == dataPoint->hProcess )
    {
        free( dataPoint );
        return GUCEF_NULL;
    }

    dataPoint->globalIdleTime = srcCpuDataDataPoint->globalIdleTime;
    dataPoint->globalKernelTime = srcCpuDataDataPoint->globalKernelTime;
    dataPoint->globalUserTime = srcCpuDataDataPoint->globalUserTime;
    dataPoint->procKernelTime = srcCpuDataDataPoint->procKernelTime;
    dataPoint->procUserTime = srcCpuDataDataPoint->procUserTime;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    if ( 0 == newProcId )
        dataPoint->pid = srcCpuDataDataPoint->pid;
    else
        dataPoint->pid = newProcId;

    dataPoint->globalJiffies = srcCpuDataDataPoint->globalJiffies;
    dataPoint->procUserModeJiffies = srcCpuDataDataPoint->procUserModeJiffies;
    dataPoint->procKernelModeJiffies = srcCpuDataDataPoint->procKernelModeJiffies;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    if ( 0 == newProcId )
        dataPoint->pid = srcCpuDataDataPoint->pid;
    else
        dataPoint->pid = newProcId;

    dataPoint->globalCpuTimeInNs = srcCpuDataDataPoint->globalCpuTimeInNs;
    dataPoint->procUserTimeInNs = srcCpuDataDataPoint->procUserTimeInNs;
    dataPoint->procKernelTimeInNs = srcCpuDataDataPoint->procKernelTimeInNs;

    #endif

    return dataPoint;

    #else

    return GUCEF_NULL;

    #endif
}

/*--------------------------------------------------------------------------*/

void
FreeProcCpuDataPoint( TProcCpuDataPoint* cpuDataDataPoint )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL != cpuDataDataPoint )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        if ( GUCEF_NULL != cpuDataDataPoint->hProcess )
        {
            ::CloseHandle( cpuDataDataPoint->hProcess );
            cpuDataDataPoint->hProcess = GUCEF_NULL;
        }
        #endif

        free( cpuDataDataPoint );
    }

    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
GetProcessCpuUsage( TProcessId pid                              ,
                    TProcCpuDataPoint* previousCpuDataDataPoint ,
                    TProcessCpuUsageInfo* cpuUseInfo            )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL == previousCpuDataDataPoint || GUCEF_NULL == cpuUseInfo )
        return OSWRAP_FALSE;

    if ( previousCpuDataDataPoint->pid != pid )
        return OSWRAP_FALSE;

    memset( cpuUseInfo, 0, sizeof(TProcessCpuUsageInfo) );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( GUCEF_NULL == previousCpuDataDataPoint->hProcess )
    {
        previousCpuDataDataPoint->hProcess = ::OpenProcess( PROCESS_QUERY_INFORMATION,
                                                            FALSE,
                                                            pid );
        if ( GUCEF_NULL == previousCpuDataDataPoint->hProcess )
            return OSWRAP_FALSE;
    }
    else
    {
        // Keeping the handle open between samples also keeps the process object around between CPU samplings
        // As such this may prevent us from properly letting go of the O/S resources
        // We must always check if the process exited if we are to hold onto a process handle
        DWORD exitCode = 0;
        if ( ( ::GetExitCodeProcess( previousCpuDataDataPoint->hProcess, &exitCode ) == FALSE ) || exitCode != STILL_ACTIVE )
        {
            ::CloseHandle( previousCpuDataDataPoint->hProcess );
            previousCpuDataDataPoint->hProcess = GUCEF_NULL;
            return OSWRAP_FALSE;
        }
    }

    FILETIME globalIdleTime;
    FILETIME globalKernelTime;
    FILETIME globalUserTime;
    if ( ::GetSystemTimes( &globalIdleTime, &globalKernelTime, &globalUserTime ) != TRUE )
        return OSWRAP_FALSE;

    FILETIME creationTime;
    FILETIME exitTime;
    FILETIME kernelTime;
    FILETIME userTime;
    if ( ::GetProcessTimes( previousCpuDataDataPoint->hProcess, &creationTime, &exitTime, &kernelTime, &userTime ) == TRUE )
    {
        cpuUseInfo->uptimeInMs = (UInt64) GetDurationSinceFiletimeInMs( &creationTime );

        UInt64 globalCpuTotal = GetFiletimeAsUInt64( &globalKernelTime ) + GetFiletimeAsUInt64( &globalUserTime );
        UInt64 prevGlobalCpuTotal = GetFiletimeAsUInt64( &previousCpuDataDataPoint->globalKernelTime ) + GetFiletimeAsUInt64( &previousCpuDataDataPoint->globalUserTime );
        Float64 globalCpuUseDelta = (Float64) ( globalCpuTotal - prevGlobalCpuTotal );
        if ( globalCpuUseDelta == 0 )
            globalCpuUseDelta = 0.01;

        UInt64 procCpuTotal = GetFiletimeAsUInt64( &kernelTime ) + GetFiletimeAsUInt64( &userTime );
        UInt64 prevProcCpuTotal = GetFiletimeAsUInt64( &previousCpuDataDataPoint->procKernelTime ) + GetFiletimeAsUInt64( &previousCpuDataDataPoint->procUserTime );
        Float64 procCpuUseDelta = (Float64) ( procCpuTotal - prevProcCpuTotal );

        cpuUseInfo->overallCpuConsumptionPercentage = procCpuUseDelta / ( globalCpuUseDelta / 100.0 );

        // Overwrite the CPU data point making current the previous for next call to this function
        previousCpuDataDataPoint->globalIdleTime = globalIdleTime;
        previousCpuDataDataPoint->globalKernelTime = globalKernelTime;
        previousCpuDataDataPoint->globalUserTime = globalUserTime;
        previousCpuDataDataPoint->procKernelTime = kernelTime;
        previousCpuDataDataPoint->procUserTime = userTime;
    }

    int nrOfThreads = GetWin32ProcThreadCount( pid );
    if ( nrOfThreads > 0 )
        cpuUseInfo->nrOfThreads = (UInt32) nrOfThreads;

    return OSWRAP_TRUE;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    UInt64 globalJiffies = 0;
    UInt64 procKernelModeJiffies = 0;
    UInt64 procUserModeJiffies = 0;
    if ( GetGlobalJiffies( &globalJiffies ) &&
         GetProcJiffies( pid, &procUserModeJiffies, &procKernelModeJiffies ) )
    {
        // Calculate the % of total CPU jiffies spent used by this proc during the time
        // that has passed between the 2 data sample points in time

        Int64 globalTotalJiffiesDelta = globalJiffies - previousCpuDataDataPoint->globalJiffies;
        if ( globalTotalJiffiesDelta == 0 )
            globalTotalJiffiesDelta = 1;

        Float64 userModeJiffiesDelta = procUserModeJiffies - previousCpuDataDataPoint->procUserModeJiffies;
        Float64 kernelModeJiffiesDelta = procKernelModeJiffies - previousCpuDataDataPoint->procKernelModeJiffies;
        Float64 userModePerc = 100.0 * ( userModeJiffiesDelta / globalTotalJiffiesDelta );
        Float64 kernelModePerc = 100.0 * ( kernelModeJiffiesDelta / globalTotalJiffiesDelta );

        // Overwrite the CPU data point making current the previous for next call to this function
        previousCpuDataDataPoint->procKernelModeJiffies = procKernelModeJiffies;
        previousCpuDataDataPoint->procUserModeJiffies = procUserModeJiffies;
        previousCpuDataDataPoint->globalJiffies = globalJiffies;

        cpuUseInfo->overallCpuConsumptionPercentage = userModePerc + kernelModePerc;
    }
    else
    {
        return OSWRAP_FALSE;
    }

    GetProcUptimeAndThreads( pid, &cpuUseInfo->uptimeInMs, &cpuUseInfo->nrOfThreads );

    return OSWRAP_TRUE;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    UInt64 globalCpuTimeInNs = 0;
    UInt64 procUserTimeInNs = 0;
    UInt64 procKernelTimeInNs = 0;
    if ( GetMacGlobalCpuTimeInNs( &globalCpuTimeInNs ) &&
         GetMacProcCpuTimes( pid, &procUserTimeInNs, &procKernelTimeInNs ) )
    {
        // The % of the CPU time of the whole machine (all logical cpu's together) that this process has used
        // during the time that has passed between the 2 data sample points in time
        UInt64 globalDelta = globalCpuTimeInNs - previousCpuDataDataPoint->globalCpuTimeInNs;
        if ( globalCpuTimeInNs < previousCpuDataDataPoint->globalCpuTimeInNs || 0 == globalDelta )
            globalDelta = 1;

        const Float64 userModeDelta = procUserTimeInNs >= previousCpuDataDataPoint->procUserTimeInNs ? (Float64) ( procUserTimeInNs - previousCpuDataDataPoint->procUserTimeInNs ) : 0.0;
        const Float64 kernelModeDelta = procKernelTimeInNs >= previousCpuDataDataPoint->procKernelTimeInNs ? (Float64) ( procKernelTimeInNs - previousCpuDataDataPoint->procKernelTimeInNs ) : 0.0;

        // Overwrite the CPU data point making current the previous for next call to this function
        previousCpuDataDataPoint->globalCpuTimeInNs = globalCpuTimeInNs;
        previousCpuDataDataPoint->procUserTimeInNs = procUserTimeInNs;
        previousCpuDataDataPoint->procKernelTimeInNs = procKernelTimeInNs;

        cpuUseInfo->overallCpuConsumptionPercentage = 100.0 * ( ( userModeDelta + kernelModeDelta ) / (Float64) globalDelta );
    }
    else
    {
        return OSWRAP_FALSE;
    }

    GetMacProcUptimeAndThreads( pid, &cpuUseInfo->uptimeInMs, &cpuUseInfo->nrOfThreads );

    return OSWRAP_TRUE;

    #else

    return OSWRAP_FALSE;

    #endif
    #else

    return OSWRAP_FALSE;

    #endif

}

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_C TCpuDataPoint*
CreateCpuDataPoint( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    TCpuDataPoint* dataPoint = (TCpuDataPoint*) malloc( sizeof( TCpuDataPoint ) );
    if ( GUCEF_NULL == dataPoint )
        return GUCEF_NULL;
    memset( dataPoint, 0, sizeof( TCpuDataPoint ) );

    dataPoint->cpuStats.logicalCpuCount = GetLogicalCPUCount();
    dataPoint->logicalCpuCount = dataPoint->cpuStats.logicalCpuCount;

    UInt32 cpuStatsDataSize = sizeof( TLogicalCpuStats ) * dataPoint->cpuStats.logicalCpuCount;
    dataPoint->cpuStats.logicalCpuStats = (TLogicalCpuStats*) malloc( cpuStatsDataSize );
    if ( GUCEF_NULL == dataPoint->cpuStats.logicalCpuStats )
    {
        free( dataPoint );
        return GUCEF_NULL;
    }
    memset( dataPoint->cpuStats.logicalCpuStats, 0, cpuStatsDataSize );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    UInt32 cpuPowerInfoDataSize = sizeof( PROCESSOR_POWER_INFORMATION ) * dataPoint->cpuStats.logicalCpuCount;
    dataPoint->cpuPowerInfo = (PPROCESSOR_POWER_INFORMATION) malloc( cpuPowerInfoDataSize );
    if ( GUCEF_NULL == dataPoint->cpuPowerInfo )
    {
        free( dataPoint->cpuStats.logicalCpuStats );
        free( dataPoint );
        return GUCEF_NULL;
    }
    memset( dataPoint->cpuPowerInfo, 0, cpuPowerInfoDataSize );

    UInt32 cpuPerfInfoDataSize = sizeof( SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION ) * dataPoint->cpuStats.logicalCpuCount;
    dataPoint->cpuPerfInfo = (SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION*) malloc( cpuPerfInfoDataSize );
    if ( GUCEF_NULL == dataPoint->cpuPerfInfo )
    {
        free( dataPoint->cpuPowerInfo );
        free( dataPoint->cpuStats.logicalCpuStats );
        free( dataPoint );
        return GUCEF_NULL;
    }
    memset( dataPoint->cpuPerfInfo, 0, cpuPerfInfoDataSize );
    dataPoint->prevCpuPerfInfo = (SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION*) malloc( cpuPerfInfoDataSize );
    if ( GUCEF_NULL == dataPoint->prevCpuPerfInfo )
    {
        free( dataPoint->cpuPerfInfo );
        free( dataPoint->cpuPowerInfo );
        free( dataPoint->cpuStats.logicalCpuStats );
        free( dataPoint );
        return GUCEF_NULL;
    }
    memset( dataPoint->prevCpuPerfInfo, 0, cpuPerfInfoDataSize );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    dataPoint->infoFromProcCpu = new AllLinuxProcCpuInfo();
    dataPoint->infoFromSysDevCpuFreq = new LinuxSysDevicesCpuFreqReader();
    dataPoint->infoFromProcStat = new LinuxCpuUtilization();

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // the previous sample is taken right away, so that the first GetCpuStats() has an interval to report on
    dataPoint->prevCoreCpuTicks = (natural_t*) malloc( sizeof( natural_t ) * CPU_STATE_MAX * dataPoint->cpuStats.logicalCpuCount );
    if ( GUCEF_NULL == dataPoint->prevCoreCpuTicks )
    {
        free( dataPoint->cpuStats.logicalCpuStats );
        free( dataPoint );
        return GUCEF_NULL;
    }
    memset( dataPoint->prevCoreCpuTicks, 0, sizeof( natural_t ) * CPU_STATE_MAX * dataPoint->cpuStats.logicalCpuCount );
    {
        natural_t cpuCount = 0;
        processor_info_array_t cpuInfo = GUCEF_NULL;
        mach_msg_type_number_t cpuInfoCount = 0;
        if ( KERN_SUCCESS == ::host_processor_info( ::mach_host_self(), PROCESSOR_CPU_LOAD_INFO, &cpuCount, &cpuInfo, &cpuInfoCount ) )
        {
            const natural_t usableCount = cpuCount < dataPoint->cpuStats.logicalCpuCount ? cpuCount : dataPoint->cpuStats.logicalCpuCount;
            memcpy( dataPoint->prevCoreCpuTicks, cpuInfo, sizeof( natural_t ) * CPU_STATE_MAX * usableCount );
            dataPoint->prevCoreCpuTickCount = usableCount;
            ::vm_deallocate( ::mach_task_self(), (vm_address_t) cpuInfo, (vm_size_t) cpuInfoCount * sizeof( natural_t ) );
        }
    }

    #endif

    return dataPoint;

    #else

    return GUCEF_NULL;

    #endif
}

/*--------------------------------------------------------------------------*/

void
FreeCpuDataPoint( TCpuDataPoint* cpuDataPoint )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL != cpuDataPoint )
    {
        if ( GUCEF_NULL != cpuDataPoint->cpuStats.logicalCpuStats )
            free( cpuDataPoint->cpuStats.logicalCpuStats );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        if ( GUCEF_NULL != cpuDataPoint->cpuPowerInfo )
            free( cpuDataPoint->cpuPowerInfo );
        if ( GUCEF_NULL != cpuDataPoint->cpuPerfInfo )
            free( cpuDataPoint->cpuPerfInfo );
        if ( GUCEF_NULL != cpuDataPoint->prevCpuPerfInfo )
            free( cpuDataPoint->prevCpuPerfInfo );

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

        delete cpuDataPoint->infoFromProcCpu;
        cpuDataPoint->infoFromProcCpu = GUCEF_NULL;
        delete cpuDataPoint->infoFromSysDevCpuFreq;
        cpuDataPoint->infoFromSysDevCpuFreq = GUCEF_NULL;
        delete cpuDataPoint->infoFromProcStat;
        cpuDataPoint->infoFromProcStat = GUCEF_NULL;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

        free( cpuDataPoint->prevCoreCpuTicks );
        cpuDataPoint->prevCoreCpuTicks = GUCEF_NULL;
        cpuDataPoint->prevCoreCpuTickCount = 0;

        #endif

        free( cpuDataPoint );
    }

    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
GetCpuStats( TCpuDataPoint* previousCpuDataDataPoint ,
             TCpuStats** cpuStats                    )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( GUCEF_NULL == previousCpuDataDataPoint || GUCEF_NULL == cpuStats )
        return OSWRAP_FALSE;
    *cpuStats = GUCEF_NULL;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // For getting the overall CPU usage the recommended way is to "Use GetSystemTimes instead to retrieve this information."
    // Do note that while the below follows said recommendation from Microsoft, it is not the most accurate way to get the CPU usage relative to
    // the per core CPU usage which is also obtained and thus there may be some discrepancies between the two values.
    // Then again the NtQuerySystemInformation call is not guaranteed to work as its an undocumented API call.
    FILETIME globalIdleTime;
    FILETIME globalKernelTime;
    FILETIME globalUserTime;
    if ( ::GetSystemTimes( &globalIdleTime, &globalKernelTime, &globalUserTime ) != TRUE )
        return OSWRAP_FALSE;

    UInt64 globalCpuIdle = GetFiletimeAsUInt64( &globalIdleTime );
    UInt64 prevGlobalCpuIdle = GetFiletimeAsUInt64( &previousCpuDataDataPoint->globalIdleTime );
    UInt64 globalCpuKernel = GetFiletimeAsUInt64( &globalKernelTime );
    UInt64 prevGlobalCpuKernel = GetFiletimeAsUInt64( &previousCpuDataDataPoint->globalKernelTime );
    UInt64 globalCpuUser = GetFiletimeAsUInt64( &globalUserTime );
    UInt64 prevGlobalCpuUser = GetFiletimeAsUInt64( &previousCpuDataDataPoint->globalUserTime );

    UInt64 globalCpuKernelDelta = globalCpuKernel - prevGlobalCpuKernel;
    UInt64 globalCpuUserDelta = globalCpuUser - prevGlobalCpuUser;
    UInt64 globalCpuIdleDelta = globalCpuIdle - prevGlobalCpuIdle;
    UInt64 globalCpuSystemDelta = globalCpuKernelDelta + globalCpuUserDelta;
    if ( 0 == globalCpuSystemDelta )
        globalCpuSystemDelta = 1;

    previousCpuDataDataPoint->cpuStats.cpuUsePercentage = ( (globalCpuSystemDelta - globalCpuIdleDelta) * 100 ) / ( globalCpuSystemDelta * 1.0 );

    // make the current info the 'previous' info to prepare for the next call to this function
    previousCpuDataDataPoint->globalIdleTime = globalIdleTime;
    previousCpuDataDataPoint->globalKernelTime = globalKernelTime;
    previousCpuDataDataPoint->globalUserTime = globalUserTime;

    NTSTATUS ntStatus = TryNtQuerySystemInformation( SystemProcessorPerformanceInformation                                                        ,
                                                     previousCpuDataDataPoint->cpuPerfInfo                                                        ,
                                                     sizeof(SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION) * previousCpuDataDataPoint->logicalCpuCount ,
                                                     GUCEF_NULL                                                                                         );
    if ( WIN32_NT_SUCCESS( ntStatus ) )
    {
        for ( UInt32 i=0; i<previousCpuDataDataPoint->logicalCpuCount; ++i )
        {
            SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION& corePerfInfo = previousCpuDataDataPoint->cpuPerfInfo[ i ];
            SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION& prevCorePerfInfo = previousCpuDataDataPoint->prevCpuPerfInfo[ i ];

            UInt64 coreIdle = corePerfInfo.IdleTime.QuadPart;
            UInt64 prevCoreIdle = prevCorePerfInfo.IdleTime.QuadPart;
            UInt64 coreKernel = corePerfInfo.KernelTime.QuadPart;
            UInt64 prevCoreKernel = prevCorePerfInfo.KernelTime.QuadPart;
            UInt64 coreUser = corePerfInfo.UserTime.QuadPart;
            UInt64 prevCoreUser = prevCorePerfInfo.UserTime.QuadPart;

            UInt64 coreKernelDelta = coreKernel - prevCoreKernel;
            UInt64 coreUserDelta = coreUser - prevCoreUser;
            UInt64 coreIdleDelta = coreIdle - prevCoreIdle;
            UInt64 coreSystemDelta = coreKernelDelta + coreUserDelta;
            if ( 0 == coreSystemDelta )
                coreSystemDelta = 1;

            Float64 coreUsePercentage = ( (coreSystemDelta - coreIdleDelta) * 100 ) / ( coreSystemDelta * 1.0 );
            previousCpuDataDataPoint->cpuStats.logicalCpuStats[ i ].cpuUsePercentage = coreUsePercentage;
        }

        // make the current info the 'previous' info to prepare for the next call to this function
        memcpy( previousCpuDataDataPoint->prevCpuPerfInfo, previousCpuDataDataPoint->cpuPerfInfo, sizeof(SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION) * previousCpuDataDataPoint->logicalCpuCount );
    }
    else
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "GetCpuStats: call to TryNtQuerySystemInformation failed with NTSTATUS " + ToString( ntStatus ) );
    }

    LONG retVal = ::CallNtPowerInformation( ProcessorInformation,
                                            GUCEF_NULL,
                                            0,
                                            previousCpuDataDataPoint->cpuPowerInfo,
                                            sizeof(PROCESSOR_POWER_INFORMATION) * previousCpuDataDataPoint->logicalCpuCount );
    if ( 0 == retVal )
    {
        for ( UInt32 i=0; i<previousCpuDataDataPoint->logicalCpuCount; ++i )
        {
            PROCESSOR_POWER_INFORMATION* powerInfo = &previousCpuDataDataPoint->cpuPowerInfo[ i ];
            TLogicalCpuStats* lCpuStats = &previousCpuDataDataPoint->cpuStats.logicalCpuStats[ i ];

            lCpuStats->cpuCurrentFrequencyInMhz = (Float32) powerInfo->CurrentMhz;
            lCpuStats->cpuMaxFrequencyInMhz = (Float32) powerInfo->MhzLimit;
            lCpuStats->cpuSpecMaxFrequencyInMhz = (Float32) powerInfo->MaxMhz;
        }
    }
    else
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "GetCpuStats: call to CallNtPowerInformation failed with status " + ToString( retVal ) );
    }

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    previousCpuDataDataPoint->infoFromSysDevCpuFreq->RefreshCpuFreq();
    UInt32 coreMax = GUCEF_SMALLEST( previousCpuDataDataPoint->cpuStats.logicalCpuCount, (UInt32) previousCpuDataDataPoint->infoFromSysDevCpuFreq->cpuFreqInfos.size() );
    for ( UInt32 i=0; i<coreMax; ++i )
    {
        LinuxCpuFreqInfo& coreFreqInfo = previousCpuDataDataPoint->infoFromSysDevCpuFreq->cpuFreqInfos[ i ];
        TLogicalCpuStats* lCpuStats = &previousCpuDataDataPoint->cpuStats.logicalCpuStats[ i ];

        lCpuStats->cpuCurrentFrequencyInMhz = coreFreqInfo.scalingCurFreq;
        lCpuStats->cpuMaxFrequencyInMhz = coreFreqInfo.scalingMaxFreq;
        lCpuStats->cpuSpecMaxFrequencyInMhz = coreFreqInfo.cpuinfoMaxFreq;
    }

    // Get the current CPU jiffies
    // we need to contrast the new jiffies against the old tallies to glean utilization from the delta
    LinuxCpuUtilization currentCpuUsageStats;

    // First calculate the overall global usage %
    previousCpuDataDataPoint->cpuStats.cpuUsePercentage =
        LinuxCpuUtilization::CalculateCpuUtilization( previousCpuDataDataPoint->infoFromProcStat->globalCpuUsage, currentCpuUsageStats.globalCpuUsage );

    // Now do the same per core
    coreMax = GUCEF_SMALLEST( previousCpuDataDataPoint->cpuStats.logicalCpuCount, (UInt32) previousCpuDataDataPoint->infoFromProcStat->perCoreCpuUsage.size() );
    for ( UInt32 i=0; i<coreMax; ++i )
    {
        LinuxCpuUsageBreakdown& currentCoreCpuUsage = currentCpuUsageStats.perCoreCpuUsage[ i ];
        LinuxCpuUsageBreakdown& prevCoreCpuUsage = previousCpuDataDataPoint->infoFromProcStat->perCoreCpuUsage[ i ];

        previousCpuDataDataPoint->cpuStats.logicalCpuStats[ i ].cpuUsePercentage =
            LinuxCpuUtilization::CalculateCpuUtilization( prevCoreCpuUsage, currentCoreCpuUsage );
    }

    // make the current info the 'previous' info to prepare for the next call to this function
    (*previousCpuDataDataPoint->infoFromProcStat) = currentCpuUsageStats;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // The load of every logical cpu is the part of the ticks that it had since the previous sample which were not idle
    natural_t cpuCount = 0;
    processor_info_array_t cpuInfo = GUCEF_NULL;
    mach_msg_type_number_t cpuInfoCount = 0;
    if ( KERN_SUCCESS != ::host_processor_info( ::mach_host_self(), PROCESSOR_CPU_LOAD_INFO, &cpuCount, &cpuInfo, &cpuInfoCount ) )
        return OSWRAP_FALSE;

    const natural_t* currentTicks = (const natural_t*) cpuInfo;
    const UInt32 coreMax = cpuCount < previousCpuDataDataPoint->cpuStats.logicalCpuCount ? cpuCount : previousCpuDataDataPoint->cpuStats.logicalCpuCount;
    UInt64 globalBusyDelta = 0;
    UInt64 globalTotalDelta = 0;
    for ( UInt32 i=0; i<coreMax; ++i )
    {
        const natural_t* current = currentTicks + ( i * CPU_STATE_MAX );
        const natural_t* previous = previousCpuDataDataPoint->prevCoreCpuTicks + ( i * CPU_STATE_MAX );

        // the tick counters are 32 bit and wrap around: the unsigned subtraction gives the right delta regardless
        UInt64 busyDelta = 0;
        UInt64 totalDelta = 0;
        for ( int s=0; s<CPU_STATE_MAX; ++s )
        {
            const UInt64 delta = (UInt64) (natural_t) ( current[ s ] - previous[ s ] );
            totalDelta += delta;
            if ( CPU_STATE_IDLE != s )
                busyDelta += delta;
        }
        if ( 0 == totalDelta )
            totalDelta = 1;

        previousCpuDataDataPoint->cpuStats.logicalCpuStats[ i ].cpuUsePercentage = ( busyDelta * 100.0 ) / (Float64) totalDelta;
        globalBusyDelta += busyDelta;
        globalTotalDelta += totalDelta;
    }
    if ( 0 == globalTotalDelta )
        globalTotalDelta = 1;
    previousCpuDataDataPoint->cpuStats.cpuUsePercentage = ( globalBusyDelta * 100.0 ) / (Float64) globalTotalDelta;

    // make the current info the 'previous' info to prepare for the next call to this function
    memcpy( previousCpuDataDataPoint->prevCoreCpuTicks, currentTicks, sizeof( natural_t ) * CPU_STATE_MAX * coreMax );
    previousCpuDataDataPoint->prevCoreCpuTickCount = coreMax;
    ::vm_deallocate( ::mach_task_self(), (vm_address_t) cpuInfo, (vm_size_t) cpuInfoCount * sizeof( natural_t ) );

    // The frequencies of the cpu's are a machine wide setting on Intel Macs. On Apple silicon the system does not
    // give them out, those stay 0 as they do when a platform cannot determine them.
    UInt64 currentFrequencyInHz = 0;
    UInt64 maxFrequencyInHz = 0;
    size_t sizeOfValue = sizeof( currentFrequencyInHz );
    ::sysctlbyname( "hw.cpufrequency", &currentFrequencyInHz, &sizeOfValue, GUCEF_NULL, 0 );
    sizeOfValue = sizeof( maxFrequencyInHz );
    ::sysctlbyname( "hw.cpufrequency_max", &maxFrequencyInHz, &sizeOfValue, GUCEF_NULL, 0 );
    if ( 0 == maxFrequencyInHz )
        maxFrequencyInHz = currentFrequencyInHz;
    for ( UInt32 i=0; i<previousCpuDataDataPoint->cpuStats.logicalCpuCount; ++i )
    {
        TLogicalCpuStats* lCpuStats = &previousCpuDataDataPoint->cpuStats.logicalCpuStats[ i ];
        lCpuStats->cpuCurrentFrequencyInMhz = (Float32) ( currentFrequencyInHz / 1000000.0 );
        lCpuStats->cpuMaxFrequencyInMhz = (Float32) ( maxFrequencyInHz / 1000000.0 );
        lCpuStats->cpuSpecMaxFrequencyInMhz = (Float32) ( maxFrequencyInHz / 1000000.0 );
    }

    #endif

    *cpuStats = &previousCpuDataDataPoint->cpuStats;
    return OSWRAP_TRUE;

    #else

    return OSWRAP_FALSE;

    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
}; /* namespace CORE */
}; /* namespace GUCEF */
#endif /* __cplusplus ? */

/*--------------------------------------------------------------------------*/
