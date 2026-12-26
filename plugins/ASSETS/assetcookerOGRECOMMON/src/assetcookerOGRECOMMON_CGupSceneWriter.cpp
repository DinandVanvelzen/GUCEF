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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#include "gucefSCENE_CPrefabAndSerialization.h"
#define GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#endif /* GUCEF_SCENE_CPREFABANDSERIALIZATION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#include "assetcookerOGRECOMMON_CGupSceneWriter.h"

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
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float32 GupSceneUnlimitedRange = 100000.0f;
static const Float32 GupSceneDefaultCameraAspect = 1.777778f;
static const Float32 GupSceneDefaultNearClip = 0.1f;

static void
AddReferenceUnique( CORE::CString::StringVector& refs, const CORE::CString& item )
{
    if ( item.IsNULLOrEmpty() )
        return;
    for ( size_t i = 0U; i < refs.size(); ++i )
    {
        if ( refs[ i ] == item )
            return;
    }
    refs.push_back( item );
}

static CORE::CString
FormatFloat( Float32 value )
{
    return ASSETCONVERTER::CCanonicalJson::FormatFloat32( value );
}

static void
CopyDataNodeExtrasToPropertyBag( const CORE::CDataNode& extras, SCENE::SPropertyBagComponent& bag )
{
    const UInt32 attCount = extras.GetAttCount();
    for ( UInt32 i = 0U; i < attCount; ++i )
    {
        const CORE::CDataNode::TKeyValuePair* kv = extras.GetAttribute( i );
        if ( GUCEF_NULL == kv || kv->first.IsNULLOrEmpty() )
            continue;
        CORE::CString typeStr = "str";
        const CORE::UInt8 vtype = kv->second.GetTypeId();
        if ( GUCEF_DATATYPE_BOOLEAN == vtype )
            typeStr = "bool";
        else if ( GUCEF_DATATYPE_FLOAT32 == vtype || GUCEF_DATATYPE_FLOAT64 == vtype )
            typeStr = "float";
        else if ( GUCEF_DATATYPE_INT32 == vtype || GUCEF_DATATYPE_UINT32 == vtype ||
                  GUCEF_DATATYPE_INT64 == vtype || GUCEF_DATATYPE_UINT64 == vtype )
            typeStr = "int";
        bag.SetProperty( kv->first, kv->second.AsString(), typeStr );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CMultiScenePropertySink                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

CMultiScenePropertySink::CMultiScenePropertySink( CIScenePropertySink& primary, CIScenePropertySink* secondary )
    : m_primary( primary )
    , m_secondary( secondary )
{
}

void
CMultiScenePropertySink::SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value )
{
    m_primary.SetNodeProperty( node, type, name, value );
    if ( GUCEF_NULL != m_secondary )
        m_secondary->SetNodeProperty( node, type, name, value );
}

void
CMultiScenePropertySink::SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value )
{
    m_primary.SetSceneProperty( type, name, value );
    if ( GUCEF_NULL != m_secondary )
        m_secondary->SetSceneProperty( type, name, value );
}

void
CMultiScenePropertySink::SetLightProfile( UInt32 light, const CORE::CString& resourceName )
{
    m_primary.SetLightProfile( light, resourceName );
    if ( GUCEF_NULL != m_secondary )
        m_secondary->SetLightProfile( light, resourceName );
}

void
CMultiScenePropertySink::SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix )
{
    m_primary.SetAnimationPrefix( clip, prefix );
    if ( GUCEF_NULL != m_secondary )
        m_secondary->SetAnimationPrefix( clip, prefix );
}

