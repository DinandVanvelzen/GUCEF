/*
 *  assetcookerOGRECOMMON: shared writer of canonical gucefSCENE (.gupscene / .gupscene.json) documents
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_SCENE_CTSCENEWORLD_H
#include "gucefSCENE_CTSceneWorld.h"
#define GUCEF_SCENE_CTSCENEWORLD_H
#endif /* GUCEF_SCENE_CTSCENEWORLD_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Forwards CIScenePropertySink calls to a primary sink (e.g. CDotSceneWriter or CSceneExtrasWriter)
 *  and an optional secondary sink (CGupSceneWriter) so shared cook steps populate both without duplication.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CMultiScenePropertySink : public CIScenePropertySink
{
    public:

    CMultiScenePropertySink( CIScenePropertySink& primary, CIScenePropertySink* secondary );

    virtual void SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetLightProfile( UInt32 light, const CORE::CString& resourceName ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CIScenePropertySink& m_primary;
    CIScenePropertySink* m_secondary;
};

/*-------------------------------------------------------------------------*/

/**
 *  Shared cooker writer that builds a SCENE::CSceneWorld from an ASSETCONVERTER::CAssetScene
 *  and emits canonical deterministic .gupscene.json (or binary .gupscene) files.
 *  Used by both assetcookerOGRE and assetcookerOGRENEXT alongside DotScene / SceneFormat.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CGupSceneWriter : public CIScenePropertySink
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The scene must outlive the writer */
    CGupSceneWriter( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& targetLine );

    /* Node/renderable configuration mirroring CDotSceneWriter / CSceneFormatWriter */
    void SetRenderable( UInt32 node, const CORE::CString& meshName, bool skinned, bool isStatic = false );
    void SetRenderableProperty( UInt32 node, const CORE::CString& name, const CORE::CString& value );
    void SetParticleSystem( UInt32 node, const CORE::CString& templateName, Float32 prewarm, Float32 startDelay, bool playOnAwake );
    void Exclude( UInt32 node );
    void ExcludeFromScene( UInt32 node );
    void SetDrawnInBatch( UInt32 node );
    void AddBatchNode( UInt32 parent, const CORE::CString& name, const CORE::CString& file, UInt32 batch );

    /* Scene-wide metadata */
    void SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment, const CORE::CString& skyTextureName );
    void SetLights( const GUCEF::vector< ASSETCONVERTER::CAssetLight >& lights );
    void SetCameras( const GUCEF::vector< ASSETCONVERTER::CAssetCamera >& cameras );
    void SetDecals( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals );
    void SetMaterialNames( const CORE::CString::StringVector& materialNames );
    void SetReferencedMeshes( const CORE::CString& resourcePath, const CORE::CString::StringVector& notMeshAssets );
    void SetResourcePath( const CORE::CString& resourcePath );
    void SetNodeNameMap( const TNameMap& nodeNames );

    /* CIScenePropertySink */
    virtual void SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetLightProfile( UInt32 light, const CORE::CString& resourceName ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Populates a SCENE::CSceneWorld representing the subtrees of 'roots' */
    bool BuildWorld( const TUInt32Vector& roots,
                     const ASSETCONVERTER::CAssetPrefab* prefab,
                     Int32 spaceRoot,
                     const CORE::CString& sceneName,
                     SCENE::CSceneWorld& outWorld,
                     CORE::CString::StringVector& outReferences ) const;

    /** Writes deterministic canonical JSON (.gupscene.json) into outBuffer */
    bool WriteJson( const TUInt32Vector& roots,
                    const ASSETCONVERTER::CAssetPrefab* prefab,
                    Int32 spaceRoot,
                    const CORE::CString& sceneName,
                    CORE::CDynamicBuffer& outBuffer,
                    CORE::CString::StringVector& outReferences,
                    CORE::CString& problem ) const;

    private:

    struct SRenderableInfo
    {
        CORE::CString meshName;
        bool skinned;
        bool isStatic;
        bool drawnInBatch;
        GUCEF::vector< SCENE::SScenePropertyEntry > entityProps;

        SRenderableInfo( void ) : meshName(), skinned( false ), isStatic( false ), drawnInBatch( false ), entityProps() {}
    };

    struct SParticleInfo
    {
        CORE::CString templateName;
        Float32 prewarm;
        Float32 startDelay;
        bool playOnAwake;

        SParticleInfo( void ) : templateName(), prewarm( 0.0f ), startDelay( 0.0f ), playOnAwake( true ) {}
    };

    struct SBatchNodeInfo
    {
        UInt32 parent;
        CORE::CString name;
        CORE::CString file;
        UInt32 batch;

        SBatchNodeInfo( void ) : parent( 0U ), name(), file(), batch( 0U ) {}
    };

    const ASSETCONVERTER::CAssetScene& m_scene;
    CORE::CString m_targetLine;
    CORE::CString m_resourcePath;
    CORE::CString m_skyTextureName;
    CORE::CString::StringVector m_materialNames;
    CORE::CString::StringVector m_notMeshAssets;
    ASSETCONVERTER::CAssetEnvironment m_environment;
    bool m_hasEnvironment;
    GUCEF::vector< ASSETCONVERTER::CAssetLight > m_lights;
    GUCEF::vector< ASSETCONVERTER::CAssetCamera > m_cameras;
    ASSETCONVERTER::CAssetDecal::TDecalVector m_decals;
    GUCEF::map< UInt32, SRenderableInfo > m_renderables;
    GUCEF::map< UInt32, SParticleInfo > m_particles;
    GUCEF::set< UInt32 > m_excluded;
    GUCEF::set< UInt32 > m_excludedFromScene;
    GUCEF::vector< SBatchNodeInfo > m_batchNodes;
    GUCEF::map< UInt32, GUCEF::vector< SCENE::SScenePropertyEntry > > m_nodeProps;
    GUCEF::vector< SCENE::SScenePropertyEntry > m_sceneProps;
    GUCEF::map< UInt32, CORE::CString > m_lightProfiles;
    GUCEF::map< UInt32, CORE::CString > m_animationPrefixes;
    TNameMap m_overrideNodeNames;

    bool IsExcluded( UInt32 node, bool isScene ) const;
    bool IsNotMeshAsset( const CORE::CString& assetPath ) const;
    CORE::CString ResolveUniqueName( UInt32 node, GUCEF::set< CORE::CString >& usedNames ) const;
    void BuildNodeRecursive( UInt32 node,
                             SCENE::SEntityId parentEntity,
                             SCENE::SEntityId rootEntity,
                             bool isScene,
                             const ASSETCONVERTER::CAssetPrefab* prefab,
                             Int32 spaceRoot,
                             GUCEF::set< CORE::CString >& usedNames,
                             SCENE::CSceneWorld& world,
                             CORE::CString::StringVector& outReferences ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H ? */
