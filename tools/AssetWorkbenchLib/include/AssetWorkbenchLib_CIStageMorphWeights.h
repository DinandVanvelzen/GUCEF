/*
 *  AssetWorkbenchLib: the weights of the morph targets of a model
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

#ifndef ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H
#define ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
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
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The weights of the morph targets of a model, which the model view drives from the animation clips and the sliders of the
 *  animator. Made by CIStageModel::GetMorphWeights() and owned by the model.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageMorphWeights
{
    public:

    virtual ~CIStageMorphWeights();

    /** Takes over the morph targets (the poses of the mesh) of the model that is loaded; false for a model without any */
    virtual bool Attach( void ) = 0;

    virtual void Detach( void ) = 0;

    virtual bool IsAttached( void ) const = 0;

    virtual UInt32 GetWeightCount( void ) const = 0;

    virtual const CORE::CString& GetWeightName( UInt32 index ) const = 0;

    /** The index of the weight of a morph target by name; -1 for a name that is not there */
    virtual Int32 FindWeight( const CORE::CString& name ) const = 0;

    virtual bool SetWeight( UInt32 index, Float32 weight ) = 0;

    virtual Float32 GetWeight( UInt32 index ) const = 0;

    /** Sets the weights to what a pose animation of the mesh has at a time; false for an animation that is not there */
    virtual bool SampleMeshAnimation( const CORE::CString& clipName, Float32 time ) = 0;

    /** Shows the weights that were set */
    virtual void Apply( void ) = 0;

    /**
     *  The pose animations of the mesh (the morph target animations) by name and length in milliseconds, without the one the
     *  weights made for themselves
     */
    virtual void GetPoseAnimations( CORE::CString::StringVector& names, GUCEF::vector< UInt32 >& lengthsInMs ) const = 0;

    protected:

    CIStageMorphWeights( void );

    private:

    CIStageMorphWeights( const CIStageMorphWeights& src );
    CIStageMorphWeights& operator=( const CIStageMorphWeights& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H ? */
