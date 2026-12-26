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

#include <map>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"        /* precision tick count and delay */
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVSTRUTILS_H
#include "dvstrutils.h"               /* needed for str to int */
#define GUCEF_CORE_DVSTRUTILS_H
#endif /* GUCEF_CORE_DVSTRUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

  /* Do not use WIN32_LEAN_AND_MEAN because it will remove timeBeginPeriod() etc. */
  #undef  WIN32_LEAN_AND_MEAN
  #include <windows.h>                /* Windows API */
  #include <psapi.h>
  #include <powerbase.h>              /* needed for CPU stats */
  #undef min
  #undef max
  #define MAX_DIR_LENGTH MAX_PATH

  #include <WinSock2.h>

  #ifndef GUCEF_CORE_MSWINUTILS_H
  #include "gucefCORE_mswinutils.h"
  #define GUCEF_CORE_MSWINUTILS_H
  #endif /* GUCEF_CORE_MSWINUTILS_H? */

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

  #include <sys/times.h>
  #include <sys/types.h>
  #include <sys/stat.h>
  #include <sys/utsname.h>            /* uname(), the architecture of the machine */
  #include <limits.h>                 /* Linux OS limits */
  #include <dlfcn.h>                  /* dynamic linking utilities */
  #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    #include <mach-o/dyld.h>            /* the list of the loaded images */
    #include <string>
  #endif
  #include <dirent.h>
  #include <unistd.h>
  #include <signal.h>                 /* kill() */
  #include <errno.h>
  #if defined( __APPLE__ )
    #include <libproc.h>              /* proc_pidpath(), proc_listallpids(), proc_pidinfo() */
    #include <sys/sysctl.h>           /* sysctl(), sysctlbyname() */
    #include <sys/proc_info.h>
    #include <sys/proc.h>             /* SZOMB */
  #endif
  #define MAX_DIR_LENGTH PATH_MAX

#endif

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) )

  #include <pwd.h>                    /* the user database: getpwuid_r() */
  #include <unistd.h>                 /* geteuid() */
  #include <errno.h>
  #include <stdlib.h>                 /* malloc(), free() */

#endif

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

typedef CString::StringMap           TStringMap;
typedef CString::StringVector        TStringVector;
typedef CString::StringPair          TStringPair;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class GUCEF_HIDDEN CLogicModule : public CTSharedObjCreator< CLogicModule, MT::CNoLock >
{
    public:

    typedef CORE::CTSharedPtr< CLogicModule, MT::CNoLock >  CLogicModulePtr;
    typedef GUCEF::map< CString, TAnyPointer >              StringToAnyPointerMap;

    CString m_name;
    StringToAnyPointerMap m_functions;
    MT::CMutex m_lock;

    CLogicModule( void )
        : CTSharedObjCreator< CLogicModule, MT::CNoLock >( this )
        , m_name()
        , m_functions()
        , m_lock()
    {GUCEF_TRACE;
        
    }

    void
    RegisterFunction( const CString& name        ,
                      const TAnyPointer& funcPtr )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        m_functions[ name ] = funcPtr;    
    }

    TAnyPointer
    GetFunctionAddress( const CString& name )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );

        StringToAnyPointerMap::const_iterator i = m_functions.find( name );
        if ( i != m_functions.end() )
        {
            return (*i).second;
        }

        TAnyPointer ptr;
        ptr.funcPtr = 0;
        return ptr;
    }
};

typedef CLogicModule::CLogicModulePtr CLogicModulePtr;

/*--------------------------------------------------------------------------*/

class GUCEF_HIDDEN CModuleRegistry
{
    private:

    typedef GUCEF::map< CString, CLogicModulePtr >    StringToLogicModulePtrMap;

    StringToLogicModulePtrMap m_modules;
    MT::CMutex m_lock;

    public:

    CModuleRegistry( void )
        : m_modules()
        , m_lock()
    {GUCEF_TRACE;
        
    }

    void*
    RegisterModule( const CString& name )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );

        StringToLogicModulePtrMap::iterator i = m_modules.find( name );
        if ( i != m_modules.end() )
        {
            // already registered
            CLogicModulePtr& module = (*i).second;
            return module.GetPointerAlways();
        }

        // no such module yet, create it
        CLogicModulePtr module = CLogicModule::CreateSharedObj();
        if ( !module.IsNULL() )
            m_modules[ name ] = module;
        return module.GetPointerAlways();
    }

    void*
    GetModuleAddress( const CString& name )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );

        StringToLogicModulePtrMap::iterator i = m_modules.find( name );
        if ( i != m_modules.end() )
        {
            CLogicModulePtr& module = (*i).second;
            return module.GetPointerAlways();
        }
        return GUCEF_NULL;
    }

    CLogicModulePtr
    GetModuleForAddress( const void* sohandle )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );

        StringToLogicModulePtrMap::const_iterator i = m_modules.begin();
        while ( i != m_modules.end() )
        {
            const CLogicModulePtr& module = (*i).second;
            if ( module.GetPointerAlways() == sohandle )
            {
                return module;
            }
            ++i;
        }

        return CLogicModulePtr();
    }

    bool
    RegisterFunction( const void* sohandle             ,
                      const CString& functionName      ,
                      const TAnyPointer& staticAddress )
    {GUCEF_TRACE;

        CLogicModulePtr module = GetModuleForAddress( sohandle );
        if ( module.IsNULL() )
        {
            return false;
        }

        module->RegisterFunction( functionName, staticAddress );
        return true;
    }

    bool
    RegisterFunction( const CString& moduleName        ,
                      const CString& functionName      ,
                      const TAnyPointer& staticAddress )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );

        StringToLogicModulePtrMap::iterator i = m_modules.find( moduleName );
        if ( i != m_modules.end() )
        {
            CLogicModulePtr& module = (*i).second;
            if ( !module.IsNULL() )
            {
                module->RegisterFunction( functionName, staticAddress );
                return true;
            }
        }

        return false;
    }

    TAnyPointer
    GetFunctionAddress( const void* sohandle         ,
                        const CString& functionName  )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        
        CLogicModulePtr module = GetModuleForAddress( sohandle );
        if ( module.IsNULL() )
        {
            TAnyPointer ptr;
            ptr.funcPtr = 0;
            return ptr;
        }

        return module->GetFunctionAddress( functionName );
    }

    TAnyPointer
    GetFunctionAddress( const CString& moduleName    ,
                        const CString& functionName  )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );

        StringToLogicModulePtrMap::iterator i = m_modules.find( moduleName );
        if ( i != m_modules.end() )
        {
            CLogicModulePtr& module = (*i).second;
            if ( module.IsNULL() )
            {
                TAnyPointer ptr;
                ptr.funcPtr = 0;
                return ptr;
            }

            return module->GetFunctionAddress( functionName );
        }

        TAnyPointer ptr;
        ptr.funcPtr = 0;
        return ptr;
    }

};

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

MT::CMutex g_envOverridesLock;
CStringMap g_envOverrides;
CModuleRegistry g_moduleRegistry;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
SetEnv( const CString& key   ,
        const CString& value )
{GUCEF_TRACE;

    return GUCEFSetEnv( key.C_String(), value.C_String() );
}

/*--------------------------------------------------------------------------*/

bool
UnsetEnv( const CString& key )
{GUCEF_TRACE;

    if ( key.IsNULLOrEmpty() )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // an empty value removes the variable from the environment of the process
    return 0 == _putenv_s( key.C_String(), "" );

    #else

    return 0 == unsetenv( key.C_String() );

    #endif
}

/*--------------------------------------------------------------------------*/

bool
IsProcessExiting( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    typedef BOOLEAN ( NTAPI* TRtlDllShutdownInProgress )( void );
    static TRtlDllShutdownInProgress shutdownInProgress = reinterpret_cast< TRtlDllShutdownInProgress >(
        reinterpret_cast< void* >( ::GetProcAddress( ::GetModuleHandleW( L"ntdll.dll" ), "RtlDllShutdownInProgress" ) ) );
    return GUCEF_NULL != shutdownInProgress && FALSE != shutdownInProgress();

    #else

    return false;

    #endif
}

/*--------------------------------------------------------------------------*/

void
SetEnvOverride( const CString& key   ,
                const CString& value )
{GUCEF_TRACE;

    MT::CScopeMutex scopeLock( g_envOverridesLock );
    g_envOverrides[ key ] = value;
}

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP void
SetEnvOverrides( const CString& allKeysAndValues )
{GUCEF_TRACE;

    TStringMap envOverrides;
    TStringVector elements = allKeysAndValues.ParseElements( '\n', false );
    TStringVector::iterator i = elements.begin();
    while ( i != elements.end() )
    {
        Int32 sepIndex = (*i).HasChar( '=', 0, true );
        if ( sepIndex >= 0 )
        {
            envOverrides.insert( TStringPair( (*i).SubstrToIndex( sepIndex, true ), (*i).SubstrToIndex( sepIndex+1, false ) ) );
        }
        ++i;
    }

    {
        MT::CScopeMutex scopeLock( g_envOverridesLock );
        TStringMap::iterator n = envOverrides.begin();
        while ( n != envOverrides.end() )
        {
            g_envOverrides[ (*n).first ] = (*n).second;
            ++n;
        }
    }
}

/*--------------------------------------------------------------------------*/

CString
GetEnv( const CString& key )
{GUCEF_TRACE;

    if ( key.IsNULLOrEmpty() ) return CString();

    {
        MT::CScopeMutex scopeLock( g_envOverridesLock );
        TStringMap::iterator i = g_envOverrides.find( key );
        if ( i != g_envOverrides.end() )
        {
            // we only allow this right now since there is no way to override
            return (*i).second;
        }
    }
    return GUCEFGetEnv( key.C_String() );
}

/*-------------------------------------------------------------------------*/

/**
 *  Logs why a module could not be loaded and keeps the first such text as the reason to give the caller.
 *  The first attempt is the one that names the file as asked for, the later ones are variations on it.
 */
static void
ReportLoadFailure( CString* failureReason, const char* osReason )
{GUCEF_TRACE;

    CString reason = GUCEF_NULL == osReason ? CString( "unknown error" ) : CString( osReason );
    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "Loading a module reports error: " << reason );
    if ( GUCEF_NULL != failureReason && failureReason->IsNULLOrEmpty() )
        *failureReason = reason;
}

/*-------------------------------------------------------------------------*/

