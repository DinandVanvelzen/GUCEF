/*
 *  AssetWorkbenchLib: a command for the automation of the workbench, run on the main thread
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H
#include "AssetWorkbenchLib_CWorkbenchAutomationResult.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H ? */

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
class CWorkbenchAutomationInbox;

/**
 *  A command for CWorkbenchAutomationInbox: made on any thread, copied into the inbox by Post(), and run on the main thread
 *  between frames with the author it carries. A derived class implements Execute() with calls of the facade and implements
 *  Clone(); it does not override GetCloneableTypeName(), the inbox recognises commands by the name of this class.
 *
 *  The command carries its completion target. By default that is a CORE::CFutureResultSource: Complete() ends its future
 *  with a copy of the result as the data of the task, whatever the status of the result; a command that was not run (the
 *  inbox closed, the caller asked to cancel) ends it as cancelled. A caller with another completion target overrides
 *  Complete() and Cancel(). Copies share the future.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAutomationCommand : public CORE::CICloneable
{
    public:

    static const char* CloneableTypeName( void );

    /** 'name' names the command in the log */
    explicit CWorkbenchAutomationCommand( const CORE::CString& name );

    CWorkbenchAutomationCommand( const CWorkbenchAutomationCommand& src );

    /** A copy that waits in the inbox and goes without being run cancels its future */
    virtual ~CWorkbenchAutomationCommand() GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    const CORE::CString& GetName( void ) const;

    /** The author the edits of the command are kept with: CRigEditHistory::UserAuthor or CWorkbenchAutomation::MakeAgentAuthor() */
    void SetAuthor( const CORE::CString& author );
    const CORE::CString& GetAuthor( void ) const;

    /** The future the command completes */
    CORE::CFutureResult GetFuture( void ) const;

    /** Whether the caller asked to cancel the command: it is then not run */
    virtual bool IsCancellationRequested( void ) const;

    /** On the main thread: the work, with the facade; the outcome goes into 'result' */
    virtual void Execute( CWorkbenchAutomation& automation, CWorkbenchAutomationResult& result ) = 0;

    /** On the main thread after Execute(): hands the result to the completion target */
    virtual void Complete( const CWorkbenchAutomationResult& result );

    /** The command is not run: ends the completion target as cancelled, with the reason */
    virtual void Cancel( const CORE::CString& reason );

    protected:

    CWorkbenchAutomationCommand& operator=( const CWorkbenchAutomationCommand& src );

    private:

    friend class CWorkbenchAutomationInbox;

    CORE::CString m_name;
    CORE::CString m_author;
    CORE::CFutureResultSource m_completion;
    bool m_armed;                               /**< the copy in the inbox: going without being run cancels the future */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H ? */
