/*
 *  AssetWorkbenchLib_TestApp: Tests of the open pack project and its history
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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTPACKPROJECTSESSION_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTPACKPROJECTSESSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A session with a copy of the example project of AssetConverterLib on the disk, for the tests of the pack designer */
class CPackSessionBench : public GUCEF::CORE::CObserver
{
    public:

    GUCEF::ASSETWORKBENCH::CPackProjectSession session;
    GUCEF::ASSETCONVERTER::CPackProjectOperationResult result;    /**< of the last Edit() or Run() */
    GUCEF::CORE::CString folder;                                  /**< of the project, on the disk */
    GUCEF::CORE::CString lastMessage;
    GUCEF::UInt32 projectChanges;
    GUCEF::UInt32 planChanges;
    GUCEF::UInt32 finishedOperations;
    GUCEF::UInt32 finishedPublications;
    GUCEF::UInt32 messages;

    CPackSessionBench( void );

    virtual ~CPackSessionBench();

    /** The plugins that a build of the example needs */
    static bool LoadBuildPlugins( void );

    /** Copies the example, with several items more when 'extraItems' is not 0, and opens it */
    bool SetUp( const GUCEF::CORE::CString& name, GUCEF::UInt32 extraItems = 0 );

    GUCEF::CORE::CString GetProjectFile( void ) const;

    /** Runs an operation with JSON arguments */
    bool Run( const GUCEF::CORE::CString& operation, const GUCEF::CORE::CString& argumentsAsJson, const GUCEF::CORE::CString& author = "user" );

    /** packproject_items_edit with "apply" and one JSON object of a change */
    bool EditItem( const GUCEF::CORE::CString& changeAsJson );

    /** packproject_edit with "apply" and one JSON object of a change */
    bool Edit( const GUCEF::CORE::CString& changeAsJson );

    /** The project as text, to compare */
    GUCEF::CORE::CString GetText( void ) const;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackSessionBench( const CPackSessionBench& src );              /**< not implemented */
    CPackSessionBench& operator=( const CPackSessionBench& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Tests the open pack project and its history */
void PerformPackProjectSessionTests( void );

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTPACKPROJECTSESSION_H ? */
