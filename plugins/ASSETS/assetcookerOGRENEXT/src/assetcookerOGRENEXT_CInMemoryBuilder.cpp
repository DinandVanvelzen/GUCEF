/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreMeshManager2.h"
#include "OgreHlms.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsDatablock.h"
#include "OgreHlmsJson.h"
#include "OgreResourceGroupManager.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#include "pluginglueOGRECOMMON_OgreV1Names.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H
#include "pluginglueOGRECOMMON_COgreVfsArchive.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H
#include "assetcookerOGRECOMMON_CAssetLodPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#include "assetcookerOGRENEXT_CHlmsMaterialWriter.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#include "assetcookerOGRENEXT_CMaterialPlanTable.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#include "assetcookerOGRENEXT_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#include "assetcookerOGRENEXT_CSkeletonCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */

#include "assetcookerOGRENEXT_CInMemoryBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The largest side of a texture of a model that is built to be looked at */
static const UInt32 MaxTextureSize = 2048;

/*-------------------------------------------------------------------------*/

CInMemoryBuilder::CInMemoryBuilder( const COgreNextCookEnvironment& environment, ASSETCONVERTER::CConversionReport& report )
    : m_environment( environment )
    , m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInMemoryBuilder::~CInMemoryBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInMemoryBuilder::BuildDatablocks( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, const CORE::CString& prefix, const GUCEF::vector< UInt32 >& materials, bool needsDefault,
                                   const CORE::CString::StringVector& materialNames, const CORE::CString& defaultMaterial, CORE::CDataNode& built )
{GUCEF_TRACE;

    if ( materials.empty() && !needsDefault )
        return;
    Ogre::HlmsManager* hlms = Ogre::Root::getSingleton().getHlmsManager();
    if ( GUCEF_NULL == hlms || GUCEF_NULL == hlms->getHlms( Ogre::HLMS_PBS ) || GUCEF_NULL == hlms->getHlms( Ogre::HLMS_UNLIT ) )
    {
        m_report.AddInfo( COgreNextCooker::TargetName, prefix, "the application has no HLMS PBS and Unlit: no datablocks are made for the materials without a name" );
        return;
    }

    // without a place for them the materials have no textures, which are files of the intermediate and not resources of the application
    const CORE::CString textureRoot = options.GetAttributeValueOrChildValueByName( "textureRoot" ).AsString( CORE::CString::Empty, true );
    const CORE::CString textureGroup = options.GetAttributeValueOrChildValueByName( "textureGroup" ).AsString( CORE::CString::Empty, true );
    const bool hasTextures = !textureRoot.IsNULLOrEmpty() && !textureGroup.IsNULLOrEmpty();
    ASSETCONVERTER::CAssetScene plain( scene );
    for ( size_t m=0; m<plain.m_materials.size(); ++m )
    {
        ASSETCONVERTER::CAssetMaterial& material = plain.m_materials[ m ];
        material.SelectTangentFrame( true );
        GUCEF::vector< ASSETCONVERTER::CAssetTextureReference* > references;
        material.GetTextureReferences( references );
        for ( size_t r=0; r<references.size() && !hasTextures; ++r )
            *references[ r ] = ASSETCONVERTER::CAssetTextureReference();
        material.m_extensions.Clear();
    }
    const CMaterialPlanTable plans( plain, m_report );
    // pictures instead of block compressed textures: what is built is shown once, and compression takes longer than all the rest
    ASSETCONVERTER::CCookProfile profile;
    for ( UInt32 u=0; u<ASSETCONVERTER::TEXTUREUSAGE_COUNT; ++u )
        if ( ASSETCONVERTER::TEXTUREUSAGE_HDR != u )
            profile.m_textureFormats[ u ] = "png";
    profile.m_alphaTextureFormat.Clear();
    profile.m_maxTextureSize = MaxTextureSize;
    ASSETCONVERTER::CTextureCooker textures( hasTextures ? ASSETCONVERTER::CVfsPaths::Join( textureRoot, prefix ) : CORE::CString::Empty, hasTextures ? prefix : CORE::CString::Empty,
                                             CORE::CString::Empty, CORE::CString::Empty, profile, COgreNextCooker::TargetName );
    CHlmsMaterialWriter document( plain, plans, textures, profile, prefix + "/blocks", m_report );
    for ( size_t m=0; m<materials.size(); ++m )
        document.AddMaterial( materialNames[ materials[ m ] ], (Int32) materials[ m ] );
    if ( needsDefault )
        document.AddMaterial( defaultMaterial, -1 );
    const CORE::CString documentText = document.GetText();
    for ( size_t r=0; r<document.GetReferences().size(); ++r )
    {
        CORE::CString name;
        if ( textures.ToResourceName( document.GetReferences()[ r ], name ) )
            built.AddChild( "texture" )->SetValue( name );
    }
    try
    {
        // the archives of the group have listed their files before these were written
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( hasTextures && groups.resourceGroupExists( textureGroup.STL_String() ) )
        {
            const Ogre::ResourceGroupManager::LocationList& locations = groups.getResourceLocationList( textureGroup.STL_String() );
            for ( Ogre::ResourceGroupManager::LocationList::const_iterator l = locations.begin(); l != locations.end(); ++l )
            {
                PLUGINGLUE::OGRENEXTCOMMON::COgreVfsArchive* archive = dynamic_cast< PLUGINGLUE::OGRENEXTCOMMON::COgreVfsArchive* >( (*l)->archive );
                if ( GUCEF_NULL != archive )
                    archive->InvalidateListing();
            }
        }
        Ogre::HlmsJson json( hlms, GUCEF_NULL );
        json.loadMaterials( prefix.STL_String(), ( hasTextures ? textureGroup : COgreNextCookEnvironment::ResourceGroupName ).STL_String(), documentText.C_String(), Ogre::BLANKSTRING );
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( COgreNextCooker::TargetName, prefix, "the datablocks cannot be made: " + CORE::CString( e.getDescription() ) );
    }
    CORE::CString::StringVector names;
    for ( size_t m=0; m<materials.size(); ++m )
        names.push_back( materialNames[ materials[ m ] ] );
    if ( needsDefault )
        names.push_back( defaultMaterial );
    for ( size_t n=0; n<names.size(); ++n )
        if ( GUCEF_NULL != hlms->getDatablockNoDefault( names[ n ].STL_String() ) )
            built.AddChild( "material" )->SetValue( names[ n ] );
}

