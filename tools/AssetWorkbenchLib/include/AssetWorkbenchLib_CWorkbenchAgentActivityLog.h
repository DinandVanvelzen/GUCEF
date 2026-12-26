/*
 *  AssetWorkbenchLib: the calls of agents as the person sees them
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What agents did in the running workbench, newest first, at most MaxEntries lines: one per call, with its outcome, the
 *  change it made and what it touched. Fed on the main thread by CWorkbenchAgentAccess from the requests of the server and
 *  the turns of the session tools. Names of bones, clips and assets come from packs: they are shortened and stripped of
 *  control characters. Not thread safe.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAgentActivityLog
{
    public:

    static const UInt32 MaxEntries = 300;
    static const UInt32 MaxNameCharacters = 64;

    class ASSETWORKBENCHLIB_PUBLIC_CPP SEntry
    {
        public:

        UInt32 serial;                      /**< names the entry while it is kept */
        CORE::CDateTime timeUtc;
        CORE::CString key;                  /**< MakeKey() of the request, empty for a line of the host */
        CORE::CString clientName;
        CORE::CString tool;                 /**< empty for a line that is no tool call */
        CORE::CString arguments;            /**< the redacted preview of the audit */
        CORE::CString outcome;              /**< "running", "waiting for you", "ok", or the error code with its reason */
        CORE::CString change;               /**< the change in words */
        UInt64 durationMs;
        bool running;
        bool failed;
        CORE::CString mode;                 /**< what Show switches to, empty to stay */
        CORE::CString::StringVector joints; /**< what Show selects */
        CORE::CString clip;                 /**< what Show plays: a clip id */
        CORE::CString assetPath;            /**< the asset the call worked on */
        UInt64 rigStep;                     /**< the first step of the rig edit history the call made, 0 for none */
        UInt64 clipStep;                    /**< the first step of the clip history the call made, 0 for none */

        SEntry( void );

        bool CanShow( void ) const;

        bool CanUndo( void ) const;
    };
    typedef GUCEF::vector< SEntry > TEntryVector;

    CWorkbenchAgentActivityLog( void );

    ~CWorkbenchAgentActivityLog();

    static CORE::CString MakeKey( UInt64 channelId, const CORE::CString& requestId );

    /** A new line; the oldest one goes when there are too many */
    SEntry& Add( const CORE::CString& key = CORE::CString::Empty );

    /** The newest line of the request, GUCEF_NULL when there is none */
    SEntry* Find( const CORE::CString& key );

    /** The line of the request, a new one when there is none */
    SEntry& GetOrAdd( const CORE::CString& key );

    const SEntry* FindSerial( UInt32 serial ) const;

    UInt32 GetCount( void ) const;

    /** The newest line has index 0 */
    const SEntry& GetAt( UInt32 index ) const;

    void Clear( void );

    /** Goes up with every change: a form looks at it to know whether to show the lines again */
    UInt32 GetRevision( void ) const;

    void Touch( void );

    /** A name from a pack or a client for people: no control characters, at most MaxNameCharacters characters */
    static CORE::CString CleanName( const CORE::CString& name );

    /** The change a call of a session tool asks for, in words; empty for a call that changes nothing */
    static CORE::CString DescribeChange( const CORE::CString& tool, const CORE::CDataNode& arguments );

    /** Sets the change and what Show selects from a call */
    static void Describe( const CORE::CString& tool, const CORE::CDataNode& arguments, SEntry& entry );

    private:

    CWorkbenchAgentActivityLog( const CWorkbenchAgentActivityLog& src );
    CWorkbenchAgentActivityLog& operator=( const CWorkbenchAgentActivityLog& src );

    TEntryVector m_entries;                 /**< oldest first */
    UInt32 m_nextSerial;
    UInt32 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H ? */
