/*
 *  AssetWorkbenchStageOGRENEXT: the morph weights of the cook target "ogrenext"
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
#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMORPHWEIGHTS_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMORPHWEIGHTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H
#include "AssetWorkbenchLib_CIStageMorphWeights.h"
#define ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The morph target weights of a model on OgreNext. The line shows no morph targets yet: nothing is attached and the model has no weights.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageMorphWeights : public ASSETWORKBENCH::CIStageMorphWeights
{
    public:

    COgreNextStageMorphWeights( void );

    virtual ~COgreNextStageMorphWeights() GUCEF_VIRTUAL_OVERRIDE;

    /** False: the model has no morph targets on this line yet */
    virtual bool Attach( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Detach( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsAttached( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetWeightCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetWeightName( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Int32 FindWeight( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetWeight( UInt32 index, Float32 weight ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetWeight( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SampleMeshAnimation( const CORE::CString& clipName, Float32 time ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Apply( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetPoseAnimations( CORE::CString::StringVector& names, GUCEF::vector< UInt32 >& lengthsInMs ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextStageMorphWeights( const COgreNextStageMorphWeights& src );
    COgreNextStageMorphWeights& operator=( const COgreNextStageMorphWeights& src );

    private:

    // no state: the line has nothing to hold yet
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMORPHWEIGHTS_H ? */