CORE::CString
CMultiScenePropertySink::GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const
{
    return m_primary.GetAnimationName( clip, nodeName );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CGupSceneWriter                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupSceneWriter::CGupSceneWriter( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& targetLine )
    : m_scene( scene )
    , m_targetLine( targetLine )
    , m_resourcePath()
    , m_skyTextureName()
    , m_materialNames()
    , m_notMeshAssets()
    , m_environment()
    , m_hasEnvironment( false )
    , m_lights()
    , m_cameras()
    , m_decals()
    , m_renderables()
    , m_particles()
    , m_excluded()
    , m_excludedFromScene()
    , m_batchNodes()
    , m_nodeProps()
    , m_sceneProps()
    , m_lightProfiles()
    , m_animationPrefixes()
    , m_overrideNodeNames()
{
}

void
CGupSceneWriter::SetRenderable( UInt32 node, const CORE::CString& meshName, bool skinned, bool isStatic )
{
    SRenderableInfo& info = m_renderables[ node ];
    info.meshName = meshName;
    info.skinned = skinned;
    info.isStatic = isStatic;
}

void
CGupSceneWriter::SetRenderableProperty( UInt32 node, const CORE::CString& name, const CORE::CString& value )
{
    if ( name.IsNULLOrEmpty() )
        return;
    SRenderableInfo& info = m_renderables[ node ];
    for ( size_t i = 0U; i < info.entityProps.size(); ++i )
    {
        if ( info.entityProps[ i ].name == name )
        {
            info.entityProps[ i ].value = value;
            return;
        }
    }
    info.entityProps.push_back( SCENE::SScenePropertyEntry( name, "str", value ) );
}

void
CGupSceneWriter::SetParticleSystem( UInt32 node, const CORE::CString& templateName, Float32 prewarm, Float32 startDelay, bool playOnAwake )
{
    SParticleInfo& info = m_particles[ node ];
    info.templateName = templateName;
    info.prewarm = prewarm;
    info.startDelay = startDelay;
    info.playOnAwake = playOnAwake;
}

void
CGupSceneWriter::Exclude( UInt32 node )
{
    m_excluded.insert( node );
}

void
CGupSceneWriter::ExcludeFromScene( UInt32 node )
{
    m_excludedFromScene.insert( node );
}

void
CGupSceneWriter::SetDrawnInBatch( UInt32 node )
{
    m_renderables[ node ].drawnInBatch = true;
}

void
CGupSceneWriter::AddBatchNode( UInt32 parent, const CORE::CString& name, const CORE::CString& file, UInt32 batch )
{
    SBatchNodeInfo info;
    info.parent = parent;
    info.name = name;
    info.file = file;
    info.batch = batch;
    m_batchNodes.push_back( info );
}

void
CGupSceneWriter::SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment, const CORE::CString& skyTextureName )
{
    m_environment = environment;
    m_skyTextureName = skyTextureName;
    m_hasEnvironment = !environment.IsEmpty();
}

void
CGupSceneWriter::SetLights( const GUCEF::vector< ASSETCONVERTER::CAssetLight >& lights )
{
    m_lights = lights;
}

void
CGupSceneWriter::SetCameras( const GUCEF::vector< ASSETCONVERTER::CAssetCamera >& cameras )
{
    m_cameras = cameras;
}

void
CGupSceneWriter::SetDecals( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals )
{
    m_decals = decals;
}

void
CGupSceneWriter::SetMaterialNames( const CORE::CString::StringVector& materialNames )
{
    m_materialNames = materialNames;
}

void
CGupSceneWriter::SetReferencedMeshes( const CORE::CString& resourcePath, const CORE::CString::StringVector& notMeshAssets )
{
    m_resourcePath = resourcePath;
    m_notMeshAssets = notMeshAssets;
}

void
CGupSceneWriter::SetResourcePath( const CORE::CString& resourcePath )
{
    m_resourcePath = resourcePath;
}

void
CGupSceneWriter::SetNodeNameMap( const TNameMap& nodeNames )
{
    m_overrideNodeNames = nodeNames;
}

void
CGupSceneWriter::SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value )
{
    if ( name.IsNULLOrEmpty() )
        return;
    GUCEF::vector< SCENE::SScenePropertyEntry >& list = m_nodeProps[ node ];
    for ( size_t i = 0U; i < list.size(); ++i )
    {
        if ( list[ i ].name == name )
        {
            list[ i ].type = type.IsNULLOrEmpty() ? CORE::CString( "str" ) : type;
            list[ i ].value = value;
            return;
        }
    }
    list.push_back( SCENE::SScenePropertyEntry( name, type.IsNULLOrEmpty() ? CORE::CString( "str" ) : type, value ) );
}

void
CGupSceneWriter::SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value )
{
    if ( name.IsNULLOrEmpty() )
        return;
    for ( size_t i = 0U; i < m_sceneProps.size(); ++i )
    {
        if ( m_sceneProps[ i ].name == name )
        {
            m_sceneProps[ i ].type = type.IsNULLOrEmpty() ? CORE::CString( "str" ) : type;
            m_sceneProps[ i ].value = value;
            return;
        }
    }
    m_sceneProps.push_back( SCENE::SScenePropertyEntry( name, type.IsNULLOrEmpty() ? CORE::CString( "str" ) : type, value ) );
}

