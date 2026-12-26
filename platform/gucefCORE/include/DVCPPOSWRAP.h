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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#define GUCEF_CORE_DVCPPOSWRAP_H

/*
 *      This file contains a set of O/S wrapping functions.
 *      The main idea is that you call these functions instead of the native
 *      O/S functions so that your code can become/stay portable.
 *      macro's are used to direct the function calls to the correct native
 *      O/S functions.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <time.h>                /* time_t and struct tm for GetBrokenDownTime() */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"        /* basic C versions of functions exposed here */
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef GUCEF::vector< TProcessId, gucef_allocator< TProcessId > >    TProcessIdVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP UInt32
SetEnv( const CString& key   ,
        const CString& value );

/*--------------------------------------------------------------------------*/

/**
 *  Removes the variable from the environment of the process, which is not the same as giving it an empty value.
 *  Succeeds when the variable is gone, also when it was not there.
 */
GUCEF_CORE_PUBLIC_CPP bool
UnsetEnv( const CString& key );

/*--------------------------------------------------------------------------*/

/**
 *  Whether the process is being torn down: the global destructors that run when it exits. On Windows the operating
 *  system has ended all other threads of the process by then, so nothing can be waited on that ran on one of them.
 *  Always false where the other threads are still there.
 */
GUCEF_CORE_PUBLIC_CPP bool
IsProcessExiting( void );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP void
SetEnvOverride( const CString& key   ,
                const CString& value );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP void
SetEnvOverrides( const CString& allKeysAndValues );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP CString
GetEnv( const CString& key );

/*--------------------------------------------------------------------------*/

/**
 *  Not all platforms support dynamic loading / plugins or you may wish to perform
 *  a fully static build inclusive of plugins. In such a case thus function can be used
 *  to globally register a module using a name.
 * 
 *  Registered modules will be transparently supported via
 *      LoadModuleDynamicly()
 *      GetModulePointer()
 */
GUCEF_CORE_PUBLIC_CPP void*
RegisterStaticModule( const CString& name );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP void*
LoadModuleDynamicly( const CString& filename );

/*--------------------------------------------------------------------------*/

/**
 *  Same as LoadModuleDynamicly() but also tells why the module could not be loaded, for example
 *  "libssl.so.3: cannot open shared object file: No such file or directory", which is the text of the
 *  operating system for the file name as it was asked for. Empty when the module loaded.
 */
GUCEF_CORE_PUBLIC_CPP void*
LoadModuleDynamicly( const CString& filename, CString& failureReason );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_C void
UnloadModuleDynamicly( void* sohandle );

/*--------------------------------------------------------------------------*/

/**
 *  Gets a pointer to an already loaded module. This function does NOT
 *  increment the reference count of the module referenced. If you do not know
 *  whether the modules is already loaded you should use LoadModuleDynamicly()
 *  instead of this function.
 *  A module that is not loaded gives null and stays unloaded. The extension and the "lib" prefix can be left out,
 *  as for LoadModuleDynamicly(). Without a name the result is the module of the program itself.
 */
GUCEF_CORE_PUBLIC_CPP void*
GetModulePointer( const CString& moduleName );

/*--------------------------------------------------------------------------*/

/**
 *  Registers a function with the given name and address for the given static module
 *  Functions registered in the manner will be transparently available for statically registered modules
 *  via GetFunctionAddress()
 */
GUCEF_CORE_PUBLIC_CPP void
RegisterStaticFunctionAddress( const void* sohandle             ,
                               const CString& functionName      ,
                               const TAnyPointer& staticAddress );

/*--------------------------------------------------------------------------*/

/**
 *  Registers a function with the given name and address for the given static module
 *  Same as the other variant of this function but using the module name directly instead
 *  of the simulated module address
 */
GUCEF_CORE_PUBLIC_CPP void
RegisterStaticFunctionAddress( const CString& moduleName        ,
                               const CString& functionName      ,
                               const TAnyPointer& staticAddress );

/*--------------------------------------------------------------------------*/

/**
 *      Attempts to load the function from the module.
 *
 *      For MS Windows platform:
 *      If the function "functionname" isn't found then an attempt will
 *      be made to locate it using function decorations.
 *      Although C DLL's can be exchanged between different compilers in theory
 *      in practice they use different naming conventions. Unlike C++ the C
 *      exports are compatible if the same calling convention is used but the
 *      names tend to get mucked up.
 */
GUCEF_CORE_PUBLIC_CPP TAnyPointer
GetFunctionAddress( void* sohandle              ,
                    const CString& functionname ,
                    UInt32 parambytes           );

/*--------------------------------------------------------------------------*/

