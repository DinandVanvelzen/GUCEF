/*
 *  pluginglueOGRE: applies a baked lighting definition to a loaded scene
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreSceneManager.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreLight.h"
#include "OgreShaderSubRenderState.h"

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#ifndef GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H
#include "gucefMATERIAL_CLightProbeSampler.h"
#define GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H
#endif /* GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H ? */

#ifndef GUCEF_MATERIAL_CREFLECTIONPROBESELECTOR_H
#include "gucefMATERIAL_CReflectionProbeSelector.h"
#define GUCEF_MATERIAL_CREFLECTIONPROBESELECTOR_H
#endif /* GUCEF_MATERIAL_CREFLECTIONPROBESELECTOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

class CInstanceBatchBuilder;
class CInstancedCellRenderable;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Applies a baked lighting definition (MATERIAL::CBakedLightingDefinition with its MATERIAL::CBakedLightingData) to a loaded scene: the
 *  SubEntities of the bound nodes get a clone of their material named "<material>#bake<n>", one per material and set of
 *  baked textures, with the sub render state GucefBakedLighting (CBakedLightingSubRenderState) in its passes for the default
 *  scheme of the shader generator (COgreShaderTechniqueResolver copies it into the look schemes) and the pass ambient black,
 *  and the values of the state as custom parameters per SubEntity. Lights: baked ones get the light mask
 *  BakedLightMask, mixed ones StationaryLightMask; entities with a lightmap or a shadow map lose both bits, so Ogre draws
 *  those lights only on the other objects and the state draws the mixed lights on the baked ones. Entities without a
 *  lightmap (a binding that uses the probes, or a movable object of AddMovable()) get the light probe harmonics at the
 *  centre of their world bounds; every entity gets up to 2 reflection probes chosen by MATERIAL::CReflectionProbeSelector.
 *  Clones of lightmapped or shadow mapped passes also get a pass light mask without those two bits, which holds when the scene
 *  manager does not keep light lists per renderable. Unreal definitions mix the reflections with the lightmap luminance; a
 *  page with a sky occlusion map adds the sky light of the scene look along its bent normal.
 *  Instance batches: a binding with a batch name applies to the batch of that name that the builder given to
 *  SetInstanceBatches() built (CInstanceBatchBuilder), to the renderables of the binding's level of detail of every cell
 *  object of it. The per instance biases of the binding (the block of MATERIAL::CBakedLightingData at instanceBiasesOffset, 4 floats
 *  per instance in the order of the batch) become the instance attribute "gucefBakedBias" of each object, which the
 *  state adds to the lightmap and shadow map coordinates (instance_biases); the probes and the reflection probes are
 *  those at the centre of the world bounds of each cell object.
 *  Remove() restores the materials and the masks; the scene must still hold the entities, the lights and the batches then.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CBakedLightingBuilder
{
    public:

    static const UInt32 BakedLightMask = 0x40000000;
    static const UInt32 StationaryLightMask = 0x20000000;

    CBakedLightingBuilder( void );

    ~CBakedLightingBuilder();

    /**
     *  Applies the definition; 'data' may be NULL when the definition has no probe fields. The textures are resources of
     *  'resourceGroup'. False with a text in 'problem' for an invalid definition or when a probe field cannot be read; nodes,
     *  lights and textures that are not there are logged and skipped.
     */
    bool Apply( Ogre::SceneManager* sceneManager                ,
                const MATERIAL::CBakedLightingDefinition& definition      ,
                const MATERIAL::CBakedLightingData* data                  ,
                const CORE::CString& resourceGroup              ,
                CORE::CString& problem                          );

    /** The name of the instance attribute with the lightmap and shadow map biases of the instances: "gucefBakedBias" */
    static const CORE::CString& GetInstanceBiasAttributeName( void );

    /**
     *  The built instance batches that the bindings of a batch apply to; NULL (the default): batch bindings are logged and
     *  skipped. Takes effect at the next Apply(). The builder must keep the batches until Remove().
     */
    void SetInstanceBatches( CInstanceBatchBuilder* batches );

    /** An entity that moves and is lit by the light probes and the reflection probes; false when nothing is applied */
    bool AddMovable( Ogre::Entity* entity );

    /** Samples the probes again for the movable entities that moved */
    void Update( void );

    /** Restores the materials, the light masks and destroys the clones */
    void Remove( void );

    bool IsApplied( void ) const;

    /** The names of the material clones made */
    const GUCEF::vector< CORE::CString >& GetCloneNames( void ) const;

    /** The name of clone 'index' of a material */
    static CORE::CString GetCloneName( const CORE::CString& material, UInt32 index );

    private:

    CBakedLightingBuilder( const CBakedLightingBuilder& src );
    CBakedLightingBuilder& operator=( const CBakedLightingBuilder& src );

    typedef GUCEF::vector< CORE::CString > TStringVector;
    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;
    typedef GUCEF::vector< Ogre::SubEntity* > TSubEntityVector;
    typedef GUCEF::vector< Ogre::Renderable* > TRenderableVector;
    typedef GUCEF::vector< CInstancedCellRenderable* > TCellObjectVector;
    typedef GUCEF::vector< Ogre::MaterialPtr > TMaterialVector;
    typedef GUCEF::vector< Ogre::MovableObject* > TObjectVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< Ogre::Vector3 > TVector3Vector;
    typedef GUCEF::vector< Ogre::Entity* > TEntityVector;

    void ApplyToEntity( Ogre::Entity* entity, Int32 binding );
    void ApplyToBatch( Int32 binding, const MATERIAL::CBakedLightingData* data );
    void ApplyToTarget( UInt32 target, const Ogre::Vector3& centre );
    void SetTargetMaterial( UInt32 target, const Ogre::MaterialPtr& material );
    Ogre::Light* FindLight( const CORE::CString& node ) const;
    CORE::CString GetClone( const Ogre::MaterialPtr& source, const CORE::CString& key, const Ogre::RTShader::SubRenderState& state );

    Ogre::SceneManager* m_sceneManager;
    MATERIAL::CBakedLightingDefinition m_definition;
    CORE::CString m_group;
    MATERIAL::CLightProbeSampler m_sampler;
    MATERIAL::CReflectionProbeSelector m_selector;
    TStringVector m_probeCubes;             /**< per probe of the selector */
    TInt32Vector m_probeDefinitions;        /**< per probe of the selector: its index in the definition */
    TVector3Vector m_probeCaptures;         /**< per probe of the selector: the world capture position */
    TVector3Vector m_probeBoxMin;
    TVector3Vector m_probeBoxMax;
    TRenderableVector m_targets;            /**< per renderable that got a clone: a SubEntity or a renderable of a cell object */
    TSubEntityVector m_targetEntities;      /**< per target: the SubEntity, NULL for a cell object */
    TCellObjectVector m_targetCells;        /**< per target: the cell object, NULL for a SubEntity */
    TUInt32Vector m_targetParts;            /**< per target: the renderable index in the cell object */
    TUInt32Vector m_targetBiases;           /**< per target: the texture coordinate of the instance biases, 0 none */
    TMaterialVector m_originals;            /**< its material before */
    TInt32Vector m_targetBindings;          /**< its binding, -1 for a movable */
    TEntityVector m_movables;
    TVector3Vector m_movableCentres;
    TObjectVector m_maskedObjects;          /**< lights and entities whose mask changed */
    TUInt32Vector m_originalMasks;
    TStringMap m_clones;                    /**< key to clone name */
    TStringVector m_cloneNames;
    TCellObjectVector m_biasedCells;        /**< cell objects that got the instance bias attribute */
    CInstanceBatchBuilder* m_batches;
    bool m_isApplied;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H ? */