void
CGupSceneWriter::SetLightProfile( UInt32 light, const CORE::CString& resourceName )
{
    if ( !resourceName.IsNULLOrEmpty() )
        m_lightProfiles[ light ] = resourceName;
}

void
CGupSceneWriter::SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix )
{
    m_animationPrefixes[ clip ] = prefix;
}

CORE::CString
CGupSceneWriter::GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const
{
    CORE::CString clipName = clip < m_scene.m_animations.size() ? m_scene.m_animations[ clip ].name : CORE::UInt32ToString( clip );
    GUCEF::map< UInt32, CORE::CString >::const_iterator it = m_animationPrefixes.find( clip );
    if ( it != m_animationPrefixes.end() && !it->second.IsNULLOrEmpty() )
        return it->second + "/" + clipName + "/" + nodeName;
    return clipName + "/" + nodeName;
}

bool
CGupSceneWriter::IsExcluded( UInt32 node, bool isScene ) const
{
    if ( m_excluded.find( node ) != m_excluded.end() )
        return true;
    if ( isScene && m_excludedFromScene.find( node ) != m_excludedFromScene.end() )
        return true;
    return false;
}

bool
CGupSceneWriter::IsNotMeshAsset( const CORE::CString& assetPath ) const
{
    for ( size_t i = 0U; i < m_notMeshAssets.size(); ++i )
    {
        if ( m_notMeshAssets[ i ] == assetPath )
            return true;
    }
    return false;
}

CORE::CString
CGupSceneWriter::ResolveUniqueName( UInt32 node, GUCEF::set< CORE::CString >& usedNames ) const
{
    TNameMap::const_iterator ov = m_overrideNodeNames.find( node );
    if ( ov != m_overrideNodeNames.end() && !ov->second.IsNULLOrEmpty() )
    {
        usedNames.insert( ov->second );
        return ov->second;
    }
    CORE::CString base = m_scene.m_nodes[ node ].name;
    if ( base.IsNULLOrEmpty() )
        base = "node_" + CORE::UInt32ToString( node );
    CORE::CString candidate = base;
    UInt32 suffix = 1U;
    while ( usedNames.find( candidate ) != usedNames.end() )
    {
        candidate = base + "_" + CORE::UInt32ToString( suffix );
        ++suffix;
    }
    usedNames.insert( candidate );
    return candidate;
}