static void*
LoadModuleDynamiclyImp( const CString& filename, CString* failureReason )
{GUCEF_TRACE;

    // Check if the module is registered in our override registry
    void* modulePtr = g_moduleRegistry.GetModuleAddress( filename );
    if ( GUCEF_NULL != modulePtr )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "Module address obtained from local registry for: " + filename );
        return modulePtr;
    }

    CString fName;
    CString fileExt = ExtractFileExtention( filename );

    /*
     *  If no module extension was given we will add the O/S default
     */
    if ( fileExt.IsNULLOrEmpty() )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        fName = filename + ".dll\0";
        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )
        fName = filename + ".so\0";
        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
        fName = filename + ".dylib\0";
        #endif
    }

    const CString& theFilename = fName.IsNULLOrEmpty() ? filename : fName; 

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    modulePtr = (void*) ::dlopen( theFilename.C_String(), RTLD_NOW );
    if ( GUCEF_NULL == modulePtr )
    {
        ReportLoadFailure( failureReason, ::dlerror() );
    }
    if ( GUCEF_NULL == modulePtr )
    {
        // It is possible the load failed due to missing "lib" prefix on linux/android.
        // Check for this and compensate as needed
        CString fileOnly = ExtractFilename( theFilename );
        if ( 0 != fileOnly.HasSubstr( "lib" ) )
        {
            // No module name previous "lib" prefix was found, we will add one and try to load again
            fileOnly = "lib" + fileOnly;
            CString newFilePath = CombinePath( StripFilename( theFilename ), fileOnly );
            modulePtr = (void*) ::dlopen( newFilePath.C_String(), RTLD_NOW );
            if ( GUCEF_NULL == modulePtr )
            {
                ReportLoadFailure( failureReason, ::dlerror() );
            }
        }
    }

    // It is possible that per Linux fashion the module is actually in a /lib/ dir
    // while the current dir is pointing at a /bin/ dir due to the pattern of allowing
    // $MODULEDIR$ variable based loading. We check for that here as well.
    if ( GUCEF_NULL == modulePtr )
    {
        CString pathOnly = StripFilename( theFilename );
        if ( "bin" == LastSubDir( pathOnly ) )
        {
            pathOnly = CombinePath( StripLastSubDir( pathOnly ), "lib" );
            CString fileOnly = ExtractFilename( theFilename );
            CString newFilePath = CombinePath( pathOnly, fileOnly );

            modulePtr = (void*) ::dlopen( newFilePath.C_String(), RTLD_NOW );

            if ( GUCEF_NULL == modulePtr )
            {
                ReportLoadFailure( failureReason, ::dlerror() );

                // It is possible the load failed due to missing "lib" prefix on linux/android.
                // Check for this and compensate as needed
                if ( 0 != fileOnly.HasSubstr( "lib" ) )
                {
                    // No module name previous "lib" prefix was found, we will add one and try to load again
                    fileOnly = "lib" + fileOnly;
                    newFilePath = CombinePath( pathOnly, fileOnly );

                    modulePtr = (void*) ::dlopen( newFilePath.C_String(), RTLD_NOW );
                    if ( GUCEF_NULL == modulePtr )
                    {
                        ReportLoadFailure( failureReason, ::dlerror() );
                    }
                }
            }
        }
    }

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wFilename = ToWString( theFilename );

    // A file that is not a loadable image would otherwise raise a blocking "Bad Image" system dialog.
    // We want the failure reported to the caller instead, also in unattended runs.
    DWORD previousErrorMode = 0;
    BOOL errorModeChanged = ::SetThreadErrorMode( SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX, &previousErrorMode );
    modulePtr = (void*) ::LoadLibraryW( wFilename.c_str() );
    DWORD lastErrorCode = ::GetLastError();
    if ( errorModeChanged )
        ::SetThreadErrorMode( previousErrorMode, GUCEF_NULL );

    if GUCEF_PREDICT_FALSE( GUCEF_NULL == modulePtr )
    {
        ReportLoadFailure( failureReason, ( filename + ": LoadLibrary error code " + ToString( (UInt32) lastErrorCode ) ).C_String() );
    }

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    // Dynamic loading is not supported in Emscripten
    modulePtr = GUCEF_NULL;

    #endif

    return modulePtr;
}

/*--------------------------------------------------------------------------*/

void*
LoadModuleDynamicly( const CString& filename )
{GUCEF_TRACE;

    return LoadModuleDynamiclyImp( filename, GUCEF_NULL );
}

/*--------------------------------------------------------------------------*/

void*
LoadModuleDynamicly( const CString& filename, CString& failureReason )
{GUCEF_TRACE;

    failureReason.Clear();
    void* modulePtr = LoadModuleDynamiclyImp( filename, &failureReason );
    if ( GUCEF_NULL != modulePtr )
        failureReason.Clear();
    return modulePtr;
}

/*--------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

/**
 *  Gives the handle of a module that is loaded under this very name, null when it is not loaded.
 *  The number of references to the module stays what it was: the one that dlopen() takes is given back.
 */
static void*
GetLoadedModule( const char* moduleName )
{GUCEF_TRACE;

    void* modulePtr = (void*) ::dlopen( moduleName, RTLD_NOW | RTLD_NOLOAD );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    if ( GUCEF_NULL == modulePtr && GUCEF_NULL != moduleName )
    {
        // A library is found by its path on macOS, not by a name that is its own as on Linux: the name libX.dylib of a
        // library that is loaded as libX.0.1.0.0.dylib (a file of its own, libX.dylib, is a link to it) is found in the list of the
        // loaded images, by the file name, where the version in it may be left out
        const char* slash = ::strrchr( moduleName, '/' );
        const char* leaf = GUCEF_NULL != slash ? slash + 1 : moduleName;
        const size_t leafLen = ::strlen( leaf );
        static const char extension[] = ".dylib";
        static const size_t extensionLen = sizeof( extension ) - 1;
        if ( leafLen > extensionLen && 0 == ::memcmp( leaf + leafLen - extensionLen, extension, extensionLen ) )
        {
            const size_t stemLen = leafLen - extensionLen;
            const uint32_t imageCount = _dyld_image_count();
            for ( uint32_t i=0; i<imageCount && GUCEF_NULL == modulePtr; ++i )
            {
                const char* imageName = _dyld_get_image_name( i );
                if ( GUCEF_NULL == imageName )
                    continue;
                const char* imageSlash = ::strrchr( imageName, '/' );
                const char* imageLeaf = GUCEF_NULL != imageSlash ? imageSlash + 1 : imageName;
                const size_t imageLeafLen = ::strlen( imageLeaf );
                bool matches = ( imageLeafLen == leafLen ) && ( 0 == ::memcmp( imageLeaf, leaf, leafLen ) );
                if ( !matches && imageLeafLen > stemLen + 1 + extensionLen &&
                     0 == ::memcmp( imageLeaf, leaf, stemLen ) && '.' == imageLeaf[ stemLen ] &&
                     0 == ::memcmp( imageLeaf + imageLeafLen - extensionLen, extension, extensionLen ) )
                {
                    // the part between the name and the extension is a version: digits and dots
                    matches = true;
                    for ( size_t c = stemLen + 1; c < imageLeafLen - extensionLen; ++c )
                        matches = matches && ( ( imageLeaf[ c ] >= '0' && imageLeaf[ c ] <= '9' ) || '.' == imageLeaf[ c ] );
                }
                if ( matches )
                    modulePtr = (void*) ::dlopen( imageName, RTLD_NOW | RTLD_NOLOAD );
            }
        }
    }
    #endif

    if ( GUCEF_NULL != modulePtr )
        ::dlclose( modulePtr );
    return modulePtr;
}

#endif

/*--------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_C void*
GetModulePointer( const CString& moduleName )
{GUCEF_TRACE;

    if ( !moduleName.IsNULLOrEmpty() )
    {
        // check our overrides
        void* modulePtr = g_moduleRegistry.GetModuleAddress( moduleName );
        if ( GUCEF_NULL != modulePtr )
            return modulePtr;
    }

    // If no module name is passed we get the pointer to the main process module

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    if ( moduleName.IsNULLOrEmpty() )
        return GetLoadedModule( GUCEF_NULL );

    void* modulePtr = GetLoadedModule( moduleName.C_String() );
    if ( GUCEF_NULL != modulePtr )
        return modulePtr;

    // The same names are tried as LoadModuleDynamicly() does: the extension and the "lib" prefix can be left out,
    // and a module that is asked for in a "bin" directory can be in the "lib" directory beside it
    CString fileName = ExtractFilename( moduleName );
    if ( ExtractFileExtention( fileName ).IsNULLOrEmpty() )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
        fileName = fileName + ".dylib";
        #else
        fileName = fileName + ".so";
        #endif
    }
    CString path = StripFilename( moduleName );
    const bool isInBinDir = "bin" == LastSubDir( path );
    for ( UInt32 i=0; i<( isInBinDir ? 2U : 1U ) && GUCEF_NULL == modulePtr; ++i )
    {
        if ( 1 == i )
            path = CombinePath( StripLastSubDir( path ), "lib" );
        modulePtr = GetLoadedModule( ( path.IsNULLOrEmpty() ? fileName : CombinePath( path, fileName ) ).C_String() );
        if ( GUCEF_NULL == modulePtr && 0 != fileName.HasSubstr( "lib" ) )
        {
            const CString libFileName = "lib" + fileName;
            modulePtr = GetLoadedModule( ( path.IsNULLOrEmpty() ? libFileName : CombinePath( path, libFileName ) ).C_String() );
        }
    }
    return modulePtr;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( moduleName.IsNULLOrEmpty() )
        return (void*) ::GetModuleHandleW( GUCEF_NULL );
    std::wstring wModuleName = ToWString( moduleName );
    return (void*) ::GetModuleHandleW( wModuleName.c_str() );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    // Dynamic loading is not supported in Emscripten
    return GUCEF_NULL;

    #else
    #error Unsupported target platform
    #endif
}

/*--------------------------------------------------------------------------*/

void
UnloadModuleDynamicly( void *sohandle )
{GUCEF_TRACE;

    if ( GUCEF_NULL == sohandle )
        return;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    ::dlclose( sohandle );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ::FreeLibrary( (HMODULE)sohandle );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    // Dynamic unloading is not supported in Emscripten

    #else
    #error Unsupported target platform
    #endif
}

/*--------------------------------------------------------------------------*/

bool
IsFunctionOfModule( void* sohandle              ,
                    const CString& functionname ,
                    const TAnyPointer& function )
{GUCEF_TRACE;

    if ( GUCEF_NULL == sohandle || GUCEF_NULL == function.funcPtr )
        return false;

    // the functions of a module that is linked in are registered for it by name
    if ( GUCEF_NULL != g_moduleRegistry.GetFunctionAddress( sohandle, functionname ).funcPtr )
        return true;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    Dl_info moduleInfo;
    if ( 0 == ::dladdr( function.objPtr, &moduleInfo ) || GUCEF_NULL == moduleInfo.dli_fname )
        return true;
    // a module that is loaded has one handle, the reference that is taken for the comparison is given back
    void* owner = ::dlopen( moduleInfo.dli_fname, RTLD_LAZY | RTLD_NOLOAD );
    if ( GUCEF_NULL == owner )
        return true;
    ::dlclose( owner );
    return owner == sohandle;

    #else

    return true;

    #endif
}

/*--------------------------------------------------------------------------*/

TAnyPointer
GetFunctionAddress( void* sohandle              ,
                    const CString& functionname ,
                    UInt32 parambytes           )
{GUCEF_TRACE;

    /*
     *      Calling Convention      Internal*       MSVC DLL (w/ DEF)       MSVC DLL (dllexport)  	DMC DLL         MinGW DLL       BCC DLL
     *      __stdcall               _Function@n  	Function                _Function@n             _Function@n     Function@n      Function
     *      __cdecl                 _Function       Function                Function                Function        Function        _Function
     */
    TAnyPointer fptr;
    if GUCEF_PREDICT_FALSE( GUCEF_NULL == sohandle || functionname.IsNULLOrEmpty() )
    {
        fptr.funcPtr = 0;
        return fptr;
    }

    // Check if the function is registered in our override registry
    fptr = g_moduleRegistry.GetFunctionAddress( sohandle, functionname );
    if ( GUCEF_NULL != fptr.funcPtr )
    {
        return fptr;
    }

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    fptr.objPtr = dlsym( sohandle                ,
                         functionname.C_String() );
    return fptr;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    // In emscripten you will need dynamic linking enabled. Its not enabled by default
    // it becomes enabled by passing -s MAIN_MODULE when building
    // alas emscripten does not provide a good flag for us to key on so we create our own and
    // assume the build system will provide it as needed
    #ifdef GUCEF_EMSCRIPTEN_HAS_DYNAMIC_LINKING_SUPPORT

    fptr.objPtr = dlsym( sohandle                ,
                         functionname.C_String() );
    return fptr;

    #else

    fptr.objPtr = 0;
    return fptr;

    #endif

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    /*
     *      First we try a normal load using the given
     *      functionname.
     *
     *      Type: Function
     */
    fptr.funcPtr = (TDefaultFuncPtr) GetProcAddress( (HMODULE)sohandle       ,
                                                     functionname.C_String() );
    if ( fptr.funcPtr == GUCEF_NULL )
    {
        char buffer[ 1024 ];
        UInt32 len = functionname.Length();

        /*
         *      Maybe without the param bytes then :(
         *
         *      Type: _Function
         */
        strncpy( buffer+1, functionname.C_String(), len+1 );
        *buffer = '_';
        fptr.funcPtr = (TDefaultFuncPtr) GetProcAddress( (HMODULE)sohandle ,
                                                         buffer            );

        /*
         *      Try adding the param bytes value
         *      ... So much for naming conventions :/
         *
         *      Type: _Function@n
         */
        if ( fptr.funcPtr == GUCEF_NULL )
        {
            sprintf( buffer+len+1, "@%d", parambytes );
            fptr.funcPtr = (TDefaultFuncPtr) GetProcAddress( (HMODULE)sohandle ,
                                                             buffer            );

            /*
             *      Last but not least try..
             *
             *      Type: Function@n
             */
            if ( fptr.funcPtr == GUCEF_NULL )
            {
                fptr.funcPtr = (TDefaultFuncPtr) GetProcAddress( (HMODULE)sohandle ,
                                                                  buffer+1         );
            }
        }

    }
    return fptr;

    #else
    #error Unsupported target platform
    #endif
}

