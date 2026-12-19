/*
 *  AssetWorkbenchLib: a model prepared on a thread of a pool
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

#ifndef ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#define ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  An opaque result of the pool-thread step of loading a model (CIWorkbenchStageBackend::PrepareModel()): it is given to
 *  CIStageModel::Load() on the render thread, or back to the backend with DiscardPrepared()
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStagePreparedModel
{
    public:

    virtual ~CIStagePreparedModel();

    /** Whether the preparation succeeded */
    virtual bool IsValid( void ) const = 0;

    /** Why it did not; empty when it did */
    virtual CORE::CString GetProblem( void ) const = 0;

    protected:

    CIStagePreparedModel( void );

    private:

    CIStagePreparedModel( const CIStagePreparedModel& src );
    CIStagePreparedModel& operator=( const CIStagePreparedModel& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H ? */
