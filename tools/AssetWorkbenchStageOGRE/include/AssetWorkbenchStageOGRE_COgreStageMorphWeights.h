/*
 *  AssetWorkbenchStageOGRE: the morph target weights of a model on Ogre 1.x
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMORPHWEIGHTS_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMORPHWEIGHTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H
#include "AssetWorkbenchLib_CIStageMorphWeights.h"
#define ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#include "animpluginOGRE_COgreMorphWeightApplier.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreStageModel;

/**
 *  The morph target weights of a model of the Ogre 1.x line: the weight applier of the animation plugin on the entity of the
 *  model. Owned by the COgreStageModel it works on.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageMorphWeights : public ASSETWORKBENCH::CIStageMorphWeights
{
    public:

    explicit COgreStageMorphWeights( COgreStageModel& model );

    virtual ~COgreStageMorphWeights() GUCEF_VIRTUAL_OVERRIDE;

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

    /** The applier of the animation plugin that drives the entity of the model */
    const ANIMPLUGINOGRE::COgreMorphWeightApplier& GetApplier( void ) const;

    private:

    COgreStageMorphWeights( const COgreStageMorphWeights& src );
    COgreStageMorphWeights& operator=( const COgreStageMorphWeights& src );

    private:

    COgreStageModel& m_model;
    ANIMPLUGINOGRE::COgreMorphWeightApplier m_applier;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMORPHWEIGHTS_H ? */