/*--------------------------------------------------------------------------*/

void*
RegisterStaticModule( const CString& name )
{GUCEF_TRACE;

    return g_moduleRegistry.RegisterModule( name );
}

/*--------------------------------------------------------------------------*/

void
RegisterStaticFunctionAddress( const void* sohandle             ,
                               const CString& functionName      ,
                               const TAnyPointer& staticAddress )
{GUCEF_TRACE;

    g_moduleRegistry.RegisterFunction( sohandle, functionName, staticAddress );
}

/*--------------------------------------------------------------------------*/

void
RegisterStaticFunctionAddress( const CString& moduleName        ,
                               const CString& functionName      ,
                               const TAnyPointer& staticAddress )
{GUCEF_TRACE;

    g_moduleRegistry.RegisterFunction( moduleName, functionName, staticAddress );
}

/*-------------------------------------------------------------------------*/

CString
GetHostname( void )
{GUCEF_TRACE;

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    // Use the POSIX function gethostname()
    char nameBuffer[ 256 ];
    if ( 0 == gethostname( nameBuffer, sizeof(nameBuffer) ) )
    {
        nameBuffer[ 255 ] = 0;
        return nameBuffer;
    }

#else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "GetHostname: Platform has no supported implementation" );

#endif

    return CString();
}

/*-------------------------------------------------------------------------*/

CString
GetUserNameFromEnvironment( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return GetEnv( "USERNAME" );
    #else
    CString name = GetEnv( "USER" );
    if ( name.IsNULLOrEmpty() )
        name = GetEnv( "LOGNAME" );
    return name;
    #endif
}

/*-------------------------------------------------------------------------*/

CString
GetDisplayNameFromGecos( const CString& gecos )
{GUCEF_TRACE;

    // The GECOS field is "Full Name,Room,Work phone,Home phone,Other": the full name is what comes before the first comma
    Int32 comma = gecos.HasChar( ',', 0, true );
    CString name = comma >= 0 ? gecos.SubstrToIndex( (UInt32) comma, true ) : gecos;
    return name.Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) )

/**
 *  The password database entry of the effective user: the login name and the GECOS field as they are in the database.
 *  getpwuid_r() is thread safe, the buffer grows when the entry does not fit.
 */
static bool GUCEF_HIDDEN
LookupCurrentUserEntry( CString& loginName, CString& gecos )
{GUCEF_TRACE;

    loginName.Clear();
    gecos.Clear();

    size_t bufferSize = 1024;
    #ifdef _SC_GETPW_R_SIZE_MAX
    long suggested = sysconf( _SC_GETPW_R_SIZE_MAX );
    if ( suggested > 0 && suggested < 65536 )
        bufferSize = (size_t) suggested;
    #endif

    const size_t maxBufferSize = 1024 * 1024;
    while ( bufferSize <= maxBufferSize )
    {
        char* buffer = (char*) malloc( bufferSize );
        if ( GUCEF_NULL == buffer )
            return false;

        struct passwd entry;
        struct passwd* found = GUCEF_NULL;
        int result = getpwuid_r( geteuid(), &entry, buffer, bufferSize, &found );
        if ( 0 == result && GUCEF_NULL != found )
        {
            if ( GUCEF_NULL != found->pw_name )
                loginName = found->pw_name;
            if ( GUCEF_NULL != found->pw_gecos )
                gecos = found->pw_gecos;
            free( buffer );
            return !loginName.IsNULLOrEmpty();
        }
        free( buffer );
        if ( ERANGE != result )
            return false;
        bufferSize *= 4;
    }
    return false;
}

#endif

/*-------------------------------------------------------------------------*/

CString
GetCurrentUserName( void )
{GUCEF_TRACE;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) )

    CString loginName, gecos;
    if ( LookupCurrentUserEntry( loginName, gecos ) )
        return loginName;
    return GetUserNameFromEnvironment();

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    WCHAR nameBuffer[ 257 ];
    DWORD nameLength = 257;
    if ( ::GetUserNameW( nameBuffer, &nameLength ) && nameLength > 1 )
    {
        // the length includes the terminating zero
        // the wide string is the boundary type of the Windows API and of the conversion function
        std::wstring wideName( nameBuffer, (size_t) nameLength - 1 );
        return ToUtf8String( wideName );
    }
    return GetUserNameFromEnvironment();

    #else

    // Android and WebAssembly have no user to speak of: the names there are those of an application sandbox or a browser
    return CString();

    #endif
}

/*-------------------------------------------------------------------------*/

CString
GetCurrentUserDisplayName( void )
{GUCEF_TRACE;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) )

    CString loginName, gecos;
    if ( LookupCurrentUserEntry( loginName, gecos ) )
        return GetDisplayNameFromGecos( gecos );
    return CString();

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // GetUserNameExW lives in secur32.dll, which is looked up here so that no import library is needed
    CString displayName;
    HMODULE security = ::LoadLibraryW( L"secur32.dll" );
    if ( GUCEF_NULL != security )
    {
        typedef BOOLEAN ( WINAPI *TGetUserNameExW )( int nameFormat, LPWSTR nameBuffer, PULONG size );
        TGetUserNameExW getUserNameEx = (TGetUserNameExW) ::GetProcAddress( security, "GetUserNameExW" );
        if ( GUCEF_NULL != getUserNameEx )
        {
            const int NameDisplayFormat = 3;     // EXTENDED_NAME_FORMAT::NameDisplay
            WCHAR nameBuffer[ 257 ];
            ULONG nameLength = 257;
            if ( getUserNameEx( NameDisplayFormat, nameBuffer, &nameLength ) && nameLength > 0 )
            {
                // here the length does not include the terminating zero
                std::wstring wideName( nameBuffer, (size_t) nameLength );
                displayName = ToUtf8String( wideName );
            }
        }
        ::FreeLibrary( security );
    }
    if ( displayName.IsNULLOrEmpty() )
        displayName = GetCurrentUserName();
    return displayName;

    #else

    return CString();

    #endif
}

/*-------------------------------------------------------------------------*/
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

// Helper function to get the parent process ID (PPID) of a given process ID (PID)
pid_t GUCEF_HIDDEN
GetParentPID( pid_t pid )
{GUCEF_TRACE;

    CString statFile = "/proc/" + ToString( pid ) + "/stat";
    CString statContent;
    if ( !LoadTextFileAsString( statFile, statContent ) )
        return -1;

    CString::StringVector statParts = statContent.ParseElements( ' ', false );
    if ( statParts.size() < 4 )
    {
        return -1;
    }
    return StringToInt32( statParts[3], -1 );
}

#endif
/*-------------------------------------------------------------------------*/
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

// Check if the process is running as a service under SysVinit
bool GUCEF_HIDDEN
IsRunningAsSysVinitService( pid_t pid )
{GUCEF_TRACE;

    CFileSystemIterator fsIterator;
    if ( fsIterator.FindFirst( "/etc/rc.d" ) )
    {
        do
        {
            CString path = "/etc/rc.d/" + fsIterator.GetResourceName();
            if ( FileExists( path ) )
            {
                std::ifstream file( path.C_String() );
                if ( file.is_open() )
                {
                    std::string line;
                    while ( std::getline( file, line ) )
                    {
                        if ( line.find( "pidfile" ) != std::string::npos && line.find( ToString( pid ) ) != std::string::npos )
                        {
                            file.close();
                            return true;
                        }
                    }
                    file.close();
                }
            }
        }
        while ( fsIterator.FindNext() );
    }

    return false;
}

#endif
/*-------------------------------------------------------------------------*/
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

// Check if the process is running as a service under Upstart
bool GUCEF_HIDDEN
IsRunningAsUpstartService( pid_t pid )
{GUCEF_TRACE;

    CFileSystemIterator fsIterator;
    if ( fsIterator.FindFirst( "/etc/init" ) )
    {
        do
        {
            CString path = "/etc/init/" + fsIterator.GetResourceName();
            if ( FileExists( path ) )
            {
                std::ifstream file( path.C_String() );
                if ( file.is_open() )
                {
                    std::string line;
                    while ( std::getline( file, line ) )
                    {
                        if ( line.find( "exec" ) != std::string::npos && line.find( ToString( pid ) ) != std::string::npos )
                        {
                            file.close();
                            return true;
                        }
                    }
                    file.close();
                }
            }
        }
        while ( fsIterator.FindNext() );
    }

    return false;
}

#endif
/*-------------------------------------------------------------------------*/
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

// Check if the process is running as a service under OpenRC
bool GUCEF_HIDDEN
IsRunningAsOpenRCService( pid_t pid )
{GUCEF_TRACE;

    CFileSystemIterator fsIterator;
    if ( fsIterator.FindFirst( "/etc/init.d" ) )
    {
        do
        {
            CString path = "/etc/init.d/" + fsIterator.GetResourceName();
            if ( FileExists( path ) )
            {
                std::ifstream file( path.C_String() );
                if ( file.is_open() )
                {
                    std::string line;
                    while ( std::getline( file, line ) )
                    {
                        if ( line.find( "pidfile" ) != std::string::npos && line.find( ToString( pid ) ) != std::string::npos )
                        {
                            file.close();
                            return true;
                        }
                    }
                    file.close();
                }
            }
        }
        while ( fsIterator.FindNext() );
    }

    return false;
}

#endif
/*-------------------------------------------------------------------------*/
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

// Check if the process is running as a service under systemd
bool GUCEF_HIDDEN
IsRunningAsSystemdService( pid_t pid )
{GUCEF_TRACE;

    pid_t ppid = GetParentPID( pid );
    while ( ppid > 1 )
    {
        CString cgroupFile = "/proc/" + ToString( ppid ) + "/cgroup";
        CString cgroupContent;
        if ( LoadTextFileAsString( cgroupFile, cgroupContent ) )
        {
            if ( cgroupContent.HasSubstr( "name=systemd" ) >  -1 )
            {
                return true;
            }
        }

        pid = ppid;
        ppid = GetParentPID( pid );
    }
    return false;
}

#endif
/*-------------------------------------------------------------------------*/
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

// Check if the process is running as a service under supervisord
bool GUCEF_HIDDEN
IsRunningAsSupervisordService( pid_t pid )
{GUCEF_TRACE;

    // Construct the path to the process's status file
    std::ostringstream statusFilePath;
    statusFilePath << "/proc/" << pid << "/status";

    // Open the status file
    std::ifstream statusFile(statusFilePath.str().c_str());
    if (!statusFile.is_open()) {
        return false;
    }

    // Read the file line by line
    std::string line;
    while (std::getline(statusFile, line)) {
        // Check if the line contains "PPid:"
        if (line.find("PPid:") == 0) {
            // Extract the parent process ID
            pid_t ppid = atoi(line.substr(6).c_str());

            // Construct the path to the parent process's cmdline file
            std::ostringstream ppidCmdlineFilePath;
            ppidCmdlineFilePath << "/proc/" << ppid << "/cmdline";

            // Open the parent process's cmdline file
            std::ifstream ppidCmdlineFile(ppidCmdlineFilePath.str().c_str());
            if (!ppidCmdlineFile.is_open()) {
                return false;
            }

            // Read the entire file content
            std::string ppidCmdline;
            std::getline(ppidCmdlineFile, ppidCmdline, '\0');

            // Close the file
            ppidCmdlineFile.close();

            // Check if the parent process's command line contains "supervisord"
            if (ppidCmdline.find("supervisord") != std::string::npos) {
                return true;
            }
        }
    }

    // Close the status file
    statusFile.close();

    return false;
}

#endif

/*-------------------------------------------------------------------------*/

