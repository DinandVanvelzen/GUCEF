/*
 *  GucefArchiver: Tool to manipulate archives
 *
 *  Copyright (C) 1998 - 2024.  Dinand Vanvelzen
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

#ifndef GUCEFARCHIVER_H
#define GUCEFARCHIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#include "gucefCORE_CEventAggregateTrigger.h"
#define GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#endif /* GUCEF_CORE_CEVENTAGGREGATETRIGGER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class GucefArchiver : public CORE::CObservingNotifier
{
    public:

    GucefArchiver( void );
    virtual ~GucefArchiver();

    bool PerformWork( void );

    /**
     *  Builds an archive of the type given by the parameter archiveType (or the extension of the file) from the files of a directory.
     *  Parameters: create=<archive file>, input=<directory>, archiveType, compression=none|deflate|<family/type of a codec>,
     *  compressionLevel, scope=block|stream (guppack only).
     */
    bool CreateArchive( void );

    /**
     *  Makes a delta pack (a .guppackdelta file) from two roots: delta=<output file>, base=<root>, result=<root>. A root is a
     *  directory, a guppack file or an archive of a type that the VFS has a plugin for. See PrintHelp() for the options:
     *  the identity of roots that are not packs, how their content is cut and stored, the signature, the protection and the keys.
     */
    bool DeltaArchive( void );

    /** Prints the header, the binding, the statistics and the entries of a pack or a delta pack, never key material: inspect=<file> */
    bool InspectArchive( void );

    /**
     *  The block level update: apply=<delta pack>, target=<pack file or directory>, out=<path, or in place>. A delta that makes a
     *  signed pack is applied to a pack, one that makes a directory to a directory or a pack. The trust is given as for inspect.
     */
    bool ApplyDelta( void );

    /** Compacts a pack and the delta packs over it into one pack: compact=<output pack>, base=<pack>, layers=<delta packs, comma separated>, and the options of PrintHelp() */
    bool CompactPack( void );

    /** Completes or takes back an update that was cut: recover=<pack file or directory> */
    bool RecoverUpdate( void );

    void PrintHelp( void );

    /** writes lines to the console and the log */
    void Say( const CORE::CString& text );

    void SetConsoleAccess( CORE::CPlatformNativeConsoleLogger& console );

    void SetParams( const CORE::CValueList& keyValueList );

    /** 0 when the work succeeded, 1 when it did not; the exit code of the tool */
    int GetExitCode( void ) const;

    private:

    typedef CORE::CTEventHandlerFunctor< GucefArchiver > TEventCallback;

    void RegisterEventHandlers( void );

    void OnWorkStartTrigger( CORE::CNotifier* notifier    ,
                             const CORE::CEvent& eventId  ,
                             CORE::CICloneable* eventData );


    CORE::CEventAggregateTrigger m_workStartTrigger;
    CORE::CPlatformNativeConsoleLogger* m_console;
    CORE::CValueList m_params;
    int m_exitCode;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEFARCHIVER_H ? */

/*-------------------------------------------------------------------------*/
