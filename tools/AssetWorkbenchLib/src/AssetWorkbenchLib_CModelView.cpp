/*
 *  AssetWorkbenchLib: the model view: an Ogre mesh in a stage with display modes, bounds, bones, animation, LOD and sub mesh controls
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

#include <math.h>
#include <algorithm>

#include <Ogre.h>
#include <OgreCodec.h>
#include <OgreShaderGenerator.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H
#include "AssetWorkbenchLib_CStageCaptureScope.h"
#define ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#include "AssetWorkbenchLib_CWorkbenchMaterials.h"
#define ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H ? */

#include "AssetWorkbenchLib_CSceneView.h"
#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

#include "AssetWorkbenchLib_CModelView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxVectorLines = 60000;
const UInt32 MaxMaterialChoices = 300;

/** What an untextured white material is made, so that the lights can shade it: one of a flat white model has no shape to read */
const Float32 UntexturedGrey = 0.78f;

/** The binding of a mesh that holds the names of the materials its loader made */
const char* const LoaderMaterialsBinding = "AssetWorkbenchLoaderMaterials";

CORE::CString
Number( Float64 value, Int32 decimals )
{
    return GUI::CPropertyRowDescriptor::NumberToText( value, decimals );
}

/**
 *  A nice size for the cells of the grid: 1, 2 or 5 times a power of ten, near an eighth of the width of the model. The grid then
 *  reaches about as far as the model is wide: all of it is in front of the camera of the framed view, where the lines do not
 *  have to be cut by the near plane (software rasterizers of Vulkan draw those with artifacts)
 */
Float32
NiceGridUnit( Float32 size )
{
    if ( size <= 0.0f )
        return 1.0f;
    const Float32 target = size / 8.0f;
    const Float32 magnitude = powf( 10.0f, floorf( log10f( target ) ) );
    const Float32 normalized = target / magnitude;
    const Float32 nice = normalized < 1.5f ? 1.0f : ( normalized < 3.5f ? 2.0f : ( normalized < 7.5f ? 5.0f : 10.0f ) );
    return nice * magnitude;
}

void
DrawLine( Ogre::uchar* pixels, UInt32 size, Float32 x0, Float32 y0, Float32 x1, Float32 y1, UInt8 r, UInt8 g, UInt8 b )
{
    // a line in steps of half a pixel: the layout is a picture to look at, not a rasterizer to be exact
    const Float32 dx = x1 - x0;
    const Float32 dy = y1 - y0;
    const Float32 length = sqrtf( dx*dx + dy*dy );
    const UInt32 steps = (UInt32) ( length * 2.0f ) + 1;
    for ( UInt32 i=0; i<=steps; ++i )
    {
        const Float32 t = (Float32) i / (Float32) steps;
        const Int32 x = (Int32) ( x0 + dx * t + 0.5f );
        const Int32 y = (Int32) ( y0 + dy * t + 0.5f );
        if ( x < 0 || y < 0 || x >= (Int32) size || y >= (Int32) size )
            continue;
        Ogre::uchar* pixel = pixels + ( (size_t) y * size + (size_t) x ) * 4;
        pixel[ 0 ] = r;
        pixel[ 1 ] = g;
        pixel[ 2 ] = b;
        pixel[ 3 ] = 255;
    }
}

