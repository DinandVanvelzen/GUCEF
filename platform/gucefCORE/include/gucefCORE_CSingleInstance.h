/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *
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

#ifndef GUCEF_CORE_CSINGLEINSTANCE_H
#define GUCEF_CORE_CSINGLEINSTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One running instance of a program per user and name, and a way for the instances that start later to hand their
 *  command line to the one that runs.
 *
 *  The instance that gets the lock is the primary. The lock is an exclusive lock of the operating system on a lock
 *  file (flock() on POSIX, LockFileEx() on Windows), so it ends with the process, also after a crash, and a file that
 *  a dead instance left behind never blocks the next one. A secondary instance appends one record with its arguments
 *  to the command file next to the lock file (under a short lock of the file, so records of several secondaries never
 *  mix) and ends; the primary takes the pending records with PollForwardedArguments(), on its own pulse.
 *
 *  A record is a header with the time (UTC in milliseconds) and the length in bytes of each argument followed by the
 *  arguments, so any argument survives: spaces, quotes, line breaks, any language. Records that are older than the
 *  start of the primary (left by a primary that is gone) are dropped. The command file is emptied when the primary
 *  takes the records, and a secondary refuses to add to a file that is larger than MaxCommandFileSize.
 *
 *  The files are in a folder of the user (the runtime folder of the session where there is one, else a folder in the
 *  temp directory that only the user can use); another folder can be given. An instance is for one thread at a time.
 */
class GUCEF_CORE_PUBLIC_CPP CSingleInstance
{
    public:

    /** The command lines that were received, one entry per record */
    typedef GUCEF::vector< CProcess::TStringVector > TArgumentsVector;

    /** The largest command file a secondary adds to, in bytes: a primary that does not poll cannot make it grow without end */
    static const UInt32 MaxCommandFileSize = 1048576;

    /** The most arguments of one record */
    static const UInt32 MaxArgumentsPerRecord = 1024;

    /**
     *  @param name                 the name of the program: the characters other than letters, digits, '.', '-' and '_' are replaced
     *  @param lockFolderNativePath the native path of the folder the files are in, empty for the folder of the user
     */
    explicit CSingleInstance( const CString& name, const CString& lockFolderNativePath = CString() );

    /** Releases the lock when this instance is the primary */
    ~CSingleInstance();

    /**
     *  Takes the lock, without waiting.
     *  @return true when this instance is the primary (also when it was already), false when another one is
     */
    bool TryBecomePrimary( void );

    bool IsPrimary( void ) const;

    /** Gives the lock up: another instance can become the primary. Does nothing for a secondary */
    void Release( void );

    /**
     *  Queues the arguments for the primary. For the instance that is not the primary; the primary is not told to
     *  look, it polls. The arguments are what a program gets after its own name.
     *  @return true when the record was written whole
     */
    bool ForwardArguments( const CProcess::TStringVector& args );

    /**
     *  For the primary: takes the records that were forwarded since the last call and appends the arguments of each to
     *  received. When there is nothing, the cost is one look at the size of the command file and nothing is allocated.
     *  @return true when at least one record was added
     */
    bool PollForwardedArguments( TArgumentsVector& received );

    /** The native path of the lock file; empty when the folder is not usable (yet) */
    const CString& GetLockFilePath( void ) const;

    /** The native path of the command file; empty when the folder is not usable (yet) */
    const CString& GetCommandFilePath( void ) const;

    /** The file name part of a program name, as the constructor makes it */
    static CString MakeFileSafeName( const CString& name );

    /** The bytes of one record of a command line made at the given time, as a secondary writes it */
    static CString MakeRecord( Int64 utcTimeInMs, const CProcess::TStringVector& args );

    private:

    CSingleInstance( const CSingleInstance& src );              /**< not implemented */
    CSingleInstance& operator=( const CSingleInstance& src );   /**< not implemented */

    bool EnsureFolder( void );

    bool ParseRecords( const char* data, UInt32 size, TArgumentsVector& received ) const;

    CString m_name;
    CString m_folder;
    CString m_lockFilePath;
    CString m_commandFilePath;
    bool m_folderGiven;
    bool m_folderReady;
    bool m_isPrimary;
    Int64 m_lockHandle;                         /**< the descriptor or handle of the lock file, -1 for none */
    Int64 m_primaryStartUtcMs;
    GUCEF::vector< char > m_readBuffer;         /**< kept between polls */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CSINGLEINSTANCE_H ? */