/**
 *  Tells whether a function that GetFunctionAddress() gave for the module is a function of the module itself. On POSIX platforms
 *  the lookup also goes through the modules that the module is linked against, so it can give a function of one of those.
 *  The answer is true when the platform cannot tell.
 */
GUCEF_CORE_PUBLIC_CPP bool
IsFunctionOfModule( void* sohandle              ,
                    const CString& functionname ,
                    const TAnyPointer& function );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
GetExeNameForProcessId( TProcessId pid   ,
                        CString& exeName );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP CString
GetHostname( void );

/*--------------------------------------------------------------------------*/

/** See dvcppstringutils.h: the login name of the user the process runs as, empty when unknown */
GUCEF_CORE_PUBLIC_CPP CString
GetCurrentUserName( void );

/*--------------------------------------------------------------------------*/

/** See dvcppstringutils.h: the full name of the user the process runs as, empty when the system has none */
GUCEF_CORE_PUBLIC_CPP CString
GetCurrentUserDisplayName( void );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP CString
GetUserNameFromEnvironment( void );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP CString
GetDisplayNameFromGecos( const CString& gecos );

/*--------------------------------------------------------------------------*/

/**
 *  Attempts to determine if the specified process is running as a service
 *  For Windows this means that the software is running as a registered windows service
 *  For Linux this means that the software is running as a daemon
 */
GUCEF_CORE_PUBLIC_CPP bool 
IsProcessRunningAsService( TProcessId pid );

/*--------------------------------------------------------------------------*/

/**
 *  Attempts to determine if the software is running as a service
 *  For Windows this means that the software is running as a registered windows service
 *  For Linux this means that the software is running as a daemon
 */
GUCEF_CORE_PUBLIC_CPP bool 
IsRunningAsService( void );

/*--------------------------------------------------------------------------*/

/**
 *  Attempts to determine if the software is running as with administrative privileges
 *  Even if the user is a member of the administrators group, the software may not be running with
 *  elevated privileges. This is the case when UAC is enabled on Windows Vista and later for example.
 */
GUCEF_CORE_PUBLIC_CPP bool
IsRunningAsElevatedAdmin( void );

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP bool
CommandLineExecute( const CString& command, CString& result, bool waitForExit );

/*--------------------------------------------------------------------------*/

/**
 *  Obtains a list of Process IDs for all the processes running on the system as visible to the
 *  account under which the software is executing
 */
GUCEF_CORE_PUBLIC_CPP bool
GetProcessList( TProcessIdVector& processList );

/*--------------------------------------------------------------------------*/

/**
 *  What the operating system reports about one logical CPU. A field the operating system does not report keeps
 *  its default value (0, false or empty).
 *  On Linux and Android the source is /proc/cpuinfo; the names of the fields are the names used there. On macOS it is
 *  sysctl and on Windows the registry of the machine: those fill the fields that these report (vendor, model name,
 *  speed and more on macOS), one description per logical CPU.
 */
class GUCEF_CORE_PUBLIC_CPP CLogicalCpuDescription
{
    public:

    UInt32 processor;
    CString vendorId;
    UInt32 cpuFamily;
    UInt32 model;
    CString modelName;
    UInt32 stepping;
    Float32 cpuMhz;                     // per the operating system this is a snapshot, not a sampling over a time interval
    UInt32 cacheSizeInBytes;
    UInt32 physicalId;
    UInt32 siblings;
    UInt32 coreId;
    UInt32 cpuCores;
    UInt32 apicId;
    UInt32 initialApicId;
    bool fpu;
    bool fpuException;
    UInt32 cpuidLevel;
    bool wp;
    CString::StringSet flags;           // the instruction set and feature names, as the operating system spells them: "sse2", "avx2", ... ( ARM: the "Features" line )
    CString::StringSet vmxFlags;
    CString::StringSet bugs;
    Float32 bogomips;
    UInt32 clflushSize;
    UInt32 cacheAlignment;
    CString addressSizes;

    CLogicalCpuDescription( void );

    /** Whether 'flags' contains the given feature name */
    bool HasFlag( const CString& flag ) const;
};

typedef GUCEF::vector< CLogicalCpuDescription, gucef_allocator< CLogicalCpuDescription > >    TLogicalCpuDescriptionVector;

/*--------------------------------------------------------------------------*/

/**
 *  Parses text in the format of /proc/cpuinfo: one 'key : value' line per field, sections of one logical CPU
 *  separated by empty lines, a line has no length limit. The key is what precedes the first ':' without its
 *  surrounding white space, the value what follows it without its surrounding white space. Flag lists
 *  ( "flags", "vmx flags", "bugs", ARM "Features" ) are split at white space. A section that is not
 *  followed by an empty line at the end of the text is still reported. Keys that are not known are ignored.
 *  Works on every platform; it does not read anything.
 *  @return whether at least one logical CPU was found, the descriptions found are always appended to 'descriptions'
 */