void
CGupSceneWriter::BuildNodeRecursive( UInt32 node,
                                     SCENE::SEntityId parentEntity,
                                     SCENE::SEntityId rootEntity,
                                     bool isScene,
                                     const ASSETCONVERTER::CAssetPrefab* prefab,
                                     Int32 spaceRoot,
                                     GUCEF::set< CORE::CString >& usedNames,
                                     SCENE::CSceneWorld& world,
                                     CORE::CString::StringVector& outReferences ) const
{
    if ( node >= m_scene.m_nodes.size() || IsExcluded( node, isScene ) )
        return;

    const ASSETCONVERTER::CAssetNode& srcNode = m_scene.m_nodes[ node ];
    const CORE::CString nodeName = ResolveUniqueName( node, usedNames );

    const SCENE::SEntityId entity = world.CreateEntity();
    world.ActivateEntity( entity );

    if ( parentEntity.IsValid() )
        world.SetParent( entity, parentEntity );

    const MATH::TFloat32Transform3D& tr = srcNode.transform;
    const SCENE::CSceneWorld::TPos3 pos(
        static_cast< Float64 >( tr.position.x ),
        static_cast< Float64 >( tr.position.y ),
        static_cast< Float64 >( tr.position.z ) );
    const SCENE::CSceneWorld::TQuat rot = SCENE::CSceneWorld::TQuat::FromXYZW(
        tr.rotation.x, tr.rotation.y, tr.rotation.z, tr.rotation.w );
    const SCENE::CSceneWorld::TVec3 scl( tr.scale.x, tr.scale.y, tr.scale.z );
    world.SetLocalTransform( entity, pos, rot, scl );

    {
        SCENE::SNameTagComponent* nt = world.AddOrGetComponent< SCENE::SNameTagComponent >( entity, "NameTag" );
        if ( GUCEF_NULL != nt )
            nt->name = nodeName;
    }

    /* Property bag populated from extras, SetNodeProperty, particle, decal, prefab overrides */
    SCENE::SPropertyBagComponent localBag;
    CopyDataNodeExtrasToPropertyBag( srcNode.extras, localBag );

    GUCEF::map< UInt32, GUCEF::vector< SCENE::SScenePropertyEntry > >::const_iterator npi = m_nodeProps.find( node );
    if ( npi != m_nodeProps.end() )
    {
        for ( size_t i = 0U; i < npi->second.size(); ++i )
            localBag.SetProperty( npi->second[ i ].name, npi->second[ i ].value, npi->second[ i ].type );
    }

    /* Renderable / Mesh */
    CORE::CString::StringVector matOverrides;
    if ( !srcNode.prefabInstance.IsNULLOrEmpty() )
    {
        localBag.SetProperty( "prefabInstance", srcNode.prefabInstance, "str" );
        if ( !m_resourcePath.IsNULLOrEmpty() && !IsNotMeshAsset( srcNode.prefabInstance ) )
        {
            const CORE::CString prefabScene = CCookedAssetNames::GupSceneOf( m_resourcePath, srcNode.prefabInstance, "json" );
            if ( !prefabScene.IsNULLOrEmpty() )
                localBag.SetProperty( "prefabScene", prefabScene, "str" );
        }
    }
    if ( GUCEF_NULL != prefab )
    {
        for ( size_t ii = 0U; ii < prefab->instances.size(); ++ii )
        {
            const ASSETCONVERTER::CAssetPrefabInstance& inst = prefab->instances[ ii ];
            if ( inst.node != node )
                continue;
            const CORE::CDataNode* matsAttr = inst.overrides.FindChild( "materials" );
            if ( GUCEF_NULL != matsAttr )
            {
                const CORE::CDataNode* mc = matsAttr->GetFirstChild();
                while ( GUCEF_NULL != mc )
                {
                    matOverrides.push_back( mc->GetValue().AsString() );
                    mc = mc->GetNext();
                }
            }
        }
    }

    GUCEF::map< UInt32, SRenderableInfo >::const_iterator rIt = m_renderables.find( node );
    if ( rIt != m_renderables.end() && !rIt->second.meshName.IsNULLOrEmpty() && !( isScene && rIt->second.drawnInBatch ) )
    {
        const SRenderableInfo& rInfo = rIt->second;
        SCENE::SRenderableRefComponent* rc = world.AddOrGetComponent< SCENE::SRenderableRefComponent >( entity, "RenderableRef" );
        if ( GUCEF_NULL != rc )
        {
            rc->meshAsset.assetId = rInfo.meshName;
            rc->isSkinned = rInfo.skinned;
            rc->isStatic = rInfo.isStatic;
            rc->materialOverrides = matOverrides;
            rc->visible = true;
            rc->castShadows = true;
            AddReferenceUnique( outReferences, rInfo.meshName );
        }
        for ( size_t ep = 0U; ep < rInfo.entityProps.size(); ++ep )
            localBag.SetProperty( rInfo.entityProps[ ep ].name, rInfo.entityProps[ ep ].value, rInfo.entityProps[ ep ].type );
    }

    /* Light */
    if ( srcNode.light >= 0 && static_cast< size_t >( srcNode.light ) < m_scene.m_lights.size() )
    {
        const ASSETCONVERTER::CAssetLight& light = ( m_lights.size() == m_scene.m_lights.size() )
            ? m_lights[ srcNode.light ]
            : m_scene.m_lights[ srcNode.light ];
        SCENE::SLightComponent* lc = world.AddOrGetComponent< SCENE::SLightComponent >( entity, "Light" );
        if ( GUCEF_NULL != lc )
        {
            if ( ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL == light.type )
                lc->lightType = 0U;
            else if ( ASSETCONVERTER::LIGHTTYPE_POINT == light.type )
                lc->lightType = 1U;
            else if ( ASSETCONVERTER::LIGHTTYPE_SPOT == light.type )
                lc->lightType = 2U;
            else if ( ASSETCONVERTER::LIGHTTYPE_RECT == light.type )
                lc->lightType = 3U;

            const bool physical = m_hasEnvironment && m_environment.lightingUnits.Equals( "physical", false );
            const bool relative = m_hasEnvironment && m_environment.lightingUnits.Equals( "relative", false );
            lc->intensity = relative ? light.intensity * MATH::CTMathConstants< Float32 >::Pi() : light.intensity;
            lc->color[ 0 ] = light.colour[ 0 ];
            lc->color[ 1 ] = light.colour[ 1 ];
            lc->color[ 2 ] = light.colour[ 2 ];
            lc->range = light.range > 0.0f ? light.range : GupSceneUnlimitedRange;
            lc->attenuationConst = ( physical || relative ) ? 0.0001f : 1.0f;
            lc->attenuationLinear = 0.0f;
            lc->attenuationQuad = 1.0f;
            const Float32 radToDeg = 180.0f / MATH::CTMathConstants< Float32 >::Pi();
            lc->innerAngleDeg = 2.0f * light.innerConeAngle * radToDeg;
            lc->outerAngleDeg = 2.0f * light.outerConeAngle * radToDeg;
            lc->rectSize[ 0 ] = light.sourceWidth;
            lc->rectSize[ 1 ] = light.sourceHeight;
            lc->castShadows = true;

            GUCEF::map< UInt32, CORE::CString >::const_iterator prof = m_lightProfiles.find( static_cast< UInt32 >( srcNode.light ) );
            if ( prof != m_lightProfiles.end() && !prof->second.IsNULLOrEmpty() )
            {
                lc->lightProfile = prof->second;
                localBag.SetProperty( "lightProfile", prof->second, "str" );
                AddReferenceUnique( outReferences, prof->second );
            }
        }
    }

    /* Camera */
    if ( srcNode.camera >= 0 && static_cast< size_t >( srcNode.camera ) < m_scene.m_cameras.size() )
    {
        const ASSETCONVERTER::CAssetCamera& cam = ( m_cameras.size() == m_scene.m_cameras.size() )
            ? m_cameras[ srcNode.camera ]
            : m_scene.m_cameras[ srcNode.camera ];
        SCENE::SCameraComponent* cc = world.AddOrGetComponent< SCENE::SCameraComponent >( entity, "Camera" );
        if ( GUCEF_NULL != cc )
        {
            const Float32 aspect = ( cam.constrainAspectRatio && cam.aspectRatio > 0.0f ) ? cam.aspectRatio : GupSceneDefaultCameraAspect;
            const Float32 radToDeg = 180.0f / MATH::CTMathConstants< Float32 >::Pi();
            cc->fovYDeg = cam.GetVerticalFov( aspect ) * radToDeg;
            cc->aspectRatio = aspect;
            cc->nearPlane = cam.nearClip > 0.0f ? cam.nearClip : GupSceneDefaultNearClip;
            cc->farPlane = cam.farClip > 0.0f ? cam.farClip : GupSceneUnlimitedRange;
            cc->isOrthographic = ( ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC == cam.projection );
            cc->orthoWidth = cam.orthoWidth;
            cc->isPrimary = ( srcNode.camera == 0 );
        }
    }

    /* Particle System */
    GUCEF::map< UInt32, SParticleInfo >::const_iterator pIt = m_particles.find( node );
    if ( pIt != m_particles.end() && !pIt->second.templateName.IsNULLOrEmpty() )
    {
        localBag.SetProperty( "particleTemplate", pIt->second.templateName, "str" );
        localBag.SetProperty( "particlePrewarm", FormatFloat( pIt->second.prewarm ), "float" );
        localBag.SetProperty( "particleStartDelay", FormatFloat( pIt->second.startDelay ), "float" );
        localBag.SetProperty( "particlePlayOnAwake", pIt->second.playOnAwake ? "true" : "false", "bool" );
    }

    /* Decal reference */
    if ( srcNode.decal >= 0 && static_cast< size_t >( srcNode.decal ) < m_decals.size() )
    {
        const ASSETCONVERTER::CAssetDecal& decal = m_decals[ srcNode.decal ];
        if ( decal.material >= 0 && static_cast< size_t >( decal.material ) < m_materialNames.size() )
            localBag.SetProperty( "decalMaterial", m_materialNames[ decal.material ], "str" );
        localBag.SetProperty( "decalSortOrder", CORE::Int32ToString( decal.sortOrder ), "int" );
        localBag.SetProperty( "decalOpacity", FormatFloat( decal.opacity ), "float" );
    }

    if ( !localBag.entries.empty() )
    {
        SCENE::SPropertyBagComponent* bag = world.AddOrGetComponent< SCENE::SPropertyBagComponent >( entity, "PropertyBag" );
        if ( GUCEF_NULL != bag )
            *bag = localBag;
    }

    /* Recurse children */
    for ( size_t c = 0U; c < srcNode.children.size(); ++c )
        BuildNodeRecursive( srcNode.children[ c ], entity, rootEntity, isScene, prefab, spaceRoot, usedNames, world, outReferences );
}

