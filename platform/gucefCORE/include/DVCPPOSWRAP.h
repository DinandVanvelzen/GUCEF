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
 *  On Linux and Android the source is /proc/cpuinfo; the names of the fields are the names used there.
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