GUCEF_CORE_PUBLIC_CPP bool
ParseProcCpuInfo( const char* text                          ,
                  UInt32 textLength                         ,
                  TLogicalCpuDescriptionVector& descriptions );

/**
 *  The same for text in a string: the bytes of the string are parsed, whatever their number of characters is
 *  (a model name may hold characters that take more than one byte)
 */
GUCEF_CORE_PUBLIC_CPP bool
ParseProcCpuInfo( const CString& text                       ,
                  TLogicalCpuDescriptionVector& descriptions );

/*--------------------------------------------------------------------------*/

/**
 *  Describes every logical CPU of the system as far as the operating system reports it.
 *  Linux and Android: parses /proc/cpuinfo. Other platforms: nothing is reported and false is returned.
 *  The list is cleared first.
 */
GUCEF_CORE_PUBLIC_CPP bool
GetLogicalCpuDescriptions( TLogicalCpuDescriptionVector& descriptions );

/*--------------------------------------------------------------------------*/

/**
 *  The highest clock of the slowest and of the fastest core of the system, in MHz: they differ on a machine with more
 *  than one kind of core. What a core runs at now does not matter, an idle one is not slow.
 *  Linux and Android: the cpufreq information of the kernel, the clocks of /proc/cpuinfo where there is none (virtual
 *  machines). Windows: the power information of the processors, which has their nominal clock. macOS: sysctl, which only
 *  Intel machines answer. Other platforms report nothing.
 *  @return false when the operating system does not tell, both are 0 then
 */
GUCEF_CORE_PUBLIC_CPP bool
GetCpuCoreMaxClocks( UInt32& slowestMHz, UInt32& fastestMHz );

/*--------------------------------------------------------------------------*/

/**
 *  The operating system this code runs on as a stable lower case name, for places that name an operating system in
 *  a file name, a protocol or a report: "windows", "linux", "macos", "android", "ios", "ipados", "tvos", "visionos",
 *  "wasm" (a browser or an Emscripten host) or "arduino". Fixed when the module is built: the platform of the
 *  build is the platform it runs on.
 */
GUCEF_CORE_PUBLIC_CPP CString
GetPlatformName( void );

/*--------------------------------------------------------------------------*/

/**
 *  The instruction set architecture this process runs as, a stable lower case name: "x86_64", "arm64", "x86",
 *  "arm", "wasm32", "avr", or for an architecture the build does not know the machine name of the system in the
 *  form of NormalizeArchitectureName(). The architecture of the process, not that of the machine: a 32 bit process
 *  on a 64 bit system is "x86" or "arm", a process of an emulated architecture is the architecture it was built for.
 *  See GetNativeArchitectureName() for the machine.
 */
GUCEF_CORE_PUBLIC_CPP CString
GetArchitectureName( void );

/*--------------------------------------------------------------------------*/

/**
 *  The instruction set architecture of the machine the system runs on, as asked of the operating system at run time
 *  (uname() on POSIX, GetNativeSystemInfo() on Windows), as NormalizeArchitectureName() names it. Differs from
 *  GetArchitectureName() for a 32 bit process on a 64 bit system. Empty when the system does not tell.
 */
GUCEF_CORE_PUBLIC_CPP CString
GetNativeArchitectureName( void );

/*--------------------------------------------------------------------------*/

/**
 *  Maps the names the operating systems and tool chains give an architecture to the one name this module uses:
 *  "amd64", "x64", "x86_64" to "x86_64"; "aarch64", "arm64", "arm64e" to "arm64"; "i386", "i486", "i586", "i686",
 *  "x86", "ia32" to "x86"; "arm", "armv5" .. "armv8l" ("armv8l" is a 32 bit userland), "armhf", "armel" to "arm";
 *  "wasm32", "wasm" to "wasm32". Case is ignored. Any other name is given back in lower case, the one of "riscv64",
 *  "ppc64le", "s390x", "mips" and the like.
 */
GUCEF_CORE_PUBLIC_CPP CString
NormalizeArchitectureName( const CString& name );

/*--------------------------------------------------------------------------*/


/**
 * @brief Attempts to check if the process with the given process Id is still alive
 * @param pid the process id
 * @param status output param indicating the 'alive' status of the process
 * @return whether we were able to obtain the alive status of the process
 */
GUCEF_CORE_PUBLIC_CPP bool
CheckOnProcessAliveStatus( TProcessId pid, bool& status );

/*--------------------------------------------------------------------------*/