bool
IsProcessRunningAsService( TProcessId pid )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ::SERVICE_STATUS_PROCESS serviceStatus;
    DWORD bytesNeeded = 0;

    ::SC_HANDLE scm = ::OpenSCManagerW( GUCEF_NULL, GUCEF_NULL, SC_MANAGER_ENUMERATE_SERVICE );
    if ( GUCEF_NULL == scm )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "IsRunningAsService: Failed to open Service Control Manager" );
        return false;
    }

    ::SC_HANDLE service;
    ::ENUM_SERVICE_STATUS_PROCESS enumStatus;
    DWORD bytesNeeded2 = 0;
    DWORD servicesReturned = 0;
    DWORD resumeHandle = 0;

    BOOL success = ::EnumServicesStatusExW(
        scm,
        SC_ENUM_PROCESS_INFO,
        SERVICE_WIN32,
        SERVICE_STATE_ALL,
        (LPBYTE)&enumStatus,
        sizeof(enumStatus),
        &bytesNeeded2,
        &servicesReturned,
        &resumeHandle,
        GUCEF_NULL
    );

    if ( FALSE == success && ::GetLastError() != ERROR_MORE_DATA )
    {
        ::CloseServiceHandle( scm );
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "IsRunningAsService: Failed to enumerate services" );
        return false;
    }

    BYTE* buffer = new BYTE[bytesNeeded2];
    success = ::EnumServicesStatusExW(
        scm,
        SC_ENUM_PROCESS_INFO,
        SERVICE_WIN32,
        SERVICE_STATE_ALL,
        buffer,
        bytesNeeded2,
        &bytesNeeded2,
        &servicesReturned,
        &resumeHandle,
        GUCEF_NULL
    );

    if ( FALSE == success )
    {
        delete[] buffer;
        ::CloseServiceHandle( scm );
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "IsRunningAsService: Failed to enumerate services  (2nd call)" );
        return false;
    }

    ::ENUM_SERVICE_STATUS_PROCESSW* services = (ENUM_SERVICE_STATUS_PROCESSW*) buffer;
    for ( DWORD i=0; i<servicesReturned; ++i )
    {
        if ( services[ i ].ServiceStatusProcess.dwProcessId == (DWORD) pid )
        {
            service = ::OpenServiceW( scm, services[ i ].lpServiceName, SERVICE_QUERY_STATUS );
            if ( GUCEF_NULL != service)
            {
                success = ::QueryServiceStatusEx( service, SC_STATUS_PROCESS_INFO, (LPBYTE)&serviceStatus, sizeof(SERVICE_STATUS_PROCESS), &bytesNeeded );
                ::CloseServiceHandle( service );
                if ( FALSE != success )
                {
                    bool result = (serviceStatus.dwCurrentState == SERVICE_RUNNING);
                    delete[] buffer;
                    ::CloseServiceHandle( scm );
                    return result;
                }
            }
        }
    }

    delete[] buffer;
    ::CloseServiceHandle( scm );
    return false;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    // On Linux there are multiple service managers, so we need to check for each one
    // or at least some popular ones. This code would need updating as new service managers are introduced
    return IsRunningAsSystemdService( pid ) ||
           IsRunningAsSysVinitService( pid ) ||
           IsRunningAsUpstartService( pid ) ||
           IsRunningAsOpenRCService( pid ) ||
           IsRunningAsSupervisordService( pid );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // The service manager of macOS is launchd, which is the parent of every job that it runs on its own account: the
    // daemons and agents. Processes that a user starts from a shell or from the desktop have another parent
    struct proc_bsdinfo bsdInfo;
    ::memset( &bsdInfo, 0, sizeof( bsdInfo ) );
    if ( (int) sizeof( bsdInfo ) != ::proc_pidinfo( pid, PROC_PIDTBSDINFO, 0, &bsdInfo, (int) sizeof( bsdInfo ) ) )
        return false;
    return 1 == bsdInfo.pbi_ppid;

    #else

    // platform not supported
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "IsRunningAsService: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
IsRunningAsService( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return IsProcessRunningAsService( ::GetCurrentProcessId() );
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    return IsProcessRunningAsService( ::getpid() );
    #else
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "IsRunningAsService: Platform has no supported implementation");
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

bool
IsRunningAsElevatedAdmin( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    static UInt8 g_isElevatedAdmin = 0; // tri-state: 0 = unknown, 1 = yes, 2 = no

    // Only check once
    // race condition is not a big deal, just slightly slower
    if ( 0 == g_isElevatedAdmin )
    {
        HANDLE hToken = GUCEF_NULL;
        BOOL openTokenSuccess = ::OpenProcessToken( ::GetCurrentProcess(), TOKEN_QUERY, &hToken );
        if ( 0 != openTokenSuccess ) 
        {
            TOKEN_ELEVATION elevation;
            DWORD dwSize = 0;
            BOOL bResult = ::GetTokenInformation( hToken, TokenElevation, &elevation, sizeof(elevation), &dwSize );
            if ( 0 != bResult ) 
            {                
                if ( elevation.TokenIsElevated != 0 )
                {
                    g_isElevatedAdmin = 1; // Running as elevated admin
                }
                else
                {
                    g_isElevatedAdmin = 2; // Not running as elevated admin
                }
            }
            CloseHandle( hToken );
        }
    }

    return 1 == g_isElevatedAdmin;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    // root is the elevated administrator of a Unix like system
    return 0 == ::geteuid();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "IsRunningAsElevatedAdmin: TODO" );
    return false;
    #else
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "IsRunningAsElevatedAdmin: Platform has no supported implementation" );
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

bool
GetExeImagePathForProcessId( TProcessId pid     ,
                             CString& imagePath )
{GUCEF_TRACE;

    if ( 0 == pid )
        return false;

    imagePath.Clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE handle = ::OpenProcess( PROCESS_QUERY_LIMITED_INFORMATION,
                                   FALSE,
                                   pid /* This is the PID, you can find one from windows task manager */
                                 );
    if ( GUCEF_NULL != handle )
    {
        // on success the size is the number of characters written, without the terminator; a buffer that is too small
        // fails with ERROR_INSUFFICIENT_BUFFER and is tried again with a larger one
        std::wstring outNameBuffer;
        outNameBuffer.resize( MAX_PATH );
        bool succeeded = false;
        for ( UInt32 attempt=0; attempt<8 && !succeeded; ++attempt )
        {
            DWORD buffSize = (DWORD) outNameBuffer.size();
            if ( FALSE != ::QueryFullProcessImageNameW( handle, 0, &outNameBuffer[0], &buffSize ) )
            {
                outNameBuffer.resize( buffSize );
                succeeded = true;
            }
            else
            if ( ERROR_INSUFFICIENT_BUFFER == ::GetLastError() )
                outNameBuffer.resize( outNameBuffer.size() * 2 );
            else
                break;
        }
        ::CloseHandle( handle );

        if ( succeeded )
        {
            imagePath = ToString( outNameBuffer );
            return true;
        }
    }
    return false;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // The system tells the path of the executable of any process that we are allowed to look at
    char pathBuffer[ PROC_PIDPATHINFO_MAXSIZE ];
    const int pathLength = ::proc_pidpath( pid, pathBuffer, sizeof( pathBuffer ) );
    if ( pathLength <= 0 )
        return false;
    pathBuffer[ pathLength < (int) sizeof( pathBuffer ) ? pathLength : (int) sizeof( pathBuffer ) - 1 ] = '\0';
    imagePath = pathBuffer;
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    // The following works on Linux 2.2 and later:
    // Intended to execute in user space

    char procInfoPath[ 64 ];
    sprintf( procInfoPath, "/proc/%d/exe", pid );

    CString procImagePath;
    UInt32 bufferSize = 1024;
    ssize_t bytesWritten = 0;
    while ( 0 == bytesWritten )
    {
        char* bufferPtr = procImagePath.Reserve( bufferSize );
        if ( GUCEF_NULL != bufferPtr )
        {
            bytesWritten = ::readlink( procInfoPath, bufferPtr, bufferSize );
            if ( bytesWritten <= 0 )
            {
                // Failed to read the link
                // this is expected for some OS level and zombie procs
                return false;
            }
            else
            if ( bytesWritten < bufferSize )
            {
                procImagePath.DetermineLength();
                imagePath = procImagePath;
                return true;
            }
            else
            {
                // May have suffered truncation. try again
                bufferSize += 1024;
                bytesWritten = 0;
            }
        }
        else
        {
            // bad alloc
            return false;
        }
    }

    return false;

    #else

    // platform not supported
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "GetExeImagePathForProcessId: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
GetExeNameForProcessId( TProcessId pid   ,
                        CString& exeName )
{GUCEF_TRACE;

    if ( 0 == pid )
        return false;

    exeName.Clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    return GetExeImagePathForProcessId( pid, exeName );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    CString symLinkPath;
    if ( GetExeImagePathForProcessId( pid, symLinkPath ) )
    {
        // The symlink can have the path prefixed from where the executable is linked
        // We just want the name itself
        exeName = ExtractFilename( symLinkPath );
        return true;
    }
    return false;

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "GetExeNameForProcessId: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CommandLineExecute( const CString& command ,
                    CString& result        ,
                    bool waitForExit       )
{GUCEF_TRACE;

    result.Clear();
    if ( command.IsNULLOrEmpty() )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE hPipeRead = GUCEF_NULL;
    HANDLE hPipeWrite = GUCEF_NULL;

    SECURITY_ATTRIBUTES saAttr = {sizeof(SECURITY_ATTRIBUTES)};
    saAttr.bInheritHandle = TRUE; // Pipe handles are inherited by child process.
    saAttr.lpSecurityDescriptor = GUCEF_NULL;

    // Create a pipe to get results from child's stdout.
    if ( FALSE == ::CreatePipe( &hPipeRead, &hPipeWrite, &saAttr, 0 ) )
    {
        return false;
    }

    STARTUPINFOW si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags     = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
    si.hStdOutput  = hPipeWrite;
    si.hStdError   = hPipeWrite;
    si.wShowWindow = SW_HIDE; // <- Prevents cmd window from flashing, this requires STARTF_USESHOWWINDOW in dwFlags.

    std::wstring wCommand = ToWString( command );
    PROCESS_INFORMATION pi;
    ZeroMemory(&pi, sizeof(pi));
    BOOL fSuccess = ::CreateProcessW( GUCEF_NULL, (LPWSTR) wCommand.c_str(), GUCEF_NULL, GUCEF_NULL, TRUE, CREATE_NEW_CONSOLE, GUCEF_NULL, GUCEF_NULL, &si, &pi );
    if ( FALSE == fSuccess )
    {
        ::CloseHandle( hPipeWrite );
        ::CloseHandle( hPipeRead );
        return false;
    }

    if ( waitForExit )
    {
        bool bProcessEnded = false;
        while ( !bProcessEnded )
        {
            // Give some timeslice (50 ms), so we won't waste 100% CPU.
            bProcessEnded = WaitForSingleObject( pi.hProcess, 50) == WAIT_OBJECT_0;

            // Even if process exited - we continue reading, if
            // there is some data available over pipe.
            for (;;)
            {
                char buf[1024];
                DWORD dwRead = 0;
                DWORD dwAvail = 0;

                if ( !::PeekNamedPipe( hPipeRead, GUCEF_NULL, 0, GUCEF_NULL, &dwAvail, GUCEF_NULL ) )
                    break;

                if (!dwAvail) // No data available, return
                    break;

                if ( !::ReadFile( hPipeRead, buf, SMALLEST( sizeof(buf)-1, dwAvail ), &dwRead, GUCEF_NULL ) || !dwRead )
                {
                    // Error, the child process might have ended
                    break;
                }

                buf[ dwRead ] = 0;
                result += buf;
            }
        }
    }

    ::CloseHandle( hPipeWrite );
    ::CloseHandle( hPipeRead );
    ::CloseHandle( pi.hProcess );
    ::CloseHandle( pi.hThread );
    return true;

    #else

    char buffer[ 128 ];
    result = "";
    FILE* pipe = popen( command.C_String(), "r" );
    if ( GUCEF_NULL == pipe )
        return false;

    try
    {
        while ( fgets( buffer, sizeof buffer, pipe ) != GUCEF_NULL )
        {
            result += buffer;
        }
    }
    catch ( const std::exception& e )
    {
        pclose( pipe );
        throw e;
    }
    catch ( ... )
    {
        pclose( pipe );
        throw;
    }
    pclose( pipe );
    return true;

    #endif
}

/*--------------------------------------------------------------------------*/

bool
GetProcessList( TProcessIdVector& processList )
{GUCEF_TRACE;

    processList.clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    DWORD reservedListSizeInBytes = 1024 * sizeof(DWORD);
    DWORD usedListSizeInBytes = 0;
    DWORD* win32ProcessList = GUCEF_NULL;
    do
    {
        DWORD* newWin32ProcessList = (DWORD*) realloc( win32ProcessList, reservedListSizeInBytes );
        if ( GUCEF_NULL == newWin32ProcessList )
        {
            if ( GUCEF_NULL != win32ProcessList )
                free( win32ProcessList );
            return false;
        }
        win32ProcessList = newWin32ProcessList;

        if ( 0 == ::EnumProcesses( win32ProcessList, reservedListSizeInBytes, &usedListSizeInBytes ) )
        {
            free( win32ProcessList );
            return false;
        }

        if ( reservedListSizeInBytes != usedListSizeInBytes )
        {
            break;
        }
        else
        {
            // Guestimate: just double the storage
            reservedListSizeInBytes *= 2;
        }
    }
    while ( true );

    UInt32 processCount = usedListSizeInBytes / sizeof(DWORD);
    processList.reserve( processCount );
    for ( UInt32 i=0; i<processCount; ++i )
    {
        processList.push_back( win32ProcessList[ i ] );
    }

    free( win32ProcessList );
    win32ProcessList = GUCEF_NULL;

    return true;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // the number of processes can change between asking for it and getting the list: leave room for new ones and try again when it was not enough
    // proc_listallpids() takes the size of the buffer in bytes and gives the number of process ids
    int expectedCount = ::proc_listallpids( GUCEF_NULL, 0 );
    if ( expectedCount <= 0 )
        return false;
    for ( int attempt=0; attempt<4; ++attempt )
    {
        const int capacity = expectedCount + 64;
        std::vector< pid_t > pids( capacity, 0 );
        const int count = ::proc_listallpids( &pids[ 0 ], (int) ( capacity * sizeof( pid_t ) ) );
        if ( count <= 0 )
            return false;
        if ( count < capacity )
        {
            processList.reserve( (size_t) count );
            for ( int i=0; i<count; ++i )
            {
                if ( pids[ i ] > 0 )
                    processList.push_back( pids[ i ] );
            }
            return true;
        }
        expectedCount *= 2;
    }
    return false;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    processList.reserve( 1024 );

    DIR* dp = ::opendir( "/proc/" );
    if ( GUCEF_NULL == dp )
        return false;

    struct dirent* dirFilesys = GUCEF_NULL;
    while ( GUCEF_NULL != ( dirFilesys = ::readdir( dp ) ) )
    {
        if ( dirFilesys->d_type == DT_DIR )
        {
            if ( 1 == IsANumber( dirFilesys->d_name ) )
            {
                Int32 parsedId = StringToInt32( dirFilesys->d_name, -1 );
                if ( parsedId > 0 )
                {
                    processList.push_back( (pid_t) parsedId );
                }
            }
        }
    }
    ::closedir( dp );

    return true;

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "GetProcessList: Platform has no supported implementation" );
    return false;

    #endif
}

