/*
 *  PatchSetGenerator: command line publisher of gucefPATCHER releases
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef PATCHSETGENERATOR_CPATCHSETGENERATORAPP_H
#define PATCHSETGENERATOR_CPATCHSETGENERATORAPP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHSETGENERATOR {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The commands of the PatchSetGenerator tool over PATCHER::CReleasePublisher: keygen, publish, promote, rotate-key,
 *  revoke-key, verify-repo, prune and show (see README.md beside the tool). Directories of the operating system that a command names are mounted in the
 *  VFS of CVfsGlobal for the run; the publisher sees only VFS paths. The private key file is read and written as a
 *  file of the operating system with owner-only access (PATCHER::CReleaseSigningKey).
 *
 *  Exit codes: ExitOk, ExitFailure when the command failed, ExitUsage when the command line is not one.
 */
class CPatchSetGeneratorApp
{
    public:

    static const Int32 ExitOk = 0;
    static const Int32 ExitFailure = 1;
    static const Int32 ExitUsage = 2;
    static const char* AppName;                         /**< "PatchSetGenerator" */

    /** @param arguments the arguments without the program path (CORE::GetProcessArguments()) */
    explicit CPatchSetGeneratorApp( const CORE::CString::StringVector& arguments );

    ~CPatchSetGeneratorApp();

    /** False for a command line that is not one; the reason was logged */
    bool ParseCommandLine( void );

    static void LogUsage( void );

    bool IsHelpRequested( void ) const;

    const CORE::CString& GetBootstrapConfigFile( void ) const;

    const CORE::CString& GetLogFile( void ) const;

    Int32 GetMinimalLogLevel( void ) const;

    /** Loads the plugins a command needs from the directory of the tool when the bootstrap configuration did not */
    void EnsurePlugins( void );

    /** Runs the command; the exit code of the tool */
    Int32 Run( void );

    /** Unmounts what the command mounted */
    void Unmount( void );

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TOptionMap;

    CPatchSetGeneratorApp( const CPatchSetGeneratorApp& src );              /**< not implemented */
    CPatchSetGeneratorApp& operator=( const CPatchSetGeneratorApp& src );   /**< not implemented */

    Int32 RunKeygen( void );
    Int32 RunPublicKey( void );
    Int32 RunPublish( void );
    Int32 RunPromote( void );
    Int32 RunRotateKey( void );
    Int32 RunRevokeKey( void );
    Int32 RunVerifyRepository( void );
    Int32 RunSignDocument( const CORE::CString& kindName );
    Int32 RunVerifyDocument( const CORE::CString& kindName );
    Int32 RunPrune( void );
    Int32 RunShow( void );

    bool HasOption( const CORE::CString& name ) const;
    CORE::CString GetOption( const CORE::CString& name ) const;
    const CORE::CString::StringVector& GetOptions( const CORE::CString& name ) const;
    bool GetUInt64Option( const CORE::CString& name, UInt64 defaultValue, UInt64& value ) const;
    bool RequireOptions( const char* const* names, UInt32 count ) const;

    /** Mounts a directory of the operating system; its VFS path into vfsPath */
    bool MountDirectory( const CORE::CString& directory, bool writeable, bool create, CORE::CString& vfsPath );

    /** Mounts the directory of a file of the operating system; the VFS path of the file into vfsPath */
    bool MountFileDirectory( const CORE::CString& file, bool writeable, CORE::CString& vfsPath );

    /** The trusted keys of --public-key files and --public-key-hex values */
    bool LoadTrustedKeys( PATCHER::CTrustedKeySet& keys, bool needOne = true );

    /** The key id and the 64 hex digits of the public key of a key given as --<prefix>-public-key (file) or --<prefix>-public-key-hex */
    bool LoadSingleKey( const CORE::CString& fileOption, const CORE::CString& hexOption, CORE::CString& publicKeyHex );

    /** Splits "--name=value" arguments of the command line into name and value */
    static bool SplitAssignment( const CORE::CString& argument, CORE::CString& name, CORE::CString& value );

    static CORE::CString MakeAbsolute( const CORE::CString& path );

    CORE::CString::StringVector m_arguments;
    CORE::CString m_command;
    TOptionMap m_options;
    CORE::CString::StringVector m_mounts;
    UInt32 m_mountCounter;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHSETGENERATOR */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PATCHSETGENERATOR_CPATCHSETGENERATORAPP_H ? */