/*-------------------------------------------------------------------------*/

bool
CInMemoryBuilder::Build( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CDataNode& built )
{GUCEF_TRACE;

    const CORE::CString prefix = options.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    if ( prefix.IsNULLOrEmpty() )
    {
        m_report.AddError( COgreNextCooker::TargetName, scene.m_name, "an in-memory build needs a name" );
        return false;
    }
    built.SetAttribute( "resourceGroup", COgreNextCookEnvironment::ResourceGroupName );

    // the datablocks as the options name them: what a mesh of the cook would use, by index of the material of the scene
    CORE::CString::StringVector materialNames;
    GUCEF::vector< UInt32 > unnamed;
    const CORE::CDataNode* materials = options.FindChild( "materials" );
    const CORE::CDataNode* named = GUCEF_NULL != materials ? materials->GetFirstChild() : GUCEF_NULL;
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
    {
        CORE::CString name;
        if ( GUCEF_NULL != named )
        {
            name = named->GetValue().AsString( CORE::CString::Empty, true );
            named = named->GetNext();
        }
        if ( name.IsNULLOrEmpty() )
        {
            name = prefix + "/material" + CORE::UInt32ToString( (UInt32) m );
            unnamed.push_back( (UInt32) m );
        }
        materialNames.push_back( name );
    }
    bool withoutMaterial = false;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
            withoutMaterial = withoutMaterial || scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex < 0 || (size_t) scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex >= scene.m_materials.size();
    CORE::CString defaultMaterial = options.GetAttributeValueOrChildValueByName( "defaultMaterial" ).AsString( CORE::CString::Empty, true );
    const bool needsDefault = defaultMaterial.IsNULLOrEmpty() && withoutMaterial;
    if ( defaultMaterial.IsNULLOrEmpty() )
        defaultMaterial = prefix + "/default";

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope renderContext;
    Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    if ( GUCEF_NULL == renderSystem || GUCEF_NULL == renderSystem->getVaoManager() )
    {
        m_report.AddError( COgreNextCooker::TargetName, prefix, "the render system of OgreNext is not initialised: there are no buffers for the meshes" );
        return false;
    }
    BuildDatablocks( scene, options, prefix, unnamed, needsDefault, materialNames, defaultMaterial, built );

    bool ok = true;
    GUCEF::vector< PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr > skeletons( scene.m_skins.size() );
    for ( size_t s=0; s<scene.m_skins.size(); ++s )
    {
        CSkeletonCooker cooker( scene, m_report );
        const CORE::CString name = prefix + "/skeleton" + CORE::UInt32ToString( (UInt32) s );
        if ( !cooker.Build( (UInt32) s, name ) )
        {
            ok = false;
            continue;
        }
        skeletons[ s ] = cooker.GetSkeleton();
        cooker.Keep();
        CORE::CDataNode* entry = built.AddChild( "skeleton" );
        entry->SetAttribute( "name", name );
        entry->SetAttribute( "skin", CORE::UInt32ToString( (UInt32) s ) );
    }

    // the levels of detail that the source has; none are generated
    ASSETCONVERTER::CCookSettings settings;
    settings.m_lodPolicy = "source";
    OGRECOMMON::CAssetLodPlan lodPlan( settings, COgreNextCooker::TargetName, m_report );
    if ( options.GetAttributeValueOrChildValueByName( "levels" ).AsBool( false, true ) )
        lodPlan.Build( scene, CORE::CDataNode() );

    // a mesh per mesh and skin that a node shows, as the cook makes them
    const CMaterialPlanTable plans( scene, m_report );
    GUCEF::set< std::pair< Int32, Int32 > > done;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ n ];
        if ( node.mesh < 0 || (size_t) node.mesh >= scene.m_meshes.size() || lodPlan.IsSecondaryNode( (UInt32) n ) )
            continue;
        bool skinnedMesh = false;
        for ( size_t s=0; s<scene.m_meshes[ node.mesh ].subMeshes.size(); ++s )
            skinnedMesh = skinnedMesh || scene.m_meshes[ node.mesh ].subMeshes[ s ].IsSkinned();
        const Int32 skin = ( skinnedMesh && node.skin >= 0 && (size_t) node.skin < scene.m_skins.size() && skeletons[ node.skin ] ) ? node.skin : -1;
        if ( !done.insert( std::pair< Int32, Int32 >( node.mesh, skin ) ).second )
            continue;
        CMeshCooker::TUInt32Vector users;
        for ( size_t u=0; u<scene.m_nodes.size(); ++u )
            if ( scene.m_nodes[ u ].mesh == node.mesh )
                users.push_back( (UInt32) u );
        const CORE::CString name = prefix + "/mesh" + CORE::Int32ToString( node.mesh ) + ( skin >= 0 ? "_skin" + CORE::Int32ToString( skin ) : CORE::CString::Empty );
        CMeshCooker cooker( m_environment, scene, plans, m_report );
        cooker.SetRuntimeVaoManager( renderSystem->getVaoManager() );
        CMeshCooker::TUInt32Vector levelMeshes;
        OGRECOMMON::CLodTable::TLevelVector levels;
        const CMeshCooker::TUInt32Vector& levelNodes = lodPlan.GetLevelNodes( (UInt32) n );
        for ( size_t l=0; l<levelNodes.size(); ++l )
        {
            const Int32 levelMesh = scene.m_nodes[ levelNodes[ l ] ].mesh;
            if ( levelMesh < 0 || (size_t) levelMesh >= scene.m_meshes.size() || levelMesh == node.mesh || scene.m_nodes[ levelNodes[ l ] ].skin != node.skin )
                continue;
            levelMeshes.push_back( (UInt32) levelMesh );
            levels.push_back( lodPlan.GetLevels( (UInt32) n )[ l ] );
        }
        if ( !levelMeshes.empty() )
            cooker.SetAuthoredLevels( levelMeshes, levels, settings.m_profile.m_lodBias );
        if ( !cooker.Build( (UInt32) node.mesh, name, materialNames, defaultMaterial, skin >= 0 ? skeletons[ skin ] : PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), users ) )
        {
            ok = false;
            continue;
        }
        if ( !cooker.GetLevelProblem().IsNULLOrEmpty() )
            m_report.AddApproximation( COgreNextCooker::TargetName, scene.m_meshes[ node.mesh ].name, "the authored levels of detail are not in the mesh: " + cooker.GetLevelProblem() );
        cooker.Keep();
        CORE::CDataNode* entry = built.AddChild( "mesh" );
        entry->SetAttribute( "name", name );
        entry->SetAttribute( "mesh", CORE::Int32ToString( node.mesh ) );
        entry->SetAttribute( "skin", CORE::Int32ToString( skin ) );
        entry->SetAttribute( "skeleton", skin >= 0 ? prefix + "/skeleton" + CORE::Int32ToString( skin ) : CORE::CString::Empty );
        entry->SetAttribute( "meshApi", "v2" );
        entry->SetAttribute( "levels", CORE::UInt32ToString( cooker.GetLevelCount() + 1 ) );
    }
    return ok && GUCEF_NULL != built.FindChild( "mesh" );
}