bool
CGupSceneWriter::BuildWorld( const TUInt32Vector& roots,
                             const ASSETCONVERTER::CAssetPrefab* prefab,
                             Int32 spaceRoot,
                             const CORE::CString& sceneName,
                             SCENE::CSceneWorld& outWorld,
                             CORE::CString::StringVector& outReferences ) const
{
    outWorld.ClearAllEntities();
    outReferences.clear();
    outWorld.SetWorldName( sceneName.IsNULLOrEmpty() ? m_scene.m_name : sceneName );
    outWorld.SetTargetLine( m_targetLine );

    const bool isScene = ( spaceRoot < 0 );

    /* Scene-level properties */
    if ( m_hasEnvironment )
    {
        if ( !m_environment.lightingUnits.IsNULLOrEmpty() )
            outWorld.SetSceneProperty( "lightingUnits", m_environment.lightingUnits, "str" );
        if ( m_environment.hasAmbient )
        {
            outWorld.SetSceneProperty( "ambientColor",
                FormatFloat( m_environment.ambientColour[ 0 ] ) + " " +
                FormatFloat( m_environment.ambientColour[ 1 ] ) + " " +
                FormatFloat( m_environment.ambientColour[ 2 ] ), "str" );
        }
        if ( m_environment.hasBackground )
        {
            outWorld.SetSceneProperty( "backgroundColor",
                FormatFloat( m_environment.backgroundColour[ 0 ] ) + " " +
                FormatFloat( m_environment.backgroundColour[ 1 ] ) + " " +
                FormatFloat( m_environment.backgroundColour[ 2 ] ), "str" );
        }
        if ( !m_environment.skyKind.IsNULLOrEmpty() )
            outWorld.SetSceneProperty( "skyKind", m_environment.skyKind, "str" );
        if ( !m_skyTextureName.IsNULLOrEmpty() )
        {
            outWorld.SetSceneProperty( "skyTexture", m_skyTextureName, "str" );
            AddReferenceUnique( outReferences, m_skyTextureName );
        }
    }

    for ( size_t i = 0U; i < m_sceneProps.size(); ++i )
        outWorld.SetSceneProperty( m_sceneProps[ i ].name, m_sceneProps[ i ].value, m_sceneProps[ i ].type );

    GUCEF::set< CORE::CString > usedNames;
    for ( size_t r = 0U; r < roots.size(); ++r )
        BuildNodeRecursive( roots[ r ], SCENE::SEntityId::Invalid(), SCENE::SEntityId::Invalid(), isScene, prefab, spaceRoot, usedNames, outWorld, outReferences );

    if ( isScene )
    {
        for ( size_t bi = 0U; bi < m_batchNodes.size(); ++bi )
        {
            const SBatchNodeInfo& b = m_batchNodes[ bi ];
            const SCENE::SEntityId e = outWorld.CreateEntity();
            outWorld.ActivateEntity( e );
            SCENE::SNameTagComponent* nt = outWorld.AddOrGetComponent< SCENE::SNameTagComponent >( e, "NameTag" );
            if ( GUCEF_NULL != nt )
                nt->name = b.name;
            SCENE::SPropertyBagComponent* bag = outWorld.AddOrGetComponent< SCENE::SPropertyBagComponent >( e, "PropertyBag" );
            if ( GUCEF_NULL != bag )
            {
                bag->SetProperty( "instanceBatchFile", b.file, "str" );
                bag->SetProperty( "instanceBatch", CORE::UInt32ToString( b.batch ), "int" );
            }
            AddReferenceUnique( outReferences, b.file );
        }
    }

    outWorld.PropagateTransforms();
    return true;
}

bool
CGupSceneWriter::WriteJson( const TUInt32Vector& roots,
                            const ASSETCONVERTER::CAssetPrefab* prefab,
                            Int32 spaceRoot,
                            const CORE::CString& sceneName,
                            CORE::CDynamicBuffer& outBuffer,
                            CORE::CString::StringVector& outReferences,
                            CORE::CString& problem ) const
{
    SCENE::CSceneWorld world;
    if ( !BuildWorld( roots, prefab, spaceRoot, sceneName, world, outReferences ) )
    {
        problem = "failed to build CSceneWorld from CAssetScene";
        return false;
    }

    CORE::CDataNode doc;
    if ( !SCENE::CSceneSerializer::SaveWorldToDataNode( world, doc ) )
    {
        problem = "failed to serialize CSceneWorld to CDataNode";
        return false;
    }

    outBuffer.Clear();
    ASSETCONVERTER::CCanonicalJson::ToJson( doc, outBuffer );
    return outBuffer.GetDataSize() > 0U;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
