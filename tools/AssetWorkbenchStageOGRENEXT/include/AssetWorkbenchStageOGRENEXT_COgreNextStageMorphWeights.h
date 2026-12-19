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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H
#include "animpluginOGRENEXT_COgreNextPoseWeightPlayer.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H ? */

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

class COgreNextStageModel;

/**
 *  The morph target weights of a model on OgreNext: the pose weights of the item, set by the pose weight player of the animation plugin.
 *
 *  The weights are the poses of the sub meshes by name. The clips and the weights at rest come from, in this order: what the cooker built
 *  in memory was made of, the pose animations of the v1 mesh that the mesh was imported from, and the document "<stem>.scene.gucef.json"
 *  of the cooker in the folder of the mesh or one above it. Of a document with several nodes the one whose targets name the most
 *  poses of the mesh counts. Owned by the COgreNextStageModel it works on.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageMorphWeights : public ASSETWORKBENCH::CIStageMorphWeights
{
    public:

    explicit COgreNextStageMorphWeights( COgreNextStageModel& model );

    virtual ~COgreNextStageMorphWeights() GUCEF_VIRTUAL_OVERRIDE;

    /** Finds the poses and the clips and gives the item the weights at rest; false for a mesh without poses */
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

    /** The pose weight player of the animation plugin */
    const ANIMPLUGINOGRENEXT::COgreNextPoseWeightPlayer& GetPlayer( void ) const;

    private:

    COgreNextStageMorphWeights( const COgreNextStageMorphWeights& src );
    COgreNextStageMorphWeights& operator=( const COgreNextStageMorphWeights& src );

    /** Puts the clips of the animations of the v1 mesh in the description; false when it has none for poses */
    bool ReadMeshAnimations( const CORE::CString::StringVector& poseNames, CORE::CDataNode& morph ) const;

    /** Reads the description from a document of the cooker that names the mesh; false when there is none */
    bool ReadCookedDescription( const CORE::CString::StringVector& poseNames, CORE::CDataNode& morph ) const;

    private:

    COgreNextStageModel& m_model;
    ANIMPLUGINOGRENEXT::COgreNextPoseWeightPlayer m_player;
    CORE::CString::StringVector m_clipNames;
    GUCEF::vector< UInt32 > m_clipLengths;      /**< in milliseconds, per name of m_clipNames */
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