/*-------------------------------------------------------------------------*/

void
CInMemoryBuilder::Release( const CORE::CDataNode& built )
{GUCEF_TRACE;

    typedef PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonManager TSkeletonManager;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return;
    const Ogre::String group = built.GetAttributeValueOrChildValueByName( "resourceGroup" ).AsString( COgreNextCookEnvironment::ResourceGroupName, true ).STL_String();
    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope renderContext;
    // the meshes first: they hold on to their skeletons and name their datablocks, which use the textures
    bool isInUse = false;
    for ( UInt32 pass=0; pass<4; ++pass )
    {
        for ( const CORE::CDataNode* child = built.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        {
            const CORE::CDataNode& entry = *child;
            if ( 0 == pass && "mesh" == entry.GetName() && GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() )
            {
                const Ogre::ResourcePtr mesh = Ogre::MeshManager::getSingleton().getResourceByName( entry.GetAttributeValue( "name" ).AsString().STL_String(), group );
                if ( mesh )
                    Ogre::MeshManager::getSingleton().remove( mesh->getHandle() );
            }
            else
            if ( 1 == pass && "skeleton" == entry.GetName() && GUCEF_NULL != TSkeletonManager::getSingletonPtr() )
            {
                const Ogre::ResourcePtr skeleton = TSkeletonManager::getSingleton().getResourceByName( entry.GetAttributeValue( "name" ).AsString().STL_String(), group );
                if ( skeleton )
                    TSkeletonManager::getSingleton().remove( skeleton->getHandle() );
            }
            else
            if ( 2 == pass && "material" == entry.GetName() )
            {
                Ogre::HlmsManager* hlms = Ogre::Root::getSingleton().getHlmsManager();
                const CORE::CString name = entry.GetValue().AsString();
                Ogre::HlmsDatablock* datablock = GUCEF_NULL != hlms ? hlms->getDatablockNoDefault( name.STL_String() ) : GUCEF_NULL;
                if ( GUCEF_NULL == datablock )
                    continue;
                if ( datablock->getLinkedRenderables().empty() )
                {
                    datablock->getCreator()->destroyDatablock( datablock->getName() );
                    continue;
                }
                isInUse = true;
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "assetcookerOGRENEXT: The datablock " << name << " is still in use and stays" );
            }
            else
            if ( 3 == pass && !isInUse && "texture" == entry.GetName() )
            {
                Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
                Ogre::TextureGpuManager* textures = GUCEF_NULL != renderSystem ? renderSystem->getTextureGpuManager() : GUCEF_NULL;
                Ogre::TextureGpu* texture = GUCEF_NULL != textures ? textures->findTextureNoThrow( Ogre::IdString( entry.GetValue().AsString().STL_String() ) ) : GUCEF_NULL;
                if ( GUCEF_NULL != texture )
                    textures->destroyTexture( texture );
            }
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
