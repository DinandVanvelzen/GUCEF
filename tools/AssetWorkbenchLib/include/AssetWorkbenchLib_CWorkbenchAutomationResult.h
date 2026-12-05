/*
 *  AssetWorkbenchLib: the outcome of a call of the automation of the workbench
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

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
 *  The outcome of a call of CWorkbenchAutomation: a status, a message for a person, structured values and an optional picture.
 *  A command of the automation inbox completes its future with a copy of it as the data of the task.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAutomationResult : public CORE::CICloneable
{
    public:

    enum EStatus
    {
        STATUS_OK = 0               ,   /**< done */
        STATUS_STARTED              ,   /**< started: the work goes on after the call (automatic weights, a cook, a photo) */
        STATUS_INVALID_ARGUMENT     ,   /**< an argument is not valid */
        STATUS_NOT_FOUND            ,   /**< a named bone, joint, mode or asset is not there */
        STATUS_NOT_POSSIBLE         ,   /**< not possible in the state of the session (nothing open, no rig edit, busy) */
        STATUS_FAILED               ,   /**< tried and failed; the message says why */
        STATUS_NOT_OWN_CHANGE       ,   /**< an agent asked to undo or redo a change of someone else */
        STATUS_WRONG_THREAD         ,   /**< called on a thread that is not the main thread */
        STATUS_CANCELLED                /**< cancelled before it ran */
    };

    static const char* GetStatusName( EStatus status );

    /** OK and STARTED */
    static bool IsSuccess( EStatus status );

    static const char* CloneableTypeName( void );

    CWorkbenchAutomationResult( void );

    CWorkbenchAutomationResult( const CWorkbenchAutomationResult& src );

    virtual ~CWorkbenchAutomationResult() GUCEF_VIRTUAL_OVERRIDE;

    CWorkbenchAutomationResult& operator=( const CWorkbenchAutomationResult& src );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Sets the status and the message; returns the status */
    EStatus Set( EStatus newStatus, const CORE::CString& newMessage );

    EStatus status;
    CORE::CString message;
    CORE::CDataNode values;             /**< what the call answers, as a tree of named values */
    IMAGE::TPixelMapPtr picture;        /**< a picture the call made, NULL for none */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONRESULT_H ? */