/** An entity of any scene manager shows the mesh: another view (the main one while a thumbnail is drawn, a second stage) still uses it */
bool
IsMeshShown( const Ogre::MeshPtr& mesh )
{
    if ( !mesh || GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return false;
    const Ogre::SceneManagerInstanceMap& sceneManagers = Ogre::Root::getSingleton().getSceneManagers();
    for ( Ogre::SceneManagerInstanceMap::const_iterator m = sceneManagers.begin(); m != sceneManagers.end(); ++m )
    {
        const Ogre::SceneManager::MovableObjectMap& entities = (*m).second->getMovableObjects( Ogre::MOT_ENTITY );
        for ( Ogre::SceneManager::MovableObjectMap::const_iterator e = entities.begin(); e != entities.end(); ++e )
            if ( static_cast< Ogre::Entity* >( (*e).second )->getMesh() == mesh )
                return true;
    }
    return false;
}

/** A mesh read from a file goes from its manager with the skeleton its loader made: a mesh of that name loaded later makes that skeleton again */
void
RemoveMeshAndSkeleton( const Ogre::MeshPtr& mesh )
{
    const Ogre::String skeletonName = mesh->getSkeletonName();
    const Ogre::String groupName = mesh->getGroup();
    Ogre::MeshManager::getSingleton().remove( mesh );
    if ( !skeletonName.empty() && Ogre::SkeletonManager::getSingleton().resourceExists( skeletonName, groupName ) )
        Ogre::SkeletonManager::getSingleton().remove( skeletonName, groupName );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CModelView::CModelView( CWorkbenchStage& stage )
    : m_stage( stage )
    , m_mesh()
    , m_entity( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_meshName()
    , m_groupName()
    , m_statistics()
    , m_displayMode( DISPLAYMODE_SHADED )
    , m_boundsVisible( false )
    , m_skeletonVisible( false )
    , m_skeleton( stage )
    , m_weights()
    , m_rigSelection( GUCEF_NULL )
    , m_heatBones()
    , m_forcedLod( -1 )
    , m_cameraDistance( 0.0f )
    , m_selectedClip( -1 )
    , m_clips()
    , m_animator()
    , m_morph()
    , m_morphClips( false )
    , m_morphDriven( false )
    , m_morphNames()
    , m_morphValues()
    , m_baseMaterials()
    , m_subMeshVisible()
    , m_ownedMaterials()
    , m_meshIsManual( false )
    , m_upAxis( UPAXIS_AUTOMATIC )
    , m_placement( PLACEMENT_AUTOMATIC )
    , m_presentationOrientation( Ogre::Quaternion::IDENTITY )
    , m_presentationOffset( Ogre::Vector3::ZERO )
    , m_geometryBounds()
    , m_framingBounds()
    , m_reach( 0.0f )
    , m_holdNext( false )
    , m_heldMesh()
    , m_heldMeshIsManual( false )
    , m_heldGroup()
    , m_heldMaterials()
    , m_heldTextures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelView::~CModelView()
{GUCEF_TRACE;

    m_holdNext = false;
    Unload();
    ReleaseHeld();
}

/*-------------------------------------------------------------------------*/

CModelView::SPreparedMesh::SPreparedMesh( void )
    : assimp()
    , mesh()
    , valid( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CModelView::PrepareMesh( const CORE::CString& groupName, const CORE::CString& meshName, SPreparedMesh& prepared, const CAssetLoadControl* control )
{GUCEF_TRACE;

    prepared = SPreparedMesh();
    try
    {
        // a source model: the import by the codec, the part that takes the time. The codec has a prepare mode that touches no Ogre object
        const CORE::CString extension = CAssetTypeResolver::GetExtension( meshName ).Lowercase();
        Ogre::Codec* codec = "mesh" != extension ? Ogre::Codec::getCodec( extension.STL_String() ) : GUCEF_NULL;
        if ( GUCEF_NULL != codec )
        {
            Ogre::DataStreamPtr raw = Ogre::ResourceGroupManager::getSingleton().openResource( meshName.STL_String(), groupName.STL_String() );
            Ogre::DataStreamPtr data( OGRE_NEW Ogre::MemoryDataStream( meshName.STL_String(), raw ) );
            if ( GUCEF_NULL != control && control->IsCancelled() )
                return false;
            prepared.assimp = Ogre::Any( groupName.STL_String() );
            codec->decode( data, Ogre::Any( &prepared.assimp ) );
            // a codec that has no prepare mode leaves the group name in it: the plain load does everything then
            if ( !prepared.assimp.has_value() || prepared.assimp.type() == typeid( Ogre::String ) )
                prepared.assimp = Ogre::Any();
            if ( GUCEF_NULL != control && control->IsCancelled() )
                return false;
        }

        // Ogre's own split: a mesh that is new is prepared (its file read into memory) here, and loaded on the thread of the renderer
        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        if ( !meshes.getByName( meshName.STL_String(), groupName.STL_String() ) )
        {
            Ogre::MeshPtr mesh = Ogre::static_pointer_cast< Ogre::Mesh >( meshes.createOrRetrieve( meshName.STL_String(), groupName.STL_String(), false, GUCEF_NULL, GUCEF_NULL,
                                                                                                      Ogre::HBU_GPU_ONLY, Ogre::HBU_GPU_ONLY, true, true ).first );
            mesh->prepare();
            prepared.mesh = mesh;
        }
        prepared.valid = true;
        return !( GUCEF_NULL != control && control->IsCancelled() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CModelView: The model " << meshName << " cannot be prepared: " << e.getDescription() );
        DiscardPrepared( prepared );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::DiscardPrepared( SPreparedMesh& prepared )
{GUCEF_TRACE;

    try
    {
        if ( prepared.mesh && !prepared.mesh->isLoaded() && GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() )
            Ogre::MeshManager::getSingleton().remove( prepared.mesh );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: A prepared mesh cannot be let go of: " << e.getDescription() );
    }
    prepared = SPreparedMesh();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::LoadMesh( const CORE::CString& groupName, const CORE::CString& meshName )
{GUCEF_TRACE;

    SPreparedMesh none;
    return LoadMesh( groupName, meshName, none );
}

/*-------------------------------------------------------------------------*/

bool
CModelView::LoadMesh( const CORE::CString& groupName, const CORE::CString& meshName, SPreparedMesh& prepared )
{GUCEF_TRACE;

    Unload();
    if ( !m_stage.IsInitialized() )
        return false;

    try
    {
        // what the loader makes besides the mesh (the materials of a source model) goes away with it
        GUCEF::set< Ogre::String > materialsBefore;
        {
            Ogre::ResourceManager::ResourceMapIterator materials = Ogre::MaterialManager::getSingleton().getResourceIterator();
            while ( materials.hasMoreElements() )
                materialsBefore.insert( materials.getNext()->getName() );
        }

        // a mesh that the application made itself (a prefab, a converted manual object) is shown as it is; one that was read from a file
        // is read again, as the file may have changed
        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        Ogre::MeshPtr existing = meshes.getByName( meshName.STL_String(), groupName.STL_String() );
        m_meshIsManual = existing && existing->isManuallyLoaded();
        if ( m_meshIsManual )
            m_mesh = existing;
        else
        if ( existing && existing->isLoaded() && IsMeshShown( existing ) )
        {
            // another view shows it (the main view, while the thumbnail of the open model is drawn): that view keeps its mesh, this one
            // shows the same; the last view that lets go of it takes it out of the manager
            m_mesh = existing;
            DiscardPrepared( prepared );
        }
        else
        {
            // a mesh that was prepared on a thread of a pool is the one that is loaded; any other of that name is taken away, with its skeleton
            const bool preparedMesh = existing && prepared.mesh == existing;
            if ( existing && !preparedMesh )
                RemoveMeshAndSkeleton( existing );
            // with copies of the buffers in memory: the inspection reads the geometry back, which a render system without them
            // (Vulkan) cannot do reliably
            m_mesh = preparedMesh ? existing : Ogre::static_pointer_cast< Ogre::Mesh >( meshes.createOrRetrieve( meshName.STL_String(), groupName.STL_String(), false, GUCEF_NULL, GUCEF_NULL,
                                                                                                                 Ogre::HBU_GPU_ONLY, Ogre::HBU_GPU_ONLY, true, true ).first );
            if ( prepared.assimp.has_value() )
                m_mesh->getUserObjectBindings().setUserAny( "_AssimpPrepared", prepared.assimp );
            m_mesh->load();
            m_mesh->getUserObjectBindings().eraseUserAny( "_AssimpPrepared" );
            prepared = SPreparedMesh();
        }
        if ( !m_mesh )
            return false;

        Ogre::ResourceManager::ResourceMapIterator materialsAfter = Ogre::MaterialManager::getSingleton().getResourceIterator();
        while ( materialsAfter.hasMoreElements() )
        {
            const Ogre::String name = materialsAfter.getNext()->getName();
            if ( materialsBefore.find( name ) == materialsBefore.end() )
                m_ownedMaterials.push_back( name );
        }
        // the materials the loader made are kept with the mesh: a view that shows it too lets go of them when it is the last one
        if ( !m_meshIsManual )
        {
            Ogre::UserObjectBindings& bindings = m_mesh->getUserObjectBindings();
            if ( m_ownedMaterials.empty() && bindings.getUserAny( LoaderMaterialsBinding ).has_value() )
                m_ownedMaterials = Ogre::any_cast< CORE::CString::StringVector >( bindings.getUserAny( LoaderMaterialsBinding ) );
            else
                bindings.setUserAny( LoaderMaterialsBinding, Ogre::Any( m_ownedMaterials ) );
        }

        m_meshName = meshName;
        m_groupName = groupName;
        m_entity = m_stage.GetSceneManager()->createEntity( m_mesh );
        m_node = m_stage.GetContentNode()->createChildSceneNode();
        m_node->attachObject( m_entity );

        const UInt32 subMeshCount = (UInt32) m_entity->getNumSubEntities();
        m_baseMaterials.clear();
        m_baseMaterialGroups.clear();
        m_subMeshVisible.assign( subMeshCount, true );
        for ( UInt32 i=0; i<subMeshCount; ++i )
        {
            m_baseMaterials.push_back( m_entity->getSubEntity( i )->getMaterialName() );
            m_baseMaterialGroups.push_back( m_entity->getSubEntity( i )->getMaterial() ? m_entity->getSubEntity( i )->getMaterial()->getGroup() : Ogre::String() );
        }

        ApplySourceColourSpace( meshName, m_baseMaterials, m_baseMaterialGroups );
        RemoveMissingTextures();
        CMeshInspector::GetStatistics( m_mesh, m_statistics );
        if ( 0 == m_statistics.subMeshCount || 0 == m_statistics.vertexCount )
        {
            // an importer that failed leaves an empty mesh behind (its reason is in the log of Ogre)
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CModelView: The model " << meshName << " has no geometry: it was not read" );
            Unload();
            return false;
        }
        // the bounds of the vertices, without the padding Ogre adds to those of the mesh: placement and sizes are exact
        GUCEF::vector< Ogre::AxisAlignedBox > partBounds;
        CORE::CString::StringVector partNames;
        if ( !CMeshInspector::GetGeometryBounds( m_mesh, m_geometryBounds, &partBounds, &partNames ) )
            m_geometryBounds = m_mesh->getBounds();
        // a model with a sky dome or a cloud ring is framed on what is not those; they stay in the picture (the far plane reaches them)
        UInt32 left = 0;
        m_framingBounds = m_geometryBounds;
        m_reach = 0.0f;
        if ( partBounds.size() > 1 && CSceneView::GetFramingBox( partBounds, partNames, 20.0f, m_framingBounds, left ) && left > 0 )
        {
            const Ogre::Vector3 middle = m_framingBounds.getCenter();
            const Ogre::AxisAlignedBox::Corners corners = m_geometryBounds.getAllCorners();
            for ( UInt32 c=0; c<8; ++c )
                m_reach = std::max( m_reach, ( corners[ c ] - middle ).length() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: " << left << " of " << (UInt32) partBounds.size() << " parts (a sky or giant background) are left out of the frame of " << meshName );
        }
        else
            m_framingBounds = m_geometryBounds;
        ApplyPresentation();
        CollectClips();
        if ( GUCEF_NULL != m_entity->getSkeleton() )
        {
            const Ogre::Vector3 halfSize = m_geometryBounds.isFinite() ? m_geometryBounds.getHalfSize() : Ogre::Vector3::UNIT_SCALE;
            m_skeleton.Attach( m_entity, halfSize.length() );
            m_skeleton.SetVisible( m_skeletonVisible );
        }
        m_forcedLod = -1;
        m_selectedClip = -1;
        m_displayMode = DISPLAYMODE_SHADED;
        m_stage.SetWireframe( false );
        ApplyMaterials();
        m_stage.MarkDirty();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: Loaded " << meshName << ": " << m_statistics.vertexCount << " vertices, " << m_statistics.triangleCount
            << " triangles, " << m_statistics.subMeshCount << " sub meshes, " << m_statistics.boneCount << " bones, " << m_statistics.materialCount << " materials, "
            << m_statistics.textureCount << " textures" );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CModelView: The model " << meshName << " cannot be loaded: " << e.getDescription() );
        Unload();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::HoldOnUnload( void )
{GUCEF_TRACE;

    m_holdNext = true;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::HasHeld( void ) const
{GUCEF_TRACE;

    return (bool) m_heldMesh;
}

/*-------------------------------------------------------------------------*/

void
CModelView::ReleaseHeld( void )
{GUCEF_TRACE;

    if ( !m_heldMesh )
        return;
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            const bool shownElsewhere = IsMeshShown( m_heldMesh ) || m_heldMesh == m_mesh;
            if ( !m_heldMeshIsManual && !shownElsewhere )
                RemoveMeshAndSkeleton( m_heldMesh );
            if ( !shownElsewhere )
            {
                for ( size_t i=0; i<m_heldMaterials.size(); ++i )
                    if ( Ogre::MaterialManager::getSingleton().resourceExists( m_heldMaterials[ i ].STL_String() ) )
                        Ogre::MaterialManager::getSingleton().remove( m_heldMaterials[ i ].STL_String() );
                for ( size_t i=0; i<m_heldTextures.size(); ++i )
                {
                    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName( m_heldTextures[ i ].STL_String(), m_heldGroup.STL_String() );
                    if ( texture )
                        texture->unload();
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The held model cannot be let go of: " << e.getDescription() );
        }
    }
    m_heldMesh.reset();
    m_heldMeshIsManual = false;
    m_heldGroup.Clear();
    m_heldMaterials.clear();
    m_heldTextures.clear();
}

/*-------------------------------------------------------------------------*/

void
CModelView::ApplySourceColourSpace( const CORE::CString& meshName, const CORE::CString::StringVector& baseMaterials, const CORE::CString::StringVector& baseMaterialGroups )
{GUCEF_TRACE;

    static const char* const AppliedBinding = "AssetWorkbench.GammaEncodedFactors";

    const CORE::CString name = meshName.Lowercase();
    if ( !name.EndsWith( ".gltf" ) && !name.EndsWith( ".glb" ) )
        return;
    for ( size_t i=0; i<baseMaterials.size() && i<baseMaterialGroups.size(); ++i )
    {
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( baseMaterials[ i ].STL_String(), baseMaterialGroups[ i ].STL_String() );
        if ( !material || material->getGroup() == Ogre::RGN_INTERNAL || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
            continue;
        Ogre::UserObjectBindings& bindings = material->getTechnique( 0 )->getPass( 0 )->getUserObjectBindings();
        if ( bindings.getUserAny( AppliedBinding ).has_value() )
            continue;
        bindings.setUserAny( AppliedBinding, Ogre::Any( true ) );
        const bool physicallyBased = CWorkbenchStage::IsPhysicallyBased( material );
        for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = material->getTechnique( t );
            for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
            {
                Ogre::Pass* pass = technique->getPass( p );
                const Ogre::ColourValue factor = pass->getDiffuse();
                const Ogre::ColourValue encoded( powf( std::max( factor.r, 0.0f ), 1.0f / 2.2f ), powf( std::max( factor.g, 0.0f ), 1.0f / 2.2f ),
                                                 powf( std::max( factor.b, 0.0f ), 1.0f / 2.2f ), factor.a );
                pass->setDiffuse( encoded );
                if ( !physicallyBased )
                    pass->setAmbient( Ogre::ColourValue( encoded.r, encoded.g, encoded.b ) );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::RemoveMissingTextures( void )
{GUCEF_TRACE;

    RemoveMissingTextures( m_baseMaterials, m_baseMaterialGroups, m_groupName );
}

/*-------------------------------------------------------------------------*/

void
CModelView::RemoveMissingTextures( const CORE::CString::StringVector& baseMaterials, const CORE::CString::StringVector& baseMaterialGroups, const CORE::CString& groupName )
{GUCEF_TRACE;

    // a source model names the pictures its author had on the disk: what is not in the mount is taken off the material, which then
    // shows its own colours, instead of a layer that Ogre fills with its blank texture
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    GUCEF::set< Ogre::String > warned;
    for ( size_t i=0; i<baseMaterials.size(); ++i )
    {
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( baseMaterials[ i ].STL_String(), baseMaterialGroups[ i ].STL_String() );
        if ( !material )
            continue;
        bool removed = false;
        for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = material->getTechnique( t );
            for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
            {
                Ogre::Pass* pass = technique->getPass( p );
                for ( int u=(int) pass->getNumTextureUnitStates()-1; u>=0; --u )
                {
                    Ogre::TextureUnitState* unit = pass->getTextureUnitState( (unsigned short) u );
                    if ( 0 == unit->getNumFrames() || unit->getTextureName().empty() )
                        continue;
                    const Ogre::String name = unit->getTextureName();
                    // a file of the mount, or a picture that came inside of the model and was made by the loader
                    Ogre::TexturePtr known = Ogre::TextureManager::getSingleton().getByName( name, groupName.STL_String() );
                    if ( groups.resourceExists( groupName.STL_String(), name ) || ( known && known->isLoaded() ) )
                        continue;
                    if ( warned.insert( name ).second )
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The picture " << name << " of material " << baseMaterials[ i ] << " is not in the mount: the material is shown without it" );
                    pass->removeTextureUnitState( (unsigned short) u );
                    removed = true;
                }
            }
        }
        // the materials of the workbench itself (the one that shows the colours of the vertices) are as they are made, whoever uses them
        if ( material->getGroup() == Ogre::RGN_INTERNAL )
            continue;
        // the colours of the vertices tint a material only when it is asked for (the display mode Vertex colours): a loader turns the tracking
        // on for every mesh that has them, but in a source engine they are masks or data of a shader far more often than a tint, and the
        // source material does not say which. A material that has no picture is white at best: a light grey, so that the lights shade it
        for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = material->getTechnique( t );
            for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
            {
                Ogre::Pass* pass = technique->getPass( p );
                if ( Ogre::TVC_NONE != pass->getVertexColourTracking() )
                {
                    pass->setVertexColourTracking( Ogre::TVC_NONE );
                    removed = true;
                }
                if ( 0 == pass->getNumTextureUnitStates() && pass->getLightingEnabled() )
                {
                    const Ogre::ColourValue diffuse = pass->getDiffuse();
                    if ( diffuse.r > 0.97f && diffuse.g > 0.97f && diffuse.b > 0.97f )
                    {
                        pass->setDiffuse( Ogre::ColourValue( UntexturedGrey, UntexturedGrey, UntexturedGrey, diffuse.a ) );
                        pass->setAmbient( Ogre::ColourValue( UntexturedGrey, UntexturedGrey, UntexturedGrey ) );
                        removed = true;
                    }
                }
            }
        }
        // the loader told the shader generator which layer is the normal map: with a layer gone that state is wrong, and the generator
        // fails on it when it draws. Without its state it makes the default one for what is left of the material
        if ( removed && GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
            Ogre::RTShader::ShaderGenerator::getSingleton().removeAllShaderBasedTechniques( *material );
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::ClearLines( void )
{GUCEF_TRACE;

    m_stage.ClearLineObjects();
}

/*-------------------------------------------------------------------------*/

void
CModelView::Unload( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() && m_stage.IsInitialized() )
    {
        try
        {
            ClearLines();
            m_weights.Detach();
            m_skeleton.Detach();
            m_animator.Detach();
            m_morph.Detach();
            if ( GUCEF_NULL != m_entity )
            {
                m_node->detachObject( m_entity );
                m_stage.GetSceneManager()->destroyEntity( m_entity );
                m_stage.GetContentNode()->removeAndDestroyChild( m_node );

                // what is shown next starts from the coordinates of the stage
                m_stage.GetContentNode()->setOrientation( Ogre::Quaternion::IDENTITY );
                m_stage.GetContentNode()->setPosition( Ogre::Vector3::ZERO );
                m_stage.MarkDirty();
            }
            m_entity = GUCEF_NULL;
            m_node = GUCEF_NULL;

            // the mesh, its skeleton and the materials its loader made, and the textures they used are let go of the GPU, unless another
            // view still shows the mesh: the last one to let go of it does that. Held ones wait for ReleaseHeld()
            const bool held = m_holdNext && m_mesh;
            if ( held )
            {
                ReleaseHeld();
                m_heldMesh = m_mesh;
                m_heldMeshIsManual = m_meshIsManual;
                m_heldGroup = m_groupName;
                m_heldMaterials = m_ownedMaterials;
                m_heldTextures = m_statistics.textureNames;
                m_ownedMaterials.clear();
                m_mesh.reset();
            }
            m_holdNext = false;
            const bool shownElsewhere = IsMeshShown( m_mesh );
            if ( m_mesh && !m_meshIsManual && !shownElsewhere )
                RemoveMeshAndSkeleton( m_mesh );
            if ( !shownElsewhere && !held )
            {
                for ( size_t i=0; i<m_ownedMaterials.size(); ++i )
                    if ( Ogre::MaterialManager::getSingleton().resourceExists( m_ownedMaterials[ i ].STL_String() ) )
                        Ogre::MaterialManager::getSingleton().remove( m_ownedMaterials[ i ].STL_String() );
                for ( size_t i=0; i<m_statistics.textureNames.size(); ++i )
                {
                    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName( m_statistics.textureNames[ i ].STL_String(), m_groupName.STL_String() );
                    if ( texture )
                        texture->unload();
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The model cannot be taken out of the stage: " << e.getDescription() );
        }
    }
    m_entity = GUCEF_NULL;
    m_node = GUCEF_NULL;
    m_mesh.reset();
    m_meshName.Clear();
    m_statistics = SMeshStatistics();
    m_clips.clear();
    m_morphClips = false;
    m_morphDriven = false;
    m_baseMaterials.clear();
    m_baseMaterialGroups.clear();
    m_subMeshVisible.clear();
    m_ownedMaterials.clear();
    m_selectedClip = -1;
    m_forcedLod = -1;
    m_presentationOrientation = Ogre::Quaternion::IDENTITY;
    m_presentationOffset = Ogre::Vector3::ZERO;
    m_geometryBounds.setNull();
    m_framingBounds.setNull();
    m_reach = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

const Ogre::MeshPtr&
CModelView::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

Ogre::Entity*
CModelView::GetEntity( void ) const
{GUCEF_TRACE;

    return m_entity;
}

/*-------------------------------------------------------------------------*/

const SMeshStatistics&
CModelView::GetStatistics( void ) const
{GUCEF_TRACE;

    return m_statistics;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CModelView::GetMeshName( void ) const
{GUCEF_TRACE;

    return m_meshName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CModelView::GetGroupName( void ) const
{GUCEF_TRACE;

    return m_groupName;
}

/*-------------------------------------------------------------------------*/

void
CModelView::GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const
{GUCEF_TRACE;

    center = COrbitController::SVector3();
    radius = 1.0f;
    if ( !m_mesh )
        return;
    const Ogre::AxisAlignedBox& bounds = m_framingBounds.isNull() ? m_geometryBounds : m_framingBounds;
    if ( !bounds.isFinite() || bounds.isNull() )
        return;
    const Ogre::Vector3 middle = m_presentationOrientation * bounds.getCenter() + m_presentationOffset;
    center = COrbitController::SVector3( middle.x, middle.y, middle.z );
    radius = 0.5f * bounds.getSize().length();
    if ( radius < 1e-6f )
        radius = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CModelView::FrameInController( COrbitController& controller )
{GUCEF_TRACE;

    COrbitController::SVector3 center;
    Float32 radius = 1.0f;
    GetBoundingSphere( center, radius );
    const Ogre::AxisAlignedBox& bounds = m_framingBounds.isNull() ? m_geometryBounds : m_framingBounds;
    if ( m_mesh && bounds.isFinite() && !bounds.isNull() )
    {
        // the box of the geometry as it stands (rotated and moved by its placement): a long or flat model fills the view, which a sphere does not allow
        Ogre::AxisAlignedBox placed;
        const Ogre::AxisAlignedBox::Corners corners = bounds.getAllCorners();
        for ( UInt32 c=0; c<8; ++c )
            placed.merge( m_presentationOrientation * corners[ c ] + m_presentationOffset );
        controller.SetBoundsBox( COrbitController::SVector3( placed.getMinimum().x, placed.getMinimum().y, placed.getMinimum().z ),
                                 COrbitController::SVector3( placed.getMaximum().x, placed.getMaximum().y, placed.getMaximum().z ) );
    }
    else
        controller.SetBounds( center, radius );
    controller.SetMinimumFarClip( 1.5f * m_reach );
    m_stage.SetGridUnit( NiceGridUnit( 2.0f * radius ) );
}

/*-------------------------------------------------------------------------*/

void
CModelView::ApplyMaterials( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return;
    CWorkbenchMaterials::Ensure();
    // the skin weight display stands in for the entity while it is there
    Ogre::Entity* shown = m_weights.IsAttached() ? m_weights.GetEntity() : m_entity;
    const bool ownMaterial = DISPLAYMODE_UV_CHECKER == m_displayMode || DISPLAYMODE_VERTEX_COLOURS == m_displayMode || IsWeightDisplayMode( m_displayMode );
    for ( UInt32 i=0; i<(UInt32) shown->getNumSubEntities(); ++i )
    {
        CORE::CString material = i < m_baseMaterials.size() ? m_baseMaterials[ i ] : CORE::CString::Empty;
        if ( DISPLAYMODE_BONE_WEIGHTS == m_displayMode )
            material = CWorkbenchMaterials::WeightHeatMaterialName;
        else
        if ( DISPLAYMODE_DOMINANT_BONE == m_displayMode )
            material = CWorkbenchMaterials::DominantBoneMaterialName;
        else
        if ( DISPLAYMODE_UV_CHECKER == m_displayMode )
            material = CWorkbenchMaterials::UvCheckerMaterialName;
        else
        if ( DISPLAYMODE_VERTEX_COLOURS == m_displayMode )
            material = CWorkbenchMaterials::VertexColoursMaterialName;
        try
        {
            // the workbench's own materials are in the internal group; the others in the group their script or loader gave them
            CORE::CString group = Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME;
            if ( ownMaterial )
                group = Ogre::RGN_INTERNAL;
            else
            if ( i < m_baseMaterialGroups.size() && !m_baseMaterialGroups[ i ].IsNULLOrEmpty() )
                group = m_baseMaterialGroups[ i ];
            if ( !material.IsNULLOrEmpty() )
                shown->getSubEntity( i )->setMaterialName( material.STL_String(), group.STL_String() );
            shown->getSubEntity( i )->setVisible( i < m_subMeshVisible.size() ? m_subMeshVisible[ i ] : true );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: Sub mesh " << i << " cannot take the material " << material << ": " << e.getDescription() );
        }
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetDisplayMode( EDisplayMode mode )
{GUCEF_TRACE;

    if ( (Int32) mode < 0 || (Int32) mode >= (Int32) DISPLAYMODE_COUNT )
        return;
    if ( IsWeightDisplayMode( mode ) && GUCEF_NULL != m_entity )
    {
        CORE::CString problem;
        if ( !EnsureWeightDisplay( problem ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The display mode " << GetDisplayModeName( mode ) << " is not possible: " << problem );
            return;
        }
    }
    m_displayMode = mode;
    m_stage.SetWireframe( DISPLAYMODE_WIREFRAME == mode );
    ApplyMaterials();
    RebuildVectorLines();
}

/*-------------------------------------------------------------------------*/

CModelView::EDisplayMode
CModelView::GetDisplayMode( void ) const
{GUCEF_TRACE;

    return m_displayMode;
}

/*-------------------------------------------------------------------------*/

const char*
CModelView::GetDisplayModeName( EDisplayMode mode )
{GUCEF_TRACE;

    switch ( mode )
    {
        case DISPLAYMODE_SHADED:            return "Shaded";
        case DISPLAYMODE_WIREFRAME:         return "Wireframe";
        case DISPLAYMODE_NORMALS:           return "Normals";
        case DISPLAYMODE_TANGENTS:          return "Tangents";
        case DISPLAYMODE_UV_CHECKER:        return "UV checker";
        case DISPLAYMODE_VERTEX_COLOURS:    return "Vertex colours";
        case DISPLAYMODE_BONE_WEIGHTS:      return "Bone weights";
        case DISPLAYMODE_DOMINANT_BONE:     return "Main bone";
        default:                            return "Shaded";
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::RebuildVectorLines( void )
{GUCEF_TRACE;

    Ogre::ManualObject* normals = m_stage.GetLineObject( "Normals" );
    Ogre::ManualObject* tangents = m_stage.GetLineObject( "Tangents" );
    if ( GUCEF_NULL == normals || GUCEF_NULL == tangents )
        return;
    CWorkbenchStage::TLineVertexVector lines;
    const bool wantNormals = DISPLAYMODE_NORMALS == m_displayMode;
    const bool wantTangents = DISPLAYMODE_TANGENTS == m_displayMode;
    if ( ( wantNormals || wantTangents ) && m_mesh )
    {
        COrbitController::SVector3 center;
        Float32 radius = 1.0f;
        GetBoundingSphere( center, radius );
        const Float32 length = radius * 0.06f;
        const UInt32 stride = m_statistics.vertexCount > MaxVectorLines ? m_statistics.vertexCount / MaxVectorLines + 1 : 1;
        for ( UInt32 s=0; s<(UInt32) m_subMeshVisible.size(); ++s )
        {
            if ( !m_subMeshVisible[ s ] )
                continue;
            SSubMeshGeometry geometry;
            if ( !CMeshInspector::ReadSubMesh( m_mesh, s, geometry ) )
                continue;
            const GUCEF::vector< Float32 >& vectors = wantNormals ? geometry.normals : geometry.tangents;
            if ( vectors.size() != geometry.positions.size() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: Sub mesh " << s << " has no " << ( wantNormals ? "normals" : "tangents" ) << " to show" );
                continue;
            }
            for ( UInt32 v=0; v<geometry.vertexCount; v+=stride )
            {
                const Float32* p = &geometry.positions[ v*3 ];
                const Float32* d = &vectors[ v*3 ];
                CWorkbenchStage::SLineVertex start = { p[ 0 ], p[ 1 ], p[ 2 ], wantNormals ? 0.30f : 0.95f, wantNormals ? 0.90f : 0.35f, wantNormals ? 0.95f : 0.30f };
                CWorkbenchStage::SLineVertex end = { p[ 0 ] + d[ 0 ] * length, p[ 1 ] + d[ 1 ] * length, p[ 2 ] + d[ 2 ] * length, start.r, start.g, start.b };
                lines.push_back( start );
                lines.push_back( end );
            }
        }
    }
    CWorkbenchStage::FillLineObject( wantNormals ? *normals : *tangents, lines );
    CWorkbenchStage::FillLineObject( wantNormals ? *tangents : *normals, CWorkbenchStage::TLineVertexVector() );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::RebuildBoundsLines( void )
{GUCEF_TRACE;

    Ogre::ManualObject* object = m_stage.GetLineObject( "Bounds" );
    if ( GUCEF_NULL == object )
        return;
    CWorkbenchStage::TLineVertexVector lines;
    if ( m_boundsVisible && m_mesh )
        CWorkbenchStage::AddBoxLines( lines, m_geometryBounds, 1.0f, 0.85f, 0.2f );
    CWorkbenchStage::FillLineObject( *object, lines );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::RebuildSkeletonLines( void )
{GUCEF_TRACE;

    // the overlay of the skeleton reads the pose the animation gives it now
    m_skeleton.SetVisible( m_skeletonVisible );
    if ( m_skeletonVisible )
        m_skeleton.Refresh();
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetBoundsVisible( bool visible )
{GUCEF_TRACE;

    m_boundsVisible = visible;
    RebuildBoundsLines();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsBoundsVisible( void ) const
{GUCEF_TRACE;

    return m_boundsVisible;
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetSkeletonVisible( bool visible )
{GUCEF_TRACE;

    m_skeletonVisible = visible;
    RebuildSkeletonLines();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsSkeletonVisible( void ) const
{GUCEF_TRACE;

    return m_skeletonVisible;
}

/*-------------------------------------------------------------------------*/

CSkeletonOverlay&
CModelView::GetSkeletonOverlay( void )
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

const CSkeletonOverlay&
CModelView::GetSkeletonOverlay( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetRigSelection( CRigSelection* selection )
{GUCEF_TRACE;

    m_rigSelection = selection;
    m_skeleton.SetSelection( selection );
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetUpAxis( EUpAxis upAxis )
{GUCEF_TRACE;

    m_upAxis = upAxis < UPAXIS_COUNT ? upAxis : UPAXIS_AUTOMATIC;
    ApplyPresentation();
}

/*-------------------------------------------------------------------------*/

CModelView::EUpAxis
CModelView::GetUpAxis( void ) const
{GUCEF_TRACE;

    return m_upAxis;
}

/*-------------------------------------------------------------------------*/

CModelView::EUpAxis
CModelView::GetEffectiveUpAxis( void ) const
{GUCEF_TRACE;

    if ( UPAXIS_AUTOMATIC != m_upAxis )
        return m_upAxis;
    return IsPrintFormatMesh() ? UPAXIS_Z : UPAXIS_Y;
}

/*-------------------------------------------------------------------------*/

const char*
CModelView::GetUpAxisName( EUpAxis upAxis )
{GUCEF_TRACE;

    switch ( upAxis )
    {
        case UPAXIS_Y:  return "Y up";
        case UPAXIS_Z:  return "Z up";
        default:        return "Automatic";
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetPlacement( EPlacement placement )
{GUCEF_TRACE;

    m_placement = placement < PLACEMENT_COUNT ? placement : PLACEMENT_AUTOMATIC;
    ApplyPresentation();
}

/*-------------------------------------------------------------------------*/

CModelView::EPlacement
CModelView::GetPlacement( void ) const
{GUCEF_TRACE;

    return m_placement;
}

/*-------------------------------------------------------------------------*/

CModelView::EPlacement
CModelView::GetEffectivePlacement( void ) const
{GUCEF_TRACE;

    if ( PLACEMENT_AUTOMATIC != m_placement )
        return m_placement;
    return IsPrintFormatMesh() ? PLACEMENT_ON_GRID : PLACEMENT_AS_AUTHORED;
}

/*-------------------------------------------------------------------------*/

const char*
CModelView::GetPlacementName( EPlacement placement )
{GUCEF_TRACE;

    switch ( placement )
    {
        case PLACEMENT_AS_AUTHORED: return "As authored";
        case PLACEMENT_ON_GRID:     return "On the grid";
        default:                    return "Automatic";
    }
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsPrintFormat( const CORE::CString& extension )
{GUCEF_TRACE;

    const CORE::CString lowercase = extension.Lowercase();
    return "stl" == lowercase || "3mf" == lowercase || "amf" == lowercase;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsPrintFormatMesh( void ) const
{GUCEF_TRACE;

    // a mesh the application made has no format
    if ( !m_mesh || m_meshIsManual )
        return false;
    const Int32 dot = m_meshName.HasChar( '.', false );
    if ( dot < 0 )
        return false;
    return IsPrintFormat( m_meshName.SubstrFromRange( (UInt32) dot+1, m_meshName.Length() ) );
}

/*-------------------------------------------------------------------------*/

const Ogre::Quaternion&
CModelView::GetPresentationOrientation( void ) const
{GUCEF_TRACE;

    return m_presentationOrientation;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
CModelView::GetPresentationOffset( void ) const
{GUCEF_TRACE;

    return m_presentationOffset;
}

/*-------------------------------------------------------------------------*/

void
CModelView::ApplyPresentation( void )
{GUCEF_TRACE;

    m_presentationOrientation = Ogre::Quaternion::IDENTITY;
    m_presentationOffset = Ogre::Vector3::ZERO;
    if ( !m_mesh || GUCEF_NULL == m_entity || !m_stage.IsInitialized() )
        return;

    // Z up turns about X by -90 degrees: Z becomes Y, and the front of the model (towards -Y) faces the front view (+Z)
    if ( UPAXIS_Z == GetEffectiveUpAxis() )
        m_presentationOrientation = Ogre::Quaternion( Ogre::Degree( -90.0f ), Ogre::Vector3::UNIT_X );

    if ( PLACEMENT_ON_GRID == GetEffectivePlacement() )
    {
        const Ogre::AxisAlignedBox& bounds = m_geometryBounds;
        if ( bounds.isFinite() && !bounds.isNull() )
        {
            // the bounds as the model stands after the turn: its middle over the origin, its lowest point on the ground
            Ogre::AxisAlignedBox turned;
            const Ogre::AxisAlignedBox::Corners& corners = bounds.getAllCorners();
            for ( size_t i=0; i<8; ++i )
                turned.merge( m_presentationOrientation * corners[ i ] );
            const Ogre::Vector3 middle = turned.getCenter();
            m_presentationOffset = Ogre::Vector3( -middle.x, -turned.getMinimum().y, -middle.z );
        }
    }

    Ogre::SceneNode* content = m_stage.GetContentNode();
    content->setOrientation( m_presentationOrientation );
    content->setPosition( m_presentationOffset );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

UInt32
CModelView::GetSubMeshCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_subMeshVisible.size();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsSubMeshVisible( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_subMeshVisible.size() && m_subMeshVisible[ index ];
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetSubMeshVisible( UInt32 index, bool visible )
{GUCEF_TRACE;

    if ( index >= m_subMeshVisible.size() )
        return;
    m_subMeshVisible[ index ] = visible;
    ApplyMaterials();
    if ( DISPLAYMODE_NORMALS == m_displayMode || DISPLAYMODE_TANGENTS == m_displayMode )
        RebuildVectorLines();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelView::GetSubMeshMaterial( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_baseMaterials.size() ? m_baseMaterials[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CModelView::RefreshMaterialStatistics( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return;
    CORE::CString::StringVector groups( m_baseMaterialGroups );
    for ( size_t i=0; i<groups.size(); ++i )
        if ( groups[ i ].IsNULLOrEmpty() )
            groups[ i ] = m_groupName;
    CMeshInspector::GetMaterialStatistics( m_baseMaterials, groups, m_statistics );
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SetSubMeshMaterial( UInt32 index, const CORE::CString& materialName, const CORE::CString& groupName )
{GUCEF_TRACE;

    if ( index >= m_baseMaterials.size() || materialName.IsNULLOrEmpty() )
        return false;

    // in the group asked for, in the group of the mesh, or wherever Ogre finds it
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    CORE::CString found;
    if ( !groupName.IsNULLOrEmpty() && materials.resourceExists( materialName.STL_String(), groupName.STL_String() ) )
        found = groupName;
    else
    if ( !m_groupName.IsNULLOrEmpty() && materials.resourceExists( materialName.STL_String(), m_groupName.STL_String() ) )
        found = m_groupName;
    else
    if ( materials.resourceExists( materialName.STL_String() ) )
        found = Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME;
    else
    if ( !m_baseMaterialGroups[ index ].IsNULLOrEmpty() && materials.resourceExists( materialName.STL_String(), m_baseMaterialGroups[ index ].STL_String() ) )
        found = m_baseMaterialGroups[ index ];
    else
    {
        // the materials of a loader and of scripts are in their own groups: look at the ones the sub meshes have
        for ( size_t i=0; i<m_baseMaterialGroups.size() && found.IsNULLOrEmpty(); ++i )
            if ( !m_baseMaterialGroups[ i ].IsNULLOrEmpty() && materials.resourceExists( materialName.STL_String(), m_baseMaterialGroups[ i ].STL_String() ) )
                found = m_baseMaterialGroups[ i ];
    }
    if ( found.IsNULLOrEmpty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: There is no material " << materialName );
        return false;
    }
    m_baseMaterials[ index ] = materialName;
    m_baseMaterialGroups[ index ] = found;
    ApplyMaterials();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelView::GetMaterialChoices( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    GUCEF::set< CORE::CString > sorted;
    for ( size_t i=0; i<m_baseMaterials.size(); ++i )
        sorted.insert( m_baseMaterials[ i ] );
    Ogre::ResourceManager::ResourceMapIterator materials = Ogre::MaterialManager::getSingleton().getResourceIterator();
    while ( materials.hasMoreElements() && sorted.size() < MaxMaterialChoices )
    {
        const Ogre::String name = materials.getNext()->getName();
        if ( 0 != name.compare( 0, 12, "AssetWorkbench/" ) )
            sorted.insert( name );
    }
    GUCEF::set< CORE::CString >::const_iterator i = sorted.begin();
    while ( i != sorted.end() )
    {
        names.push_back( *i );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CModelView::GetLodLevelCount( void ) const
{GUCEF_TRACE;

    return m_mesh ? (UInt32) m_mesh->getNumLodLevels() : 0;
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetForcedLod( Int32 level )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return;
    if ( level < 0 || level >= (Int32) GetLodLevelCount() )
    {
        m_forcedLod = -1;
        CStageCaptureScope::SetMeshLodBias( *m_entity, CStageCaptureScope::SMeshLodBias() );
    }
    else
    {
        m_forcedLod = level;
        CStageCaptureScope::SMeshLodBias bias;
        bias.maxDetailIndex = (UInt16) level;
        bias.minDetailIndex = (UInt16) level;
        CStageCaptureScope::SetMeshLodBias( *m_entity, bias );
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

Int32
CModelView::GetForcedLod( void ) const
{GUCEF_TRACE;

    return m_forcedLod;
}

/*-------------------------------------------------------------------------*/

UInt32
CModelView::GetCurrentLod( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity ? (UInt32) m_entity->getCurrentLodIndex() : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CModelView::GetCameraDistance( void ) const
{GUCEF_TRACE;

    return m_cameraDistance;
}

/*-------------------------------------------------------------------------*/

void
CModelView::CollectClips( void )
{GUCEF_TRACE;

    m_clips.clear();
    m_selectedClip = -1;
    m_morphClips = false;
    m_morphDriven = false;
    if ( GUCEF_NULL == m_entity )
        return;
    // the poses of the mesh are the morph targets; the weights follow the clip that plays
    m_morph.Attach( m_entity );
    if ( !m_entity->hasSkeleton() )
    {
        CollectMorphClips();
        return;
    }
    // the animation plays through gucefANIMATION: the clips of the skeleton, procedural motion, graphs and retargeted clips
    CORE::CString problem;
    if ( !m_animator.IsAttached() && !m_animator.Attach( m_entity, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The skeleton of " << m_meshName << " cannot be animated: " << problem );
        return;
    }
    RefreshClips();
}

/*-------------------------------------------------------------------------*/

void
CModelView::CollectMorphClips( void )
{GUCEF_TRACE;

    m_clips.clear();
    m_morphClips = false;
    if ( GUCEF_NULL == m_entity || !m_morph.IsAttached() )
        return;
    // the pose animations of the mesh: the animation the applier made for itself is not one of them
    const Ogre::MeshPtr& mesh = m_entity->getMesh();
    for ( unsigned short a=0; a<mesh->getNumAnimations(); ++a )
    {
        Ogre::Animation* animation = mesh->getAnimation( a );
        if ( GUCEF_NULL == animation || animation->getName() == ANIMPLUGINOGRE::COgreMorphWeightApplier::ManualAnimationName )
            continue;
        bool hasPoses = false;
        const Ogre::Animation::VertexTrackList& tracks = animation->_getVertexTrackList();
        for ( Ogre::Animation::VertexTrackList::const_iterator t = tracks.begin(); t != tracks.end() && !hasPoses; ++t )
            hasPoses = Ogre::VAT_POSE == t->second->getAnimationType();
        if ( !hasPoses )
            continue;
        SClip clip;
        clip.name = animation->getName().c_str();
        clip.lengthInMs = (UInt32) ( animation->getLength() * 1000.0f + 0.5f );
        m_clips.push_back( clip );
    }
    m_morphClips = !m_clips.empty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::RefreshClips( void )
{GUCEF_TRACE;

    // a model without a skeleton has no animator: its clips are the pose animations of the mesh, which do not change
    if ( !m_animator.IsAttached() )
        return;
    m_clips.clear();
    const CModelAnimator::TSourceVector& sources = m_animator.GetSources();
    for ( size_t i=0; i<sources.size(); ++i )
    {
        SClip clip;
        clip.name = sources[ i ].name;
        clip.lengthInMs = sources[ i ].lengthInMs;
        m_clips.push_back( clip );
    }
    m_selectedClip = m_animator.GetSelected();
}

/*-------------------------------------------------------------------------*/

CModelAnimator&
CModelView::GetAnimator( void )
{GUCEF_TRACE;

    return m_animator;
}

/*-------------------------------------------------------------------------*/

const CModelAnimator&
CModelView::GetAnimator( void ) const
{GUCEF_TRACE;

    return m_animator;
}

/*-------------------------------------------------------------------------*/

const CModelView::TClipVector&
CModelView::GetClips( void ) const
{GUCEF_TRACE;

    return m_clips;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SelectClip( Int32 index )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || index >= (Int32) m_clips.size() )
        return false;
    if ( m_morphClips )
    {
        m_selectedClip = index;
        if ( index < 0 )
            ResetMorphWeights();
        else
            ShowClipMorphWeights( 0 );
        m_stage.MarkDirty();
        return true;
    }
    CORE::CString problem;
    if ( !m_animator.Select( index, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: " << ( index >= 0 ? m_clips[ index ].name : CORE::CString( "-" ) ) << " cannot be played: " << problem );
        m_selectedClip = m_animator.GetSelected();
        RebuildSkeletonLines();
        ShowClipMorphWeights( 0 );
        m_stage.MarkDirty();
        return false;
    }
    m_selectedClip = index;
    RebuildSkeletonLines();
    ShowClipMorphWeights( 0 );
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CModelView::GetSelectedClip( void ) const
{GUCEF_TRACE;

    return m_selectedClip;
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetClipTime( UInt32 timeInMs, bool continuous )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || m_selectedClip < 0 || m_selectedClip >= (Int32) m_clips.size() )
        return;
    if ( m_morphClips )
    {
        ShowClipMorphWeights( timeInMs );
        m_stage.MarkDirty();
        return;
    }
    m_animator.SetTime( 0.001 * (Float64) timeInMs, continuous );
    ShowClipMorphWeights( timeInMs );
    if ( m_skeletonVisible )
        RebuildSkeletonLines();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::ShowClipMorphWeights( UInt32 timeInMs )
{GUCEF_TRACE;

    if ( !m_morph.IsAttached() )
        return;
    if ( m_morphClips )
    {
        // the selected pose animation of the mesh at the time
        if ( m_selectedClip >= 0 && m_selectedClip < (Int32) m_clips.size() && m_morph.SampleMeshAnimation( m_clips[ m_selectedClip ].name, 0.001f * (Float32) timeInMs ) )
        {
            m_morphDriven = true;
            ShowMorphWeights();
        }
        else
        if ( m_morphDriven )
            ResetMorphWeights();
        return;
    }
    // the scalar tracks of the clip of an asset that plays on the skeleton; weights it does not name are 0
    if ( m_animator.IsAttached() && m_animator.GetMorphWeights( m_morphNames, m_morphValues ) )
    {
        for ( UInt32 w=0; w<m_morph.GetWeightCount(); ++w )
            m_morph.SetWeight( w, 0.0f );
        for ( size_t n=0; n<m_morphNames.size(); ++n )
        {
            const Int32 weight = m_morph.FindWeight( m_morphNames[ n ] );
            if ( weight >= 0 )
                m_morph.SetWeight( (UInt32) weight, m_morphValues[ n ] );
        }
        m_morphDriven = true;
        ShowMorphWeights();
    }
    else
    if ( m_morphDriven )
        ResetMorphWeights();
}

/*-------------------------------------------------------------------------*/

void
CModelView::ShowMorphWeights( void )
{GUCEF_TRACE;

    m_morph.Apply();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

const ANIMPLUGINOGRE::COgreMorphWeightApplier&
CModelView::GetMorphApplier( void ) const
{GUCEF_TRACE;

    return m_morph;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::HasMorphWeights( void ) const
{GUCEF_TRACE;

    return m_morph.IsAttached() && m_morph.GetWeightCount() > 0;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::HasMorphClips( void ) const
{GUCEF_TRACE;

    return m_morphClips;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsMorphClipActive( void ) const
{GUCEF_TRACE;

    return m_morph.IsAttached() && m_morphDriven;
}

/*-------------------------------------------------------------------------*/

Float32
CModelView::GetMorphWeight( UInt32 index ) const
{GUCEF_TRACE;

    return m_morph.GetWeight( index );
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SetMorphWeight( UInt32 index, Float32 weight )
{GUCEF_TRACE;

    if ( !m_morph.IsAttached() || !m_morph.SetWeight( index, weight ) )
        return false;
    ShowMorphWeights();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SetMorphWeight( const CORE::CString& name, Float32 weight )
{GUCEF_TRACE;

    const Int32 index = m_morph.FindWeight( name );
    return index >= 0 && SetMorphWeight( (UInt32) index, weight );
}

/*-------------------------------------------------------------------------*/

void
CModelView::ResetMorphWeights( void )
{GUCEF_TRACE;

    m_morphDriven = false;
    if ( !m_morph.IsAttached() )
        return;
    for ( UInt32 w=0; w<m_morph.GetWeightCount(); ++w )
        m_morph.SetWeight( w, 0.0f );
    ShowMorphWeights();
}

/*-------------------------------------------------------------------------*/

void
CModelView::Update( const COrbitController& controller )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return;
    const COrbitController::SVector3 eye = controller.GetEye();
    const COrbitController::SVector3& center = controller.GetBoundsCenter();
    const Float32 dx = eye.x - center.x;
    const Float32 dy = eye.y - center.y;
    const Float32 dz = eye.z - center.z;
    m_cameraDistance = sqrtf( dx*dx + dy*dy + dz*dz );

    // the names of the joints face the camera and keep their size in the pixels of the main view
    UInt32 left = 0, top = 0, width = 0, height = 0;
    if ( !m_stage.GetViewRect( 0, left, top, width, height ) )
        height = m_stage.GetHeight();
    m_skeleton.SetCamera( controller, height );
    UpdateWeightDisplay();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsWeightDisplayMode( EDisplayMode mode )
{GUCEF_TRACE;

    return DISPLAYMODE_BONE_WEIGHTS == mode || DISPLAYMODE_DOMINANT_BONE == mode;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::EnsureWeightDisplay( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_weights.IsAttached() )
        return true;
    if ( GUCEF_NULL == m_entity || GUCEF_NULL == m_node )
    {
        problem = "no model is shown";
        return false;
    }
    CWorkbenchMaterials::Ensure();
    if ( !m_weights.Attach( *m_stage.GetSceneManager(), *m_node, *m_entity, problem ) )
        return false;
    UpdateWeightDisplay();
    ApplyMaterials();
    return true;
}

/*-------------------------------------------------------------------------*/

CSkinWeightDisplay&
CModelView::GetWeightDisplay( void )
{GUCEF_TRACE;

    return m_weights;
}

/*-------------------------------------------------------------------------*/

const CSkinWeightDisplay&
CModelView::GetWeightDisplay( void ) const
{GUCEF_TRACE;

    return m_weights;
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetHeatBones( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    m_heatBones = names;
    UpdateWeightDisplay();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CModelView::GetHeatBones( void ) const
{GUCEF_TRACE;

    if ( m_heatBones.empty() && GUCEF_NULL != m_rigSelection )
        return m_rigSelection->GetSelected();
    return m_heatBones;
}

/*-------------------------------------------------------------------------*/

void
CModelView::UpdateWeightDisplay( void )
{GUCEF_TRACE;

    if ( !m_weights.IsAttached() )
        return;
    const CORE::CString::StringVector& names = GetHeatBones();
    if ( !( names == m_weights.GetShownBones() ) )
        m_weights.SetShownBones( names );
    if ( m_weights.Flush() > 0 )
        m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelView::GetSourceDescription( const CORE::CString& meshName )
{GUCEF_TRACE;

    const Int32 dot = meshName.HasChar( '.', false );
    const CORE::CString extension = dot < 0 ? CORE::CString::Empty : meshName.SubstrFromRange( (UInt32) dot + 1, meshName.Length() ).Lowercase();
    if ( "mesh" == extension )
        return "Ogre mesh file, shown as it is";
    return "quick look: loaded at run time through the Assimp codec, not the converted output";
}

/*-------------------------------------------------------------------------*/

void
CModelView::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    root.SetName( "Model" );
    root.SetAttribute( "Name", m_meshName );
    root.SetAttribute( "Source", m_meshIsManual ? CORE::CString( "made by the workbench" ) : GetSourceDescription( m_meshName ) );

    // the joint that is selected comes first: it is what the user is looking at
    const Int32 joint = GUCEF_NULL != m_skeleton.GetSelection() ? m_skeleton.FindJoint( m_skeleton.GetSelection()->GetPrimary() ) : -1;
    if ( joint >= 0 )
        m_skeleton.WriteJointInspectorData( (UInt32) joint, *root.AddChild( "Joint" ) );

    CORE::CDataNode* view = root.AddChild( "View" );
    view->SetAttribute( "Lod", m_forcedLod < 0 ? CORE::CString( "Auto" ) : CORE::Int32ToString( m_forcedLod ) );
    view->SetAttribute( "CurrentLod", CORE::UInt32ToString( GetCurrentLod() ) );
    view->SetAttribute( "CameraDistance", Number( m_cameraDistance, 3 ) );
    view->SetAttribute( "UpAxis", GetUpAxisName( GetEffectiveUpAxis() ) );
    view->SetAttribute( "Placement", GetPlacementName( GetEffectivePlacement() ) );

    if ( m_skeleton.IsAttached() )
    {
        CORE::CDataNode* skeleton = root.AddChild( "Skeleton" );
        skeleton->SetAttribute( "Joints", CORE::UInt32ToString( m_skeleton.GetJointCount() ) );
        skeleton->SetAttribute( "Selected", CORE::UInt32ToString( GUCEF_NULL != m_skeleton.GetSelection() ? m_skeleton.GetSelection()->GetCount() : 0 ) );
        skeleton->SetAttribute( "Names", CSkeletonOverlay::GetNamesModeName( m_skeleton.GetNamesMode() ) );
        skeleton->SetAttribute( "JointSize", Number( m_skeleton.GetSizeScale(), 2 ) );
    }

    CMeshInspector::WriteToDataNode( m_statistics, root );

    CORE::CDataNode* submeshes = root.AddChild( "Submeshes" );
    for ( UInt32 i=0; i<GetSubMeshCount(); ++i )
    {
        CORE::CDataNode* entry = submeshes->AddChild( "Submesh" + CORE::UInt32ToString( i ) );
        // a mesh that Ogre unloaded (the resource group that held it was dropped) has no sub meshes any more
        if ( m_mesh && i < (UInt32) m_mesh->getNumSubMeshes() )
        {
            Ogre::SubMesh* subMesh = m_mesh->getSubMesh( (unsigned short) i );
            const Ogre::VertexData* vertices = CMeshInspector::GetVertexData( m_mesh, i );
            entry->SetAttribute( "Vertices", CORE::UInt32ToString( GUCEF_NULL != vertices ? (UInt32) vertices->vertexCount : 0 ) );
            entry->SetAttribute( "Triangles", CORE::UInt32ToString( CMeshInspector::CountTriangles( subMesh->operationType, (UInt32) subMesh->indexData->indexCount ) ) );
        }
        entry->SetAttribute( "Visible", IsSubMeshVisible( i ) ? "true" : "false" );
        entry->SetAttribute( "Material", GetSubMeshMaterial( i ) );
    }

    if ( !m_clips.empty() )
    {
        CORE::CDataNode* clips = root.AddChild( "Clips" );
        for ( size_t i=0; i<m_clips.size(); ++i )
            clips->SetAttribute( m_clips[ i ].name, Number( (Float64) m_clips[ i ].lengthInMs / 1000.0, 2 ) + " s" );
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const
{GUCEF_TRACE;

    descriptors.clear();
    CORE::CString::StringVector lods;
    lods.push_back( "Auto" );
    for ( UInt32 i=0; i<GetLodLevelCount(); ++i )
        lods.push_back( CORE::UInt32ToString( i ) );
    descriptors[ "View@Lod" ] = GUI::CPropertyRowDescriptor::Choice( lods ).WithTooltip( "Automatic by the distance of the camera, or one level forced" );
    descriptors[ "View@CurrentLod" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The level drawn at the last frame" );
    descriptors[ "View@CameraDistance" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "Distance of the camera to the middle of the model" );
    CSkeletonOverlay::GetJointInspectorDescriptors( "Joint", descriptors );
    descriptors[ "Skeleton@Joints" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The joints (bones) of the skeleton" );
    descriptors[ "Skeleton@Selected" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The joints that are selected (Select: Joints in the toolbar, then click; Shift adds, Ctrl toggles)" );
    CORE::CString::StringVector namesModes;
    for ( UInt32 i=0; i<(UInt32) CSkeletonOverlay::NAMES_COUNT; ++i )
        namesModes.push_back( CSkeletonOverlay::GetNamesModeName( static_cast< CSkeletonOverlay::ENamesMode >( i ) ) );
    descriptors[ "Skeleton@Names" ] = GUI::CPropertyRowDescriptor::Choice( namesModes ).WithTooltip( "The names of the joints in the view: none, those of the selected joints, or all that fit without overlapping" );
    descriptors[ "Skeleton@JointSize" ] = GUI::CPropertyRowDescriptor::NumberInRange( CSkeletonOverlay::MinimumSizeScale, CSkeletonOverlay::MaximumSizeScale, 2 )
                                              .WithLabel( "Joint size" ).WithUnit( "x" ).WithTooltip( "How big the joints and bones are drawn, from a quarter to four times the size that suits the model" );

    CORE::CString::StringVector materials;
    GetMaterialChoices( materials );
    for ( UInt32 i=0; i<GetSubMeshCount(); ++i )
    {
        const CORE::CString path = "Submeshes/Submesh" + CORE::UInt32ToString( i );
        descriptors[ path + "@Visible" ] = GUI::CPropertyRowDescriptor::Boolean();
        descriptors[ path + "@Material" ] = GUI::CPropertyRowDescriptor::Choice( materials );
    }
}

/*-------------------------------------------------------------------------*/

bool
CModelView::ApplyProperty( const CORE::CString& path, const CORE::CString& value )
{GUCEF_TRACE;

    if ( "Skeleton@Names" == path )
    {
        for ( UInt32 i=0; i<(UInt32) CSkeletonOverlay::NAMES_COUNT; ++i )
        {
            if ( value == CSkeletonOverlay::GetNamesModeName( static_cast< CSkeletonOverlay::ENamesMode >( i ) ) )
            {
                m_skeleton.SetNamesMode( static_cast< CSkeletonOverlay::ENamesMode >( i ) );
                return true;
            }
        }
        return false;
    }
    if ( "Skeleton@JointSize" == path )
    {
        m_skeleton.SetSizeScale( (Float32) CORE::StringToDouble( value, 1.0 ) );
        return true;
    }
    if ( "View@Lod" == path )
    {
        SetForcedLod( "Auto" == value ? -1 : CORE::StringToInt32( value, -1 ) );
        return true;
    }
    const CORE::CString prefix = "Submeshes/Submesh";
    if ( path.Length() > prefix.Length() && path.SubstrFromRange( 0, prefix.Length() ) == prefix )
    {
        const Int32 at = path.HasChar( '@', true );
        if ( at <= (Int32) prefix.Length() )
            return false;
        const UInt32 index = CORE::StringToUInt32( path.SubstrFromRange( prefix.Length(), (UInt32) at ), 0xFFFFFFFFU );
        const CORE::CString attribute = path.SubstrFromRange( (UInt32) at+1, path.Length() );
        if ( "Visible" == attribute )
        {
            SetSubMeshVisible( index, CORE::StringToBool( value, true ) );
            return true;
        }
        if ( "Material" == attribute )
            return SetSubMeshMaterial( index, value );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::RenderUvLayout( UInt32 subMeshIndex, UInt32 size, IMAGE::TPixelMapPtr& pixels ) const
{GUCEF_TRACE;

    SSubMeshGeometry geometry;
    if ( size < 8 || !CMeshInspector::ReadSubMesh( m_mesh, subMeshIndex, geometry ) || geometry.texCoords.size() < (size_t) geometry.vertexCount * 2 )
        return false;

    pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( size_t i=0; i<(size_t) size*size; ++i )
    {
        data[ i*4 ] = 24;
        data[ i*4+1 ] = 26;
        data[ i*4+2 ] = 32;
        data[ i*4+3 ] = 255;
    }

    // the unit square of the texture, then the edges of every triangle in the texture space (v down, as Ogre has it)
    const Float32 last = (Float32) ( size - 1 );
    DrawLine( data, size, 0.0f, 0.0f, last, 0.0f, 90, 94, 110 );
    DrawLine( data, size, last, 0.0f, last, last, 90, 94, 110 );
    DrawLine( data, size, last, last, 0.0f, last, 90, 94, 110 );
    DrawLine( data, size, 0.0f, last, 0.0f, 0.0f, 90, 94, 110 );
    for ( size_t t=0; t+2<geometry.indices.size(); t+=3 )
    {
        Float32 u[ 3 ], v[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 index = geometry.indices[ t+c ];
            u[ c ] = geometry.texCoords[ (size_t) index*2 ] * last;
            v[ c ] = geometry.texCoords[ (size_t) index*2+1 ] * last;
        }
        for ( UInt32 c=0; c<3; ++c )
            DrawLine( data, size, u[ c ], v[ c ], u[ ( c+1 ) % 3 ], v[ ( c+1 ) % 3 ], 120, 200, 255 );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