/*--------------------------------------------------------------------------*/

bool
CheckOnProcessAliveStatus( TProcessId pid, bool& status )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // To get the alive status of another proc we need a handle to it
    HANDLE hProcess = ::OpenProcess( PROCESS_QUERY_INFORMATION,
                                    FALSE,
                                    pid );
    if ( GUCEF_NULL == hProcess )
    {
        DWORD errorCode = ::GetLastError();
        if ( ERROR_ACCESS_DENIED == errorCode )
        {
            // We are not allowed to open the process
            // this is expected for some OS level and zombie procs
            // We can use a more expensive way to check if the process is alive by going trough the process list and checking if a process with the given pid exists
            TProcessIdVector processList;
            if ( GetProcessList( processList ) )
            {
                TProcessIdVector::iterator i = processList.begin();
                while ( i != processList.end() )
                {
                    if ( (*i) == pid )
                    {
                        status = true;
                        return true;
                    }
                    ++i;
                }
            }
        }
        else
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CheckOnProcessAliveStatus: Failed to open handle to process with PID " + ToString( pid ) + " ErrorCode=" + ToString( (UInt32) errorCode ) );
        }
        return false;
    }

    status = true;
    DWORD exitCode = 0;
    if ( ( ::GetExitCodeProcess( hProcess, &exitCode ) == FALSE ) || exitCode != STILL_ACTIVE )
    {
        status = false;
    }

    ::CloseHandle( hProcess );
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    // If sig is 0, then no signal is sent, but existence and permission
    // checks are still performed; this can be used to check for the
    // existence of a process ID or process group ID that the caller is
    // permitted to signal.
    if ( ::kill( pid, 0 ) == 0 )
    {
        status = true;
        return true;
    }
    if ( ESRCH == errno )
    {
        // No such process: we determined that it is not alive
        status = false;
        return true;
    }
    if ( EPERM == errno )
    {
        // The process exists but we are not permitted to signal it
        status = true;
        return true;
    }
    return false;

    #else

    // platform not supported
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "CheckOnProcessAliveStatus: Platform has no supported implementation" );
    return false;

    #endif

}

/*--------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

/** The boot id of the system, read once: it does not change while the process runs */
static MT::CMutex g_bootIdLock;
static CString g_bootId;

#endif

/*--------------------------------------------------------------------------*/

bool
GetProcessInstanceId( TProcessId pid, CString& instanceId )
{GUCEF_TRACE;

    instanceId.Clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // the creation time of the process, in 100 ns units: another process with the same id has another one
    HANDLE hProcess = ::OpenProcess( PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid );
    if ( GUCEF_NULL == hProcess )
        return false;
    FILETIME creation, exitTime, kernel, user;
    const BOOL gotTimes = ::GetProcessTimes( hProcess, &creation, &exitTime, &kernel, &user );
    ::CloseHandle( hProcess );
    if ( FALSE == gotTimes )
        return false;
    const UInt64 ticks = ( ( (UInt64) creation.dwHighDateTime ) << 32 ) | (UInt64) creation.dwLowDateTime;
    instanceId = "win:" + ToString( ticks );
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // the boot (a pid of another boot is another process) and the start time of the process in clock ticks since the
    // boot: field 22 of /proc/<pid>/stat, counted after the ')' that ends the name, which may itself hold spaces
    CString bootId;
    {
        MT::CScopeMutex lock( g_bootIdLock );
        if ( g_bootId.IsNULLOrEmpty() )
        {
            FILE* boot = ::fopen( "/proc/sys/kernel/random/boot_id", "r" );
            if ( GUCEF_NULL != boot )
            {
                char text[ 64 ];
                if ( GUCEF_NULL != ::fgets( text, sizeof( text ), boot ) )
                {
                    char* end = text + strlen( text );
                    while ( end > text && ( '\n' == end[ -1 ] || '\r' == end[ -1 ] ) )
                        *--end = '\0';
                    g_bootId = text;
                }
                ::fclose( boot );
            }
        }
        bootId = g_bootId;
    }
    char statPath[ 64 ];
    ::snprintf( statPath, sizeof( statPath ), "/proc/%lu/stat", (unsigned long) pid );
    FILE* stat = ::fopen( statPath, "r" );
    if ( GUCEF_NULL == stat )
        return false;
    char line[ 1024 ];
    const size_t got = ::fread( line, 1, sizeof( line ) - 1, stat );
    ::fclose( stat );
    line[ got ] = '\0';
    const char* nameEnd = ::strrchr( line, ')' );
    if ( GUCEF_NULL == nameEnd )
        return false;
    // after ')': field 3 (the state) is the first, so the start time (field 22) is the 20th
    const char* field = nameEnd + 1;
    for ( UInt32 n=0; n<19 && GUCEF_NULL != field; ++n )
    {
        field = ::strchr( field + 1, ' ' );
    }
    if ( GUCEF_NULL == field )
        return false;
    ++field;
    const char* digitsEnd = field;
    while ( *digitsEnd >= '0' && *digitsEnd <= '9' )
        ++digitsEnd;
    if ( digitsEnd == field )
        return false;
    instanceId = "linux:" + bootId + ":" + CString( field, (UInt32) ( digitsEnd - field ) );
    return true;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // the start time of the process in seconds and microseconds
    struct proc_bsdinfo bsdInfo;
    if ( (int) sizeof( bsdInfo ) != ::proc_pidinfo( pid, PROC_PIDTBSDINFO, 0, &bsdInfo, (int) sizeof( bsdInfo ) ) )
        return false;
    instanceId = "macos:" + ToString( (UInt64) bsdInfo.pbi_start_tvsec ) + "." + ToString( (UInt64) bsdInfo.pbi_start_tvusec );
    return true;

    #else

    return false;

    #endif
}

/*--------------------------------------------------------------------------*/

namespace {

/*--------------------------------------------------------------------------*/

/**
 *  The number of BYTES of the text, without the null terminator. CString::Length() counts code points, which is fewer than
 *  the bytes for any text that is not pure ASCII (a path with a non-ASCII directory name, for example): only the byte count
 *  is right for strncmp, memcmp, and offsets into C_String().
 */
UInt32
ByteLengthOf( const CString& text )
{GUCEF_TRACE;

    const UInt32 byteSize = text.ByteSize();
    return byteSize > 0 ? byteSize - 1 : 0;
}

/*--------------------------------------------------------------------------*/

/** An image path as it is compared: one kind of separator, without the Linux " (deleted)" mark, case folded where the file system folds it */
CString
NormalizeImagePathForCompare( const CString& path )
{GUCEF_TRACE;

    CString normalized = path.ReplaceChar( '\\', '/' );

    static const char* const deletedMark = " (deleted)";
    const UInt32 markLength = (UInt32) strlen( deletedMark );
    const UInt32 normalizedBytes = ByteLengthOf( normalized );
    if ( normalizedBytes > markLength )
        if ( 0 == strcmp( normalized.C_String() + ( normalizedBytes - markLength ), deletedMark ) )
            normalized = normalized.CutChars( markLength, false );

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    normalized = normalized.Lowercase();
    #endif

    return normalized;
}

/*--------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

/** A process that ended but was not collected by its parent yet: it still has a pid and no longer runs */
bool
IsZombieProcess( TProcessId pid )
{GUCEF_TRACE;

    char statPath[ 64 ];
    sprintf( statPath, "/proc/%d/stat", (int) pid );

    FILE* statFile = ::fopen( statPath, "r" );
    if ( GUCEF_NULL == statFile )
        return false;

    char line[ 512 ];
    size_t got = ::fread( line, 1, sizeof( line ) - 1, statFile );
    ::fclose( statFile );
    line[ got ] = '\0';

    // "pid (name) S ...": the name can hold anything, including ')', so the state follows the last ')'
    const char* closer = ::strrchr( line, ')' );
    if ( GUCEF_NULL == closer || '\0' == closer[ 1 ] || '\0' == closer[ 2 ] )
        return false;
    return 'Z' == closer[ 2 ] || 'X' == closer[ 2 ] || 'x' == closer[ 2 ];
}

#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

/** A process that ended but was not collected by its parent yet: it still has a pid and no longer runs */
bool
IsZombieProcess( TProcessId pid )
{GUCEF_TRACE;

    struct kinfo_proc processInfo;
    ::memset( &processInfo, 0, sizeof( processInfo ) );
    size_t infoSize = sizeof( processInfo );
    int mib[ 4 ] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, (int) pid };
    if ( 0 != ::sysctl( mib, 4, &processInfo, &infoSize, GUCEF_NULL, 0 ) || 0 == infoSize )
        return false;
    return SZOMB == processInfo.kp_proc.p_stat;
}

#endif

/*--------------------------------------------------------------------------*/

/** Whether the process still runs. A process whose state cannot be determined counts as running */
bool
IsProcessStillRunning( TProcessId pid )
{GUCEF_TRACE;

    bool alive = true;
    if ( !CheckOnProcessAliveStatus( pid, alive ) )
        return true;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    if ( alive && IsZombieProcess( pid ) )
        return false;
    #endif

    return alive;
}

/*--------------------------------------------------------------------------*/

bool
WaitUntilProcessGone( TProcessId pid, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 startTicks = MT::PrecisionTickCount();
    for (;;)
    {
        if ( !IsProcessStillRunning( pid ) )
            return true;
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) >= timeoutInMs )
            return !IsProcessStillRunning( pid );
        MT::PrecisionDelay( 20 );
    }
}

/*--------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

BOOL CALLBACK
PostCloseToProcessWindow( HWND window, LPARAM processId )
{
    DWORD windowProcessId = 0;
    ::GetWindowThreadProcessId( window, &windowProcessId );
    if ( windowProcessId == (DWORD) processId )
        ::PostMessage( window, WM_CLOSE, 0, 0 );
    return TRUE;
}

#endif

/*--------------------------------------------------------------------------*/

}

/*--------------------------------------------------------------------------*/

TProcessId
GetOwnProcessId( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return (TProcessId) ::GetCurrentProcessId();
    #else
    return (TProcessId) ::getpid();
    #endif
}

/*--------------------------------------------------------------------------*/

bool
GetBrokenDownTime( const time_t& seconds, bool isUtc, struct tm& result )
{GUCEF_TRACE;

    ::memset( &result, 0, sizeof( result ) );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    return 0 == ( isUtc ? ::gmtime_s( &result, &seconds ) : ::localtime_s( &result, &seconds ) );

    #else

    struct tm* converted = isUtc ? ::gmtime_r( &seconds, &result ) : ::localtime_r( &seconds, &result );
    return GUCEF_NULL != converted;

    #endif
}

/*--------------------------------------------------------------------------*/

bool
FindProcessesByImagePath( const CString& imagePath   ,
                          TProcessImageMatch matchBy ,
                          TProcessIdVector& pids     )
{GUCEF_TRACE;

    pids.clear();
    if ( imagePath.IsNULLOrEmpty() )
        return false;

    TProcessIdVector processes;
    if ( !GetProcessList( processes ) )
        return false;

    // the system tells the path of an image without symbolic links: a path with one on the way (the temporary directory of
    // macOS is below one) is compared as what it names. A path that is not there is compared as it is
    CString resolvedPath;
    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    if ( PROCESSIMAGEMATCH_FILE_NAME != matchBy )
        ResolveRealPath( imagePath, resolvedPath );
    #endif

    CString wanted = NormalizeImagePathForCompare( resolvedPath.IsNULLOrEmpty() ? imagePath : resolvedPath );
    if ( PROCESSIMAGEMATCH_FILE_NAME == matchBy )
    {
        wanted = ExtractFilename( wanted );
    }
    else
    if ( PROCESSIMAGEMATCH_UNDER_DIRECTORY == matchBy )
    {
        while ( ByteLengthOf( wanted ) > 1 && '/' == wanted.C_String()[ ByteLengthOf( wanted ) - 1 ] )
            wanted = wanted.CutChars( 1, false );
        wanted += '/';
    }
    if ( wanted.IsNULLOrEmpty() )
        return false;

    for ( TProcessIdVector::const_iterator i = processes.begin(); i != processes.end(); ++i )
    {
        CString image;
        if ( !GetExeImagePathForProcessId( *i, image ) || image.IsNULLOrEmpty() )
            continue;

        CString candidate = NormalizeImagePathForCompare( image );
        bool matches = false;
        switch ( matchBy )
        {
            case PROCESSIMAGEMATCH_FILE_NAME:
            {
                matches = ExtractFilename( candidate ) == wanted;
                break;
            }
            case PROCESSIMAGEMATCH_UNDER_DIRECTORY:
            {
                matches = ByteLengthOf( candidate ) > ByteLengthOf( wanted ) && 0 == ::strncmp( candidate.C_String(), wanted.C_String(), ByteLengthOf( wanted ) );
                break;
            }
            default:
            {
                matches = candidate == wanted;
                break;
            }
        }
        if ( matches )
            pids.push_back( *i );
    }
    return true;
}

/*--------------------------------------------------------------------------*/

bool
RequestProcessGracefulStop( TProcessId pid )
{GUCEF_TRACE;

    if ( 0 == pid )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ::EnumWindows( PostCloseToProcessWindow, (LPARAM) pid );
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    return 0 == ::kill( (pid_t) pid, SIGTERM );

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "RequestProcessGracefulStop: Platform has no supported implementation" );
    return false;

    #endif
}

/*--------------------------------------------------------------------------*/

bool
TerminateProcessById( TProcessId pid          ,
                      bool graceful           ,
                      UInt32 gracePeriodInMs  ,
                      UInt32 hardWaitInMs     )
{GUCEF_TRACE;

    if ( 0 == pid )
        return false;

    if ( GetOwnProcessId() == pid )
        return false;

    if ( !IsProcessStillRunning( pid ) )
        return true;

    // a request that could not be delivered (not permitted) gets no waiting for an answer: the forced stop follows at once
    if ( graceful && RequestProcessGracefulStop( pid ) )
    {
        if ( WaitUntilProcessGone( pid, gracePeriodInMs ) )
            return true;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE handle = ::OpenProcess( PROCESS_TERMINATE, FALSE, pid );
    if ( GUCEF_NULL == handle )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TerminateProcessById: Failed to open process " << pid << " for termination, error " << (UInt32) ::GetLastError() );
        return !IsProcessStillRunning( pid );
    }
    ::TerminateProcess( handle, 1 );
    ::CloseHandle( handle );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    if ( 0 != ::kill( (pid_t) pid, SIGKILL ) && ESRCH != errno )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TerminateProcessById: Not permitted to end process " << pid << ", errno " << (Int32) errno );
        return false;
    }

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "TerminateProcessById: Platform has no supported implementation" );
    return false;

    #endif

    return WaitUntilProcessGone( pid, hardWaitInMs );
}

/*--------------------------------------------------------------------------*/

CProcessInformation::CProcessInformation( void )
    : m_commandLineArgs()
    , m_imagePath()
    , m_cStyleAccess()
{GUCEF_TRACE;

    memset( &m_cStyleAccess, 0, sizeof( m_cStyleAccess ) );
    m_cStyleAccess.commandLineArgs = m_commandLineArgs.C_String();
    m_cStyleAccess.commandLineArgsByteSize = 0;
}

/*--------------------------------------------------------------------------*/

CProcessInformation::~CProcessInformation()
{GUCEF_TRACE;

    Clear();
}

/*--------------------------------------------------------------------------*/

void
CProcessInformation::Clear( void )
{GUCEF_TRACE;

    memset( &m_cStyleAccess, 0, sizeof( m_cStyleAccess ) );
    m_commandLineArgs.Clear();
    m_imagePath.Clear();
}

/*--------------------------------------------------------------------------*/

void
CProcessInformation::SetImagePath( const CString& str )
{GUCEF_TRACE;

    m_imagePath = str;
    m_cStyleAccess.imagePath = m_imagePath.C_String();
    m_cStyleAccess.imagePathByteSize = m_imagePath.ByteSize();
}

/*--------------------------------------------------------------------------*/

CString&
CProcessInformation::GetImagePath( void )
{GUCEF_TRACE;

    return m_imagePath;
}

/*--------------------------------------------------------------------------*/

void
CProcessInformation::SetCommandLineArgs( const CString& str )
{GUCEF_TRACE;

    m_commandLineArgs = str;
    m_cStyleAccess.commandLineArgs = m_commandLineArgs.C_String();
    m_cStyleAccess.commandLineArgsByteSize = m_commandLineArgs.ByteSize();
}

/*--------------------------------------------------------------------------*/

CString&
CProcessInformation::GetCommandLineArgs( void )
{GUCEF_TRACE;

    return m_commandLineArgs;
}

/*--------------------------------------------------------------------------*/

const TProcessInformation&
CProcessInformation::GetCStyleAccess( void ) const
{GUCEF_TRACE;

    return m_cStyleAccess;
}

/*--------------------------------------------------------------------------*/

bool
CProcessInformation::TryGetProcessInformation( TProcessId pid            ,
                                               CProcessInformation& info )
{GUCEF_TRACE;

    if ( 0 != pid )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        // First open a handle to the other process

        CLIENT_ID clientId;
        clientId.UniqueThread = GUCEF_NULL;
        clientId.UniqueProcess = UlongToHandle( pid );

        OBJECT_ATTRIBUTES objAttribs;
        InitializeObjectAttributes( &objAttribs, GUCEF_NULL, 0, GUCEF_NULL, GUCEF_NULL );

        HANDLE hProcess = 0;
        ::NTSTATUS status = TryNtOpenProcess( &hProcess,
                                              (ACCESS_MASK) (PROCESS_VM_READ|PROCESS_QUERY_INFORMATION),
                                              &objAttribs,
                                              &clientId );
        if ( !WIN32_NT_SUCCESS( status ) || GUCEF_NULL == hProcess )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "ProcessInformation:TryGetProcessInformation: Failed to open handle to process" );
            return false;
        }

        // Now obtain basic starting off info about the process

        bool totalSuccess = true;

        PROCESS_BASIC_INFORMATION pbi;
        _RTL_USER_PROCESS_PARAMETERS* pv = GUCEF_NULL;
        _RTL_USER_PROCESS_PARAMETERS procParameters;
        memset( &procParameters, 0, sizeof( procParameters ) );

        ::NTSTATUS status2 = 0;
        PROCESSINFOCLASS procBasicInformation = PROCESSINFOCLASS::ProcessBasicInformation;
        status = TryNtQueryInformationProcess( hProcess, procBasicInformation, &pbi, sizeof(pbi), 0 );
        if ( WIN32_NT_SUCCESS( status ) )
        {
            // Now get the information we are after

            status = TryNtReadVirtualMemory( hProcess, (_PEB*)&pbi.PebBaseAddress->ProcessParameters, &pv, sizeof(pv), 0 );
            status2 = TryNtReadVirtualMemory( hProcess, pv, &procParameters, sizeof(procParameters), 0 );
            if ( WIN32_NT_SUCCESS( status ) && WIN32_NT_SUCCESS( status2 ) )
            {
                CDynamicBuffer buffer;
                if ( procParameters.CommandLine.Length > 0 )
                {
                    UInt32 strByteSize = ( procParameters.CommandLine.Length * sizeof(WCHAR) ) + sizeof(WCHAR);
                    if ( buffer.SetBufferSize( strByteSize, false, true ) )
                    {
                        buffer.SetDataSize( strByteSize );
                        wchar_t* cmdLineBuffer = buffer.AsTypePtr< wchar_t >();
                        status = TryNtReadVirtualMemory( hProcess, procParameters.CommandLine.Buffer, cmdLineBuffer, procParameters.CommandLine.Length, 0 );
                        if ( WIN32_NT_SUCCESS( status ) )
                        {
                            // set the null terminator
                            *(PWSTR)RtlOffsetToPointer( cmdLineBuffer, procParameters.CommandLine.Length ) = 0;

                            CVariant convertor;
                            convertor.LinkTo( cmdLineBuffer, buffer.GetDataSize(), GUCEF_DATATYPE_UTF16_STRING );
                            CString cmdLine = convertor.AsString();

                            // We only care about 'extra' params passed to a program not the default first argument on Windows which is automatically added
                            // this creates a asymmetrical relationship between setting and getting the command line which is platform specific, so we remove it
                            // we are already obtaining the image path anyway so that can be used to find the exe location
                            if ( !cmdLine.IsNULLOrEmpty() && cmdLine[ 0 ] == '"' )
                            {
                                cmdLine = cmdLine.CutEnvelopedSubstr( "\"", "\"", 0 );
                                if ( !cmdLine.IsNULLOrEmpty() && cmdLine[ 0 ] == ' ' )
                                    cmdLine = cmdLine.CutChars( 1, true, 0 );
                            }

                            info.SetCommandLineArgs( cmdLine );
                        }
                        else
                        {
                            totalSuccess = false;
                        }
                    }
                    else
                    {
                        totalSuccess = false;
                    }
                }
                if ( procParameters.ImagePathName.Length > 0 )
                {
                    UInt32 strByteSize = ( procParameters.ImagePathName.Length * sizeof(WCHAR) ) + sizeof(WCHAR);
                    if ( buffer.SetBufferSize( strByteSize, false, true ) )
                    {
                        buffer.SetDataSize( strByteSize );
                        wchar_t* imgPathBuffer = buffer.AsTypePtr< wchar_t >();
                        status = TryNtReadVirtualMemory( hProcess, procParameters.ImagePathName.Buffer, imgPathBuffer, procParameters.ImagePathName.Length, 0 );
                        if ( WIN32_NT_SUCCESS( status ) )
                        {
                            // set the null terminator
                            *(PWSTR)RtlOffsetToPointer( imgPathBuffer, procParameters.ImagePathName.Length ) = 0;

                            CVariant convertor;
                            convertor.LinkTo( imgPathBuffer, buffer.GetDataSize(), GUCEF_DATATYPE_UTF16_STRING );
                            info.SetImagePath( convertor.AsString() );
                        }
                        else
                        {
                            totalSuccess = false;
                        }
                    }
                    else
                    {
                        totalSuccess = false;
                    }
                }
            }
            else
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "ProcessInformation:TryGetProcessInformation: Failed TryNtReadVirtualMemory" );
            }
        }
        else
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "ProcessInformation:TryGetProcessInformation: Failed TryNtQueryInformationProcess" );
        }

        ::CloseHandle( hProcess );

        return totalSuccess;

        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

        bool totalSuccess = true;

        CString exeImagePath;
        if ( GetExeImagePathForProcessId( pid, exeImagePath ) )
            info.SetImagePath( exeImagePath );
        else
            totalSuccess = false;

        // KERN_PROCARGS2 gives: the argument count (an int), the path of the executable and its padding of null characters,
        // then the arguments as null terminated strings (the first one is the program as it was started), then the environment
        int mib[ 3 ] = { CTL_KERN, KERN_PROCARGS2, (int) pid };
        size_t argsSize = 0;
        if ( 0 == ::sysctl( mib, 3, GUCEF_NULL, &argsSize, GUCEF_NULL, 0 ) && argsSize > sizeof( int ) )
        {
            std::vector< char > args( argsSize, '\0' );
            if ( 0 == ::sysctl( mib, 3, &args[ 0 ], &argsSize, GUCEF_NULL, 0 ) && argsSize > sizeof( int ) )
            {
                int argc = 0;
                ::memcpy( &argc, &args[ 0 ], sizeof( int ) );
                const char* pos = &args[ 0 ] + sizeof( int );
                const char* end = &args[ 0 ] + argsSize;

                // skip the path of the executable and the null characters behind it
                while ( pos < end && '\0' != *pos )
                    ++pos;
                while ( pos < end && '\0' == *pos )
                    ++pos;

                CString::StringVector argVector;
                for ( int a=0; a<argc && pos < end; ++a )
                {
                    const char* argStart = pos;
                    while ( pos < end && '\0' != *pos )
                        ++pos;
                    argVector.push_back( CString( argStart, (UInt32) ( pos - argStart ) ) );
                    if ( pos < end )
                        ++pos;
                }

                // As on the other platforms we only give the 'extra' params passed to a program, not the program itself
                if ( argVector.size() > 1 )
                {
                    argVector.erase( argVector.begin() );
                    info.SetCommandLineArgs( ToString( argVector, ' ' ) );
                }
            }
            else
                totalSuccess = false;
        }
        else
            totalSuccess = false;

        return totalSuccess;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

        bool totalSuccess = true;

        CString exeImagePath;
        if ( GetExeImagePathForProcessId( pid, exeImagePath ) )
            info.SetImagePath( exeImagePath );
        else
            totalSuccess = false;

        CString cmdLineArgsPath = "/proc/" + ToString( pid ) + "/cmdline";

        // the /proc/<prodId>/cmdline data is an array of null terminated strings
        CDynamicBuffer cmdLineArgData;
        if ( cmdLineArgData.LoadContentFromFile( cmdLineArgsPath ) )
        {
            // We need to make sure we read beyond the null terminators or we wont get all the args
            CString::StringVector args = cmdLineArgData.ParseUtf8StringElements( '\0', false );
            if ( args.size() > 1 )
            {
                // We only care about 'extra' params passed to a program not the default first argument on Windows which is automatically added
                // this creates a asymmetrical relationship between setting and getting the command line which is platform specific, so we remove it
                // we are already obtaining the image path anyway so that can be used to find the exe location
                args.erase( args.begin() );

                CString cmdLineArgs = ToString( args, ' ' );
                info.SetCommandLineArgs( cmdLineArgs );
            }
        }
        else
            totalSuccess = false;

        return totalSuccess;

        #else

        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "ProcessInformation:TryGetProcessInformation: Platform has no supported implementation" );
        return false;

        #endif
    }

    return false;
}