/**
 *  A text that names one run of a process: the same for as long as the process runs, and another for a process that
 *  gets the same process id later, so that a process id that was given out again does not pass for the process that
 *  had it before. Linux and Android: the boot id and the start time of the process in clock ticks since the boot
 *  (/proc/<pid>/stat); Windows: the creation time of the process (GetProcessTimes()); macOS: its start time
 *  (proc_pidinfo()). False when the process is not there or cannot be looked at (another user, no permission).
 */
GUCEF_CORE_PUBLIC_CPP bool
GetProcessInstanceId( TProcessId pid, CString& instanceId );

/*--------------------------------------------------------------------------*/

/**
 *  The full path of the executable image of a process, as the system reports it.
 *  False for a process that does not exist or that we are not allowed to look at (some system processes).
 *  On Linux the path of a process whose executable was replaced or removed while it runs ends in " (deleted)".
 */
GUCEF_CORE_PUBLIC_CPP bool
GetExeImagePathForProcessId( TProcessId pid     ,
                             CString& imagePath );

/*--------------------------------------------------------------------------*/

/**
 *  Breaks a point in time (seconds since the Unix epoch) down in the fields of a calendar: UTC or the local time of
 *  this machine. Thread safe. The standard gmtime() and localtime() are NOT: they give a pointer to one buffer that all
 *  threads share, so threads that convert at the same time get the time of each other. Use this instead.
 *
 *  @return false when the time cannot be represented, then 'result' is all zeroes
 */
GUCEF_CORE_PUBLIC_CPP bool
GetBrokenDownTime( const time_t& seconds, bool isUtc, struct tm& result );

/*--------------------------------------------------------------------------*/

/** The id of the process that calls this: what a program must never end or restart by accident */
GUCEF_CORE_PUBLIC_CPP TProcessId
GetOwnProcessId( void );

/*--------------------------------------------------------------------------*/

/** How FindProcessesByImagePath() compares an image path with the path it was given */
enum EProcessImageMatch
{
    PROCESSIMAGEMATCH_EXACT_PATH = 0    ,   /**< the image is that file */
    PROCESSIMAGEMATCH_FILE_NAME         ,   /**< the image has that file name, whatever directory it is in */
    PROCESSIMAGEMATCH_UNDER_DIRECTORY       /**< the image is a file anywhere below that directory: for a product that lives in a versioned directory */
};
typedef enum EProcessImageMatch TProcessImageMatch;

/**
 *  Finds the processes that run an executable. Separators are compared as one kind, a Linux " (deleted)" mark is ignored,
 *  and case is ignored where the file system ignores it (Windows, macOS). Processes that we are not allowed to look at
 *  are not found. The pids are those the system listed, in that order.
 *
 *  @return false when the process list could not be obtained or the path is empty
 */
GUCEF_CORE_PUBLIC_CPP bool
FindProcessesByImagePath( const CString& imagePath    ,
                          TProcessImageMatch matchBy  ,
                          TProcessIdVector& pids      );

/*--------------------------------------------------------------------------*/

/**
 *  Asks a process to stop by itself: SIGTERM on POSIX systems, a close message to every window of the process on Windows.
 *  A Windows process without windows (a console program, a service) does not react: stop a service through its service manager.
 *  False when the request could not be delivered.
 */
GUCEF_CORE_PUBLIC_CPP bool
RequestProcessGracefulStop( TProcessId pid );

/**
 *  Stops a process that is not a child of ours (for a child use CProcess::Terminate()). Asks politely first when 'graceful'
 *  and waits up to 'gracePeriodInMs' for it to end, then ends it by force and waits up to 'hardWaitInMs'. A process that is
 *  already gone counts as stopped. Never stops the calling process.
 *
 *  @return true when the process is gone, false when it is still there (not permitted, or it did not end in time)
 */
GUCEF_CORE_PUBLIC_CPP bool
TerminateProcessById( TProcessId pid                 ,
                      bool graceful = true           ,
                      UInt32 gracePeriodInMs = 5000  ,
                      UInt32 hardWaitInMs = 5000     );

/*--------------------------------------------------------------------------*/

class GUCEF_CORE_PUBLIC_CPP CProcessInformation
{
    public:

    CProcessInformation( void );

    ~CProcessInformation();

    void SetImagePath( const CString& str );

    CString& GetImagePath( void );

    void SetCommandLineArgs( const CString& str );

    CString& GetCommandLineArgs( void );

    const TProcessInformation& GetCStyleAccess( void ) const;

    void Clear( void );

    static bool TryGetProcessInformation( TProcessId pid            ,
                                          CProcessInformation& info );

    private:

    CString m_commandLineArgs;
    CString m_imagePath;
    TProcessInformation m_cStyleAccess;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*--------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */
