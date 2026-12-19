/*
 *  AssetWorkbenchLib: the stage of a shell, made and given back through the backend of its window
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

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
 *  Makes a stage with CIWorkbenchStageBackend::CreateStage() and gives it back with DestroyStage() when it goes, so that a class can
 *  hold its stage as a member that outlives the members that were made with it. The stage is not initialized by this.
 *
 *  The backend is the one given, else the backend of the default cook target of the registry of CWorkbenchGlobal, else the first
 *  one the registry lists. Without any backend there is no stage (GetStage() is NULL).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchStageOwner
{
    public:

    CWorkbenchStageOwner( CIWorkbenchStageBackend* backend, const CORE::CString& stageName );

    ~CWorkbenchStageOwner();

    /** The backend that made the stage; NULL when there is none */
    CIWorkbenchStageBackend* GetBackend( void ) const;

    /** NULL when no backend was found */
    CIWorkbenchStage* GetStage( void ) const;

    private:

    CWorkbenchStageOwner( const CWorkbenchStageOwner& src );
    CWorkbenchStageOwner& operator=( const CWorkbenchStageOwner& src );

    private:

    CIWorkbenchStageBackend* m_backend;
    CIWorkbenchStage* m_stage;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEOWNER_H ? */
