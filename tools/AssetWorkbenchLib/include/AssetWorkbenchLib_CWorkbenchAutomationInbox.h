/*
 *  AssetWorkbenchLib: the inbox that runs commands of the automation of the workbench on the main thread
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPUMPEDOBSERVER_H
#include "CPumpedObserver.h"
#define GUCEF_CORE_CPUMPEDOBSERVER_H
#endif /* GUCEF_CORE_CPUMPEDOBSERVER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H
#include "AssetWorkbenchLib_CWorkbenchAutomationCommand.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H ? */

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

class CWorkbenchAutomation;

/**
 *  Runs commands of the automation on the thread of a pulse generator, the main thread of the workbench, between frames.
 *
 *  Post() may be called on any thread: it copies the command into the mailbox of this pumped observer and returns; no thread
 *  waits. At the next pulse the commands that waited are run in the order they were posted, each with the author it carries
 *  (CWorkbenchAutomation::CAuthorScope), and completed through CWorkbenchAutomationCommand::Complete(). A command whose
 *  caller asked to cancel it is not run. Close(), and the destruction of the inbox, cancel the commands that still wait and
 *  refuse new ones.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAutomationInbox : public CORE::CPumpedObserver
{
    public:

    /** The event of the mail of a command */
    static const CORE::CEvent CommandEvent;

    static void RegisterEvents( void );

    /** 'automation' is not owned and has to be there as long as the inbox; the pulse generator is that of the main thread */
    CWorkbenchAutomationInbox( CWorkbenchAutomation& automation, CORE::PulseGeneratorPtr pulseGenerator );

    /** On the pulse generator of CCoreGlobal */
    explicit CWorkbenchAutomationInbox( CWorkbenchAutomation& automation );

    virtual ~CWorkbenchAutomationInbox() GUCEF_VIRTUAL_OVERRIDE;

    /** Any thread: copies the command into the inbox. False when the inbox is closed: the command is then cancelled */
    bool Post( const CWorkbenchAutomationCommand& command );

    /** Cancels the commands that wait and refuses new ones */
    void Close( void );

    bool IsClosed( void ) const;

    /** The number of commands run, on the main thread */
    UInt32 GetExecutedCount( void ) const;

    /** The facade the commands run on; on the main thread */
    CWorkbenchAutomation& GetAutomation( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPumpedNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    void Run( CWorkbenchAutomationCommand& command );

    CWorkbenchAutomationInbox( const CWorkbenchAutomationInbox& src );
    CWorkbenchAutomationInbox& operator=( const CWorkbenchAutomationInbox& src );

    private:

    CWorkbenchAutomation& m_automation;
    mutable MT::CMutex m_closeLock;
    bool m_closed;
    UInt32 m_executed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H ? */