/*--------------------------------------------------------------------------*/

CLogicalCpuDescription::CLogicalCpuDescription( void )
    : processor( 0 )
    , vendorId()
    , cpuFamily( 0 )
    , model( 0 )
    , modelName()
    , stepping( 0 )
    , cpuMhz( 0.0f )
    , cacheSizeInBytes( 0 )
    , physicalId( 0 )
    , siblings( 0 )
    , coreId( 0 )
    , cpuCores( 0 )
    , apicId( 0 )
    , initialApicId( 0 )
    , fpu( false )
    , fpuException( false )
    , cpuidLevel( 0 )
    , wp( false )
    , flags()
    , vmxFlags()
    , bugs()
    , bogomips( 0.0f )
    , clflushSize( 0 )
    , cacheAlignment( 0 )
    , addressSizes()
{GUCEF_TRACE;

}

/*--------------------------------------------------------------------------*/

bool
CLogicalCpuDescription::HasFlag( const CString& flag ) const
{GUCEF_TRACE;

    return flags.find( flag ) != flags.end();
}

/*--------------------------------------------------------------------------*/

namespace {

bool
IsCpuInfoSpace( char c )
{
    return ' ' == c || '\t' == c || '\r' == c || '\n' == c;
}

/*--------------------------------------------------------------------------*/

/** the text [begin,end) without surrounding white space */
CString
CpuInfoTrimmed( const char* begin, const char* end )
{
    while ( begin < end && IsCpuInfoSpace( *begin ) )
        ++begin;
    while ( end > begin && IsCpuInfoSpace( *( end-1 ) ) )
        --end;

    CString result;
    if ( end > begin )
        result.Set( begin, (UInt32) ( end - begin ) );
    return result;
}

/*--------------------------------------------------------------------------*/

void
CpuInfoSplitWords( const char* begin, const char* end, CString::StringSet& words )
{
    while ( begin < end )
    {
        while ( begin < end && IsCpuInfoSpace( *begin ) )
            ++begin;
        const char* wordStart = begin;
        while ( begin < end && !IsCpuInfoSpace( *begin ) )
            ++begin;
        if ( begin > wordStart )
        {
            CString word;
            word.Set( wordStart, (UInt32) ( begin - wordStart ) );
            words.insert( word );
        }
    }
}

/*--------------------------------------------------------------------------*/

UInt32
CpuInfoToUInt32( const CString& value )
{
    // sscanf does not read past the end of 'value': it is a terminated string
    long parsed = 0;
    if ( 1 != sscanf( value.C_String(), "%ld", &parsed ) || parsed < 0 )
        return 0;
    return (UInt32) parsed;
}

/*--------------------------------------------------------------------------*/

Float32
CpuInfoToFloat32( const CString& value )
{
    float parsed = 0.0f;
    if ( 1 != sscanf( value.C_String(), "%f", &parsed ) )
        return 0.0f;
    return parsed;
}

/*--------------------------------------------------------------------------*/

bool
CpuInfoToBool( const CString& value )
{
    return value.Equals( "yes", false ) || value.Equals( "true", false ) || value.Equals( "1", false );
}

/*--------------------------------------------------------------------------*/

/** Stores a key and value in the description, unknown keys are ignored. Returns whether the key was a known one. */
bool
SetCpuInfoField( CLogicalCpuDescription& cpu, const CString& key, const char* valueBegin, const char* valueEnd )
{
    if ( key.Equals( "flags" ) || key.Equals( "Features" ) )
    {
        CpuInfoSplitWords( valueBegin, valueEnd, cpu.flags );
        return true;
    }
    if ( key.Equals( "vmx flags" ) )
    {
        CpuInfoSplitWords( valueBegin, valueEnd, cpu.vmxFlags );
        return true;
    }
    if ( key.Equals( "bugs" ) )
    {
        CpuInfoSplitWords( valueBegin, valueEnd, cpu.bugs );
        return true;
    }

    const CString value = CpuInfoTrimmed( valueBegin, valueEnd );
    if ( key.Equals( "processor" ) )             cpu.processor = CpuInfoToUInt32( value );
    else if ( key.Equals( "vendor_id" ) )        cpu.vendorId = value;
    else if ( key.Equals( "cpu family" ) )       cpu.cpuFamily = CpuInfoToUInt32( value );
    else if ( key.Equals( "model" ) )            cpu.model = CpuInfoToUInt32( value );
    else if ( key.Equals( "model name" ) )       cpu.modelName = value;
    else if ( key.Equals( "stepping" ) )         cpu.stepping = CpuInfoToUInt32( value );
    else if ( key.Equals( "cpu MHz" ) )          cpu.cpuMhz = CpuInfoToFloat32( value );
    else if ( key.Equals( "cache size" ) )       cpu.cacheSizeInBytes = CpuInfoToUInt32( value ) * 1024;     // old convention: KB is 1024 bytes
    else if ( key.Equals( "physical id" ) )      cpu.physicalId = CpuInfoToUInt32( value );
    else if ( key.Equals( "siblings" ) )         cpu.siblings = CpuInfoToUInt32( value );
    else if ( key.Equals( "core id" ) )          cpu.coreId = CpuInfoToUInt32( value );
    else if ( key.Equals( "cpu cores" ) )        cpu.cpuCores = CpuInfoToUInt32( value );
    else if ( key.Equals( "apicid" ) )           cpu.apicId = CpuInfoToUInt32( value );
    else if ( key.Equals( "initial apicid" ) )   cpu.initialApicId = CpuInfoToUInt32( value );
    else if ( key.Equals( "fpu" ) )              cpu.fpu = CpuInfoToBool( value );
    else if ( key.Equals( "fpu_exception" ) )    cpu.fpuException = CpuInfoToBool( value );
    else if ( key.Equals( "cpuid level" ) )      cpu.cpuidLevel = CpuInfoToUInt32( value );
    else if ( key.Equals( "wp" ) )               cpu.wp = CpuInfoToBool( value );
    else if ( key.Equals( "bogomips" ) || key.Equals( "BogoMIPS" ) ) cpu.bogomips = CpuInfoToFloat32( value );
    else if ( key.Equals( "clflush size" ) )     cpu.clflushSize = CpuInfoToUInt32( value );
    else if ( key.Equals( "cache_alignment" ) )  cpu.cacheAlignment = CpuInfoToUInt32( value );
    else if ( key.Equals( "address sizes" ) )    cpu.addressSizes = value;
    else
        return false;

    return true;
}

}; /* anonymous namespace */

/*--------------------------------------------------------------------------*/

bool
ParseProcCpuInfo( const char* text                          ,
                  UInt32 textLength                         ,
                  TLogicalCpuDescriptionVector& descriptions )
{GUCEF_TRACE;

    if ( GUCEF_NULL == text || 0 == textLength )
        return false;

    bool foundCpu = false;
    bool sectionHasFields = false;
    CLogicalCpuDescription current;

    const char* const textEnd = text + textLength;
    const char* lineBegin = text;
    while ( lineBegin < textEnd )
    {
        const char* lineEnd = lineBegin;
        while ( lineEnd < textEnd && '\n' != *lineEnd )
            ++lineEnd;

        // An empty line ends the section of one logical CPU
        const CString line = CpuInfoTrimmed( lineBegin, lineEnd );
        if ( 0 == line.Length() )
        {
            if ( sectionHasFields )
            {
                descriptions.push_back( current );
                foundCpu = true;
            }
            current = CLogicalCpuDescription();
            sectionHasFields = false;
        }
        else
        {
            const char* colon = lineBegin;
            while ( colon < lineEnd && ':' != *colon )
                ++colon;
            if ( colon < lineEnd )
            {
                const CString key = CpuInfoTrimmed( lineBegin, colon );
                if ( SetCpuInfoField( current, key, colon+1, lineEnd ) )
                    sectionHasFields = true;
            }
        }

        lineBegin = lineEnd + 1;
    }

    if ( sectionHasFields )
    {
        descriptions.push_back( current );
        foundCpu = true;
    }
    return foundCpu;
}

/*--------------------------------------------------------------------------*/

bool
ParseProcCpuInfo( const CString& text                       ,
                  TLogicalCpuDescriptionVector& descriptions )
{GUCEF_TRACE;

    // Length() counts code points, the parser wants the bytes
    return ParseProcCpuInfo( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0, descriptions );
}

/*--------------------------------------------------------------------------*/

CString
GetPlatformName( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return "windows";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    return "android";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )
    return "macos";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS )
    return "ios";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS )
    return "ipados";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS )
    return "tvos";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS )
    return "visionos";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    return "wasm";
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_ARDUINO )
    return "arduino";
    #else
    return "linux";
    #endif
}

/*--------------------------------------------------------------------------*/

CString
NormalizeArchitectureName( const CString& name )
{GUCEF_TRACE;

    const CString lower = name.Lowercase();
    if ( lower == "x86_64" || lower == "amd64" || lower == "x64" )
        return "x86_64";
    if ( lower == "arm64" || lower == "aarch64" || lower == "arm64e" || lower == "aarch64_be" )
        return "arm64";
    if ( lower == "x86" || lower == "i386" || lower == "i486" || lower == "i586" || lower == "i686" || lower == "ia32" )
        return "x86";
    if ( lower == "wasm32" || lower == "wasm" )
        return "wasm32";
    if ( lower == "arm" || lower == "armhf" || lower == "armel" || ( lower.StartsWith( "armv" ) && lower.Length() >= 5 ) )
        return "arm";
    return lower;
}

/*--------------------------------------------------------------------------*/

CString
GetNativeArchitectureName( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    SYSTEM_INFO systemInfo;
    memset( &systemInfo, 0, sizeof( systemInfo ) );
    ::GetNativeSystemInfo( &systemInfo );
    switch ( systemInfo.wProcessorArchitecture )
    {
        case PROCESSOR_ARCHITECTURE_AMD64: return "x86_64";
        case PROCESSOR_ARCHITECTURE_ARM64: return "arm64";
        case PROCESSOR_ARCHITECTURE_INTEL: return "x86";
        case PROCESSOR_ARCHITECTURE_ARM:   return "arm";
        default: return CString();
    }

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    struct utsname systemName;
    memset( &systemName, 0, sizeof( systemName ) );
    if ( 0 != ::uname( &systemName ) )
        return CString();
    return NormalizeArchitectureName( systemName.machine );

    #else

    return CString();

    #endif
}

/*--------------------------------------------------------------------------*/

CString
GetArchitectureName( void )
{GUCEF_TRACE;

    #if defined( GUCEF_CPU_ARCHITECTURE )
      #if ( GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_AMD64 )
      return "x86_64";
      #elif ( GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_ARM64 )
      return "arm64";
      #elif ( GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_X86 )
      return "x86";
      #elif ( GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_ARM )
      return "arm";
      #elif ( GUCEF_CPU_ARCHITECTURE == GUCEF_CPU_ARCHITECTURE_WASM )
      return "wasm32";
      #else
      return "avr";
      #endif
    #else

    // a build for an architecture this module has no name for in its platform header (riscv, ppc, mips, ...): the
    // machine says. A 32 bit process of such a system is not told apart from a 64 bit one here
    return GetNativeArchitectureName();

    #endif
}

/*--------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

/** The registry of the machine has a key per logical processor: it is where Windows keeps what it reports about them */
static std::wstring
CpuRegistryKey( UInt32 processor )
{GUCEF_TRACE;

    return ToWString( CString( "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\" ) + UInt32ToString( processor ) );
}

/*--------------------------------------------------------------------------*/

static bool
ReadCpuRegistryString( UInt32 processor, const wchar_t* valueName, CString& value )
{GUCEF_TRACE;

    wchar_t buffer[ 256 ] = { 0 };
    DWORD sizeInBytes = sizeof( buffer ) - sizeof( wchar_t );
    if ( ERROR_SUCCESS != ::RegGetValueW( HKEY_LOCAL_MACHINE, CpuRegistryKey( processor ).c_str(), valueName, RRF_RT_REG_SZ, GUCEF_NULL, buffer, &sizeInBytes ) )
        return false;
    value = ToString( buffer );
    return true;
}

/*--------------------------------------------------------------------------*/

static bool
ReadCpuRegistryDword( UInt32 processor, const wchar_t* valueName, UInt32& value )
{GUCEF_TRACE;

    DWORD data = 0;
    DWORD sizeInBytes = sizeof( data );
    if ( ERROR_SUCCESS != ::RegGetValueW( HKEY_LOCAL_MACHINE, CpuRegistryKey( processor ).c_str(), valueName, RRF_RT_REG_DWORD, GUCEF_NULL, &data, &sizeInBytes ) )
        return false;
    value = (UInt32) data;
    return true;
}

#endif

/*--------------------------------------------------------------------------*/

bool
GetLogicalCpuDescriptions( TLogicalCpuDescriptionVector& descriptions )
{GUCEF_TRACE;

    descriptions.clear();

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    FILE* procCpuInfoFile = fopen( "/proc/cpuinfo", "r" );
    if ( GUCEF_NULL == procCpuInfoFile )
        return false;

    // The size of a proc file is reported as 0: read until the end
    CString text;
    char buffer[ 4096 ];
    size_t bytesRead = 0;
    while ( 0 != ( bytesRead = fread( buffer, 1, sizeof(buffer), procCpuInfoFile ) ) )
        text.Append( buffer, (UInt32) bytesRead );
    fclose( procCpuInfoFile );

    return ParseProcCpuInfo( text, descriptions );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // macOS has no table of text for this: what there is comes out of sysctl, per machine. Every logical cpu gets the same description
    const UInt32 logicalCount = GetLogicalCPUCount();
    if ( 0 == logicalCount )
        return false;

    CLogicalCpuDescription prototype;
    char textValue[ 256 ];
    size_t size = sizeof( textValue );
    if ( 0 == ::sysctlbyname( "machdep.cpu.vendor", textValue, &size, GUCEF_NULL, 0 ) )
        prototype.vendorId = textValue;
    size = sizeof( textValue );
    if ( 0 == ::sysctlbyname( "machdep.cpu.brand_string", textValue, &size, GUCEF_NULL, 0 ) )
        prototype.modelName = textValue;

    int intValue = 0;
    size = sizeof( intValue );
    if ( 0 == ::sysctlbyname( "machdep.cpu.family", &intValue, &size, GUCEF_NULL, 0 ) )
        prototype.cpuFamily = (UInt32) intValue;
    size = sizeof( intValue );
    if ( 0 == ::sysctlbyname( "machdep.cpu.model", &intValue, &size, GUCEF_NULL, 0 ) )
        prototype.model = (UInt32) intValue;
    size = sizeof( intValue );
    if ( 0 == ::sysctlbyname( "machdep.cpu.stepping", &intValue, &size, GUCEF_NULL, 0 ) )
        prototype.stepping = (UInt32) intValue;
    size = sizeof( intValue );
    if ( 0 == ::sysctlbyname( "machdep.cpu.cache.size", &intValue, &size, GUCEF_NULL, 0 ) )
        prototype.cacheSizeInBytes = (UInt32) intValue * 1024;
    size = sizeof( intValue );
    if ( 0 == ::sysctlbyname( "hw.cachelinesize", &intValue, &size, GUCEF_NULL, 0 ) )
        prototype.cacheAlignment = prototype.clflushSize = (UInt32) intValue;
    size = sizeof( intValue );
    if ( 0 == ::sysctlbyname( "machdep.cpu.core_count", &intValue, &size, GUCEF_NULL, 0 ) )
        prototype.cpuCores = (UInt32) intValue;
    size = sizeof( intValue );
    if ( 0 == ::sysctlbyname( "machdep.cpu.thread_count", &intValue, &size, GUCEF_NULL, 0 ) )
        prototype.siblings = (UInt32) intValue;

    // the frequency, in Hz: only Intel Macs tell it
    UInt64 frequencyInHz = 0;
    size = sizeof( frequencyInHz );
    if ( 0 == ::sysctlbyname( "hw.cpufrequency", &frequencyInHz, &size, GUCEF_NULL, 0 ) )
        prototype.cpuMhz = (Float32) ( frequencyInHz / 1000000.0 );

    // the feature names: the instruction set, spelled in lower case as the other platforms spell them
    static const char* const featureKeys[] = { "machdep.cpu.features", "machdep.cpu.leaf7_features", "machdep.cpu.extfeatures" };
    for ( size_t k=0; k<sizeof( featureKeys ) / sizeof( featureKeys[ 0 ] ); ++k )
    {
        char featureText[ 2048 ];
        size = sizeof( featureText );
        if ( 0 == ::sysctlbyname( featureKeys[ k ], featureText, &size, GUCEF_NULL, 0 ) )
        {
            CString::StringVector features = CString( featureText ).Lowercase().ParseElements( ' ', false );
            for ( size_t f=0; f<features.size(); ++f )
            {
                if ( !features[ f ].IsNULLOrEmpty() )
                    prototype.flags.insert( features[ f ] );
            }
        }
    }

    for ( UInt32 i=0; i<logicalCount; ++i )
    {
        CLogicalCpuDescription description( prototype );
        description.processor = i;
        descriptions.push_back( description );
    }
    return true;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // Windows reports the vendor, the model name and the speed of every logical processor in the registry
    const UInt32 logicalCount = GetLogicalCPUCount();
    if ( 0 == logicalCount )
        return false;

    for ( UInt32 i=0; i<logicalCount; ++i )
    {
        CLogicalCpuDescription description;
        description.processor = i;
        ReadCpuRegistryString( i, L"VendorIdentifier", description.vendorId );
        ReadCpuRegistryString( i, L"ProcessorNameString", description.modelName );
        UInt32 megaHertz = 0;
        if ( ReadCpuRegistryDword( i, L"~MHz", megaHertz ) )
            description.cpuMhz = (Float32) megaHertz;
        descriptions.push_back( description );
    }
    return true;

    #else

    return false;

    #endif
}

/*--------------------------------------------------------------------------*/

/** Takes the clock of one more core into the lowest and highest one, 0 being no clock */
static void
AddCoreClock( UInt32 megaHertz, UInt32& slowestMHz, UInt32& fastestMHz )
{GUCEF_TRACE;

    if ( 0 == megaHertz )
        return;
    if ( 0 == slowestMHz || megaHertz < slowestMHz )
        slowestMHz = megaHertz;
    if ( megaHertz > fastestMHz )
        fastestMHz = megaHertz;
}

/*--------------------------------------------------------------------------*/

bool
GetCpuCoreMaxClocks( UInt32& slowestMHz, UInt32& fastestMHz )
{GUCEF_TRACE;

    slowestMHz = 0;
    fastestMHz = 0;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // in kHz per logical processor; one that is off line has no file
    const long configuredCount = ::sysconf( _SC_NPROCESSORS_CONF );
    for ( long i=0; i<configuredCount; ++i )
    {
        char path[ 96 ];
        sprintf( path, "/sys/devices/system/cpu/cpu%ld/cpufreq/cpuinfo_max_freq", i );
        FILE* clockFile = fopen( path, "r" );
        if ( GUCEF_NULL == clockFile )
            continue;
        unsigned long kiloHertz = 0;
        if ( 1 == fscanf( clockFile, "%lu", &kiloHertz ) )
            AddCoreClock( (UInt32) ( kiloHertz / 1000 ), slowestMHz, fastestMHz );
        fclose( clockFile );
    }

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    UInt64 frequencyInHz = 0;
    size_t size = sizeof( frequencyInHz );
    if ( 0 == ::sysctlbyname( "hw.cpufrequency_max", &frequencyInHz, &size, GUCEF_NULL, 0 ) )
        AddCoreClock( (UInt32) ( frequencyInHz / 1000000 ), slowestMHz, fastestMHz );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    GUCEF::vector< PROCESSOR_POWER_INFORMATION > powerInfo( GetLogicalCPUCount() );
    if ( !powerInfo.empty() )
    {
        memset( &powerInfo[ 0 ], 0, sizeof( PROCESSOR_POWER_INFORMATION ) * powerInfo.size() );
        if ( 0 == ::CallNtPowerInformation( ProcessorInformation, GUCEF_NULL, 0, &powerInfo[ 0 ], (ULONG) ( sizeof( PROCESSOR_POWER_INFORMATION ) * powerInfo.size() ) ) )
        {
            for ( size_t i=0; i<powerInfo.size(); ++i )
                AddCoreClock( (UInt32) powerInfo[ i ].MaxMhz, slowestMHz, fastestMHz );
        }
    }

    #endif

    if ( 0 == fastestMHz )
    {
        TLogicalCpuDescriptionVector descriptions;
        GetLogicalCpuDescriptions( descriptions );
        for ( size_t i=0; i<descriptions.size(); ++i )
            AddCoreClock( (UInt32) descriptions[ i ].cpuMhz, slowestMHz, fastestMHz );
    }
    return fastestMHz > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
